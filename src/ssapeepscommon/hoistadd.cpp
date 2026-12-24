// build: ltcg
// Hoist a constant or symbol displacement into the definition of an add operand.
enum tagMEMPOOL { MP_DEFAULT };
struct tagSYM {
    char pad[8];
    unsigned char kind;
    char pad_9[0x17];
    unsigned number;                             // 0x20
    char pad_24[0x40];
};
class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &t) : bits(t.bits) {}
    __forceinline unsigned short Size() const { return (unsigned short)bits & 0xfff; }
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind;
    char pad_d[3];
    TupleType type;
    unsigned ssaKind : 2;
    unsigned ssa : 30;                                // 0x14
    union { Tuple *def; Tuple *prev; };              // 0x18
    unsigned scale : 4;                          // 0x1c
    unsigned field_1c : 28;
    int field_20;
    tagSYM *sym;
    union {
        __int64 value;                           // 0x28
        struct {
            tagSYM *reg;                         // 0x28
            union { tagSYM *symbol; int field_2c; }; // 0x2c
        };
    };
    Tuple *src, *dst;
    long offset;                                 // 0x38

    static Tuple *FindDstRegInterf(Tuple *, tagSYM *);
    static void RemoveSrc(Tuple *, Tuple *);
    static void RemoveDst(Tuple *, Tuple *);
    static Tuple *UnlinkSrc(Tuple *, Tuple *);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *ReplaceSrc(Tuple *, Tuple *, Tuple *);
    static Tuple *MakeEa(unsigned long, TupleType, tagSYM *, long, Tuple *, Tuple *);
    static void Remove(Tuple *, int);
    static void Free(Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *,
                            void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *MakeIntConst(TupleType, __int64);

    __forceinline bool IsReg() const { return kind == 1 && reg && reg->kind == 1; }
};
struct DefUses { unsigned count, capacity; void *list; };
struct TargetOptions { char pad[0x364]; unsigned char vex; };
// The standalone LTCG link places this part of the thread block at +0x160.
struct HoistTls {
    char field_160[0x850 - 0x160];
    TargetOptions *options;                      // 0x850
    char pad_854[0x113f4 - 0x854];
    tagSYM *regs;                                // 0x113f4: the physical registers
    char pad_113f8[0x114cc - 0x113f8];
    DefUses *uses;                               // 0x114cc: SSA uses of each definition
};
extern __declspec(thread) HoistTls tls_160;
extern const unsigned long RegAttrib[], Vex_Opcodes[];
extern const unsigned short g_1001ad30[];
__declspec(noreturn) void assert(const unsigned short *, int);
int PpCanPropagateForward(Tuple *, Tuple *, Tuple *);
int PpSsaOperandTupleIsLive(Tuple *, Tuple *);
void SsaRemoveAllUses(Tuple *);
void SsaAddAllUses(Tuple *);
unsigned SsaAddForwardEdge();
Tuple *SzoRetypeLeaf(Tuple *, TupleType, int);

// Tuple::Remove never reads its second argument: with its body here the link leaves edx alone at the call.
__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// Accessors: the original reads the member again at each use.
static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    _ReadWriteBarrier();
    return kind;
}

static __forceinline Tuple *NextOf(Tuple *t)
{
    _ReadWriteBarrier();
    return t->next;
}

static __forceinline Tuple *DstOf(Tuple *t)
{
    __assume(t != 0);
    return t->dst;
}

static __forceinline Tuple *SrcOf(Tuple *t)
{
    __assume(t != 0);
    return t->src;
}

static __forceinline unsigned ScaleOf(Tuple *t)
{
    unsigned scale = t->scale;
    __assume(t != 0);
    return scale;
}

static __forceinline unsigned char HasVex(TargetOptions *options)
{
    unsigned char vex = options->vex;
    __assume(options != 0);
    return vex;
}

// The value of an integer constant.
static __forceinline long ValueOf(Tuple *leaf)
{
    __int64 value = leaf->value;
    _ReadWriteBarrier();
    return (long)value;
}

// Two returns keep the masks as values.
static __forceinline int LeafKind(unsigned char kind)
{
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int MemRefKind(unsigned char kind)
{
    int mask = (1 << kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int OperandKind(unsigned char kind)
{
    int mask = (1 << kind) & 0x7e;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline bool CanHoist(Tuple *leaf)
{
    unsigned char kind = leaf->kind;
    if (!LeafKind(kind) && !MemRefKind(kind))
        return false;
    if (leaf->IsReg() && (RegAttrib[leaf->reg->number] & 4))
        return false;
    return leaf->def && leaf->IsReg();
}

static __forceinline unsigned FlagUses(Tuple *instr)
{
    Tuple *flags = Tuple::FindDstRegInterf(instr, &tls_160.regs[0x161]);
    return tls_160.uses[flags->ssa].count;
}

// @ 0x1021f1b0 open 96% regalloc: slots of the flags and the size, ecx or eax for symbols; one shift for both kind masks. cse L27#3 off gives the second shift. With frame:align=pad and cse L27#3, L184#2, L40#2, L69#2, L27#16 off the instructions that differ go from 161 to 127, with four registers to 119. The original keeps size as a word at ebp-2 (a volatile size gives that, but moves other registers) and ea->src in ecx over the kind tests (KindOf without its barrier gives that, but moves ebx, esi and edi)
int PpSsaHoistAddImmed(Tuple *t, Tuple **out)
{
    Tuple *src = t->src;
    int outerEa = 0;
    long delta = 0;
    tagSYM *symbol = 0;
    int adjustBoth = 0;
    int adjustIndex = 0;
    switch (t->opcode) {
    case 3:
        if (KindOf(NextOf(src)) == 7)
            delta = ValueOf(NextOf(src));
        else if (KindOf(NextOf(src)) == 3)
            symbol = NextOf(src)->sym;
        else
            return 0;
        break;
    case 0x75: delta = -1; break;
    case 0xf7: delta = 1; break;
    case 0x114:
        if (src->kind != 5 || src->opcode != 0x4fe)
            return 0;
        delta = src->offset;
        if (!delta && !src->symbol)
            return 0;
        symbol = src->symbol;
        outerEa = 1;
        if (!CanHoist(src->src))
            return 0;
        break;
    case 0x29e:
        if (KindOf(NextOf(src)) != 7)
            return 0;
        delta = -ValueOf(NextOf(src));
        break;
    default:
        return 0;
    }

    if (!outerEa) {
        if (!CanHoist(src))
            return 0;
        Tuple *dst = t->dst;
        if (!dst->IsReg())
            assert(g_1001ad30, 0x168b);
        if (dst->reg != src->reg)
            assert(g_1001ad30, 0x168c);
    }
    if (t->dst->reg->number == 5)
        return 0;
    if (!outerEa && FlagUses(t))
        return 0;
    Tuple *use = outerEa ? src->src->def : src->def;
    if (tls_160.uses[use->ssa].count > 1)
        return 0;
    Tuple *prev = use->def;
    if (prev->opcode == 0x114) {
        Tuple *ea = prev->src;
        if (ea->kind != 5 || !ea->src || !ea->dst || ea->offset || ea->symbol)
            return 0;
        unsigned short size = t->type.Size();
        if (prev->type.Size() < size)
            return 0;
        unsigned shift = ea->scale;
        int doubled;
        int forwardBase;
        int reuseIndex;
        if (!shift && ea->src->IsReg() && KindOf(DstOf(ea)) == 1 && DstOf(ea)->reg && DstOf(ea)->reg->kind == 1 &&
            ea->src->reg->number == DstOf(ea)->reg->number) {
            if (!PpCanPropagateForward(ea->src, prev, t))
                return 0;
            doubled = 1;
        } else {
            doubled = 0;
            if (outerEa) {
                if (t->src->src->type.Size() != ea->src->type.Size())
                    return 0;
            } else if (ea->src->type.Size() != size) {
                return 0;
            }
            if (!symbol && shift) {
                if (prev->dst->reg != DstOf(ea)->reg && !PpSsaOperandTupleIsLive(prev, DstOf(ea)))
                    reuseIndex = 1;
                else
                    reuseIndex = 0;
                if (SrcOf(ea)->reg == DstOf(ea)->reg)
                    adjustBoth = delta % ((1 << shift) + 1) == 0;
                if (prev->dst->reg != ea->src->reg || reuseIndex)
                    adjustIndex = delta % (1 << shift) == 0;
            }
            if (PpCanPropagateForward(ea->src, prev, t)) {
                forwardBase = 1;
            } else {
                if (ea->scale || !PpCanPropagateForward(ea->dst, prev, t))
                    return 0;
                forwardBase = 0;
            }
        }
        if (t->opcode == 3 || t->opcode == 0x29e)
            Tuple::RemoveSrc(t, t->src->next);
        SsaRemoveAllUses(prev);
        SsaRemoveAllUses(t);
        if (doubled) {
            t->opcode = 0x114;
            Tuple *sum = Tuple::MakeEa(0x501, ea->type, symbol, delta, 0, ea->dst);
            sum->scale = 1;
            Tuple::ReplaceSrc(t, t->src, sum);
            Tuple::Remove(prev, 1);
        } else if (!adjustIndex && !adjustBoth) {
            if (!outerEa)
                t->opcode = 3;
            Tuple *replacement;
            if (forwardBase) {
                if (outerEa) {
                    Tuple *sum = Tuple::MakeEa(0x4ff, t->src->type, 0, 0, t->src->src, ea->src);
                    Tuple::ReplaceSrc(t, t->src, sum);
                } else {
                    Tuple::AppendSrc(t, ea->src);
                }
                if (!ea->scale) {
                    replacement = Tuple::MakeEa(0x4fe, ea->type, symbol, delta, ea->dst, 0);
                } else {
                    replacement = Tuple::MakeEa(0x501, ea->type, symbol, delta, 0, ea->dst);
                    replacement->scale = ScaleOf(ea);
                }
            } else {
                if (outerEa) {
                    Tuple *sum = Tuple::MakeEa(0x4ff, t->src->type, 0, 0, t->src->src, ea->dst);
                    Tuple::ReplaceSrc(t, t->src, sum);
                } else {
                    Tuple::AppendSrc(t, ea->dst);
                }
                replacement = Tuple::MakeEa(0x4fe, ea->type, symbol, delta, ea->src, 0);
            }
            Tuple::ReplaceSrc(prev, ea, replacement);
            SsaAddAllUses(prev);
        } else {
            int extra;
            if (adjustBoth)
                extra = 1;
            else
                extra = 0;
            long displacement = delta / ((1 << ea->scale) + extra);
            TupleType type = DstOf(ea)->type;
            Tuple *add;
            if (reuseIndex && (adjustBoth || DstOf(ea)->reg != ea->src->reg))
                add = Tuple::MakeUnary(0x114, type, DstOf(ea)->def,
                                       Tuple::MakeEa(0x4fe, type, 0, displacement, DstOf(ea), 0), Tuple::InsertBefore, prev);
            else
                add = Tuple::MakeUnary(0x114, type, prev->dst,
                                       Tuple::MakeEa(0x4fe, type, 0, displacement, DstOf(ea), 0), Tuple::InsertBefore, prev);
            add->dst->ssa = SsaAddForwardEdge();
            add->dst->def = add;
            add->field_2c = prev->field_2c;
            SsaAddAllUses(add);
            Tuple *sum = Tuple::MakeEa(0x4ff, type, 0, 0, adjustBoth ? add->dst : ea->src, add->dst);
            sum->scale = ScaleOf(ea);
            Tuple::ReplaceSrc(prev, ea, sum);
            DstOf(sum)->ssaKind = 0;
            DstOf(sum)->ssa = 0;
            DstOf(sum)->def = add->dst;
            if (adjustBoth) {
                SrcOf(sum)->ssaKind = 0;
                SrcOf(sum)->ssa = 0;
                SrcOf(sum)->def = add->dst;
            }
            SsaAddAllUses(prev);
            t->opcode = 0x13b;
            Tuple *flags = Tuple::FindDstRegInterf(t, &tls_160.regs[0x161]);
            if (flags)
                Tuple::RemoveDst(t, flags);
            if (outerEa) {
                Tuple *copy = Tuple::Copy(t->src->src, MP_DEFAULT);
                SzoRetypeLeaf(copy, t->dst->type, 0);
                Tuple::ReplaceSrc(t, t->src, copy);
            }
        }
    } else {
        if (prev->opcode != 3)
            return 0;
        Tuple *left = prev->src;
        Tuple *right = left->next;
        if (!left->IsReg())
            assert(g_1001ad30, 0x178c);
        if (use->reg->number != left->reg->number)
            assert(g_1001ad30, 0x178d);
        if (outerEa) {
            if (right->kind != 1 || src->src->type.Size() != right->type.Size())
                return 0;
        } else {
            unsigned char kind = KindOf(right);
            if (kind != 1 && !OperandKind(kind))
                return 0;
            if (src->type.Size() != right->type.Size())
                return 0;
        }
        if (!PpCanPropagateForward(right, prev, t) || FlagUses(prev))
            return 0;
        SsaRemoveAllUses(prev);
        SsaRemoveAllUses(t);
        switch (t->opcode) {
        case 3: case 0x29e: {
            Tuple *a = prev->src->next;
            Tuple *b = t->src->next;
            Tuple::UnlinkSrc(prev, a);
            Tuple::UnlinkSrc(t, b);
            Tuple::AppendSrc(prev, b);
            Tuple::AppendSrc(t, a);
            break;
        }
        case 0x75: case 0xf7: {
            Tuple *a = prev->src->next;
            Tuple::UnlinkSrc(prev, a);
            Tuple::AppendSrc(t, a);
            break;
        }
        case 0x114: {
            Tuple *sum = Tuple::MakeEa(0x4ff, t->src->type, 0, 0, SrcOf(t->src), prev->src->next);
            Tuple::ReplaceSrc(t, t->src, sum);
            if (!symbol) {
                Tuple *imm = Tuple::MakeIntConst(prev->type, delta);
                Tuple::ReplaceSrc(prev, prev->src->next, imm);
            } else {
                Tuple *addr = Tuple::MakeEa(0x4fe, prev->type, symbol, delta, prev->src, 0);
                Tuple::RemoveSrc(prev, prev->src->next);
                Tuple::ReplaceSrc(prev, prev->src, addr);
                prev->opcode = 0x114;
            }
            break;
        }
        }
        if (t->opcode != 0x114) {
            unsigned long op = t->opcode;
            if (HasVex(tls_160.options) && op >= 1 && op <= 0x4f4)
                op = Vex_Opcodes[op];
            prev->opcode = op;
            t->opcode = 3;
            Tuple *flags = Tuple::FindDstRegInterf(t, &tls_160.regs[0x161]);
            flags->reg = &tls_160.regs[0x161];
        }
        SsaAddAllUses(prev);
    }
    SsaAddAllUses(t);
    *out = t;
    return 1;
}
