// Functions of ssapeepscommon.obj, ssapeeps.obj and inline.obj, from c2.dll 17.00.61030.
// The Tuple layout is read off 17.00.61030, as in src/include/tuple.h; the
// members are declared here so their public names come out right.

class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
public:
    T value;
};
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;

struct tagSYMBOL;
struct tagSYM;
struct tagBLOCK;
struct tagFLOWGRAPH;
struct tagFUNC;
struct tagPARAMCMP;
struct tagGRAPH;

enum TyBaseType { TY_NONE };
enum TyFEAlign { TY_ALIGN };

class TupleType {
public:
    unsigned bits;                  // 0x00

    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    TupleType(TyBaseType base, unsigned short size) { Init(base, size, TY_ALIGN); }
    TyBaseType Base() const { return (TyBaseType)(bits >> 12 & 0x1f); }
    unsigned short Size() const { return bits & 0xfff; }

private:
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    TupleType type;                 // 0x10
    unsigned field_14;              // 0x14
    union { Tuple *prev; Tuple *udLink; };          // 0x18
    union { void *block; unsigned operandFlags; };  // 0x1c
    unsigned field_20;              // 0x20
    union { void *field_24; Tuple *symTuple; tagSYM *sym; }; // 0x24
    union {
        __int64 value;              // 0x28
        struct {
            tagSYM *reg;            // 0x28
            union { int field_2c; Tuple *parameters; }; // 0x2c
        };
    };
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34

    static Tuple *FindNext(Tuple *t, unsigned char kind);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *a, Tuple *b);
    static Tuple *ChangeLeafType(Tuple *t, TupleType type);
    static Tuple *UseLeaf(Tuple *t);
    static void RemoveSrc(Tuple *t, Tuple *src);
    static Tuple *PrependSrc(Tuple *t, Tuple *a);
    static Tuple *InsertSrc1(Tuple *instr, Tuple *leaf);
    static Tuple *InsertSrc2(Tuple *instr, Tuple *leaf);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    void set_ssa_DefNo(unsigned value);
};

#pragma pack(push, 1)
struct InlNode {
    char pad_0[0x20];
    tagPARAMCMP (*field_20)[];    // 0x20
    char pad_24[0xbb - 0x24];
    int field_bb;                   // 0xbb
    char pad_bf[0xe9 - 0xbf];
    unsigned short field_e9;        // 0xe9
    unsigned short field_eb;        // 0xeb
    unsigned short field_ed;        // 0xed
    unsigned char field_ef;         // 0xef
    unsigned char field_f0;         // 0xf0
    unsigned char field_f1;         // 0xf1
    unsigned char field_f2;         // 0xf2
    char pad_f3[0xfc - 0xf3];
    unsigned flags;                 // 0xfc
};

struct tagSYMBOL {
    char pad_0[0x58];
    InlNode *node;                  // 0x58
    long instantiationFlags;        // 0x5c
};

struct tagSYM {
    char pad_0[8];
    unsigned char kind;             // 8
    unsigned char flags_9;          // 9
    char pad_a[2];
    tagSYM *root;                   // 0xc
    char pad_10[0x20 - 0x10];
    unsigned number;                // 0x20
    char pad_24[4];
    int field_28;                   // 0x28
    char pad_2c[0x38 - 0x2c];
    unsigned flags;                 // 0x38
    char pad_3c[0x64 - 0x3c];
};

struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *firstTuple;              // 0x1c
};

struct tagFLOWGRAPH {
    tagBLOCK *first;                // 0
    tagBLOCK *last;                 // 4
};

struct tagFUNC {
    tagSYMBOL *symbol;              // 0
    int field_4;
    tagFLOWGRAPH *flowGraph;        // 8
    int field_c;
};

struct SsaUse {
    Tuple **sym;                    // 0
    Tuple *use;                     // 4
};

struct SsaDefUses {
    unsigned count;                 // 0
    unsigned capacity;              // 4
    SsaUse *list;                   // 8
};

struct ProfileState {
    char pad_0[0x363];
    unsigned char field_363;        // 0x363
    char pad_364[0x398 - 0x364];
    unsigned char flags;            // 0x398
};

struct DcccInfo {
    char pad_0[0x58];
    unsigned field_58;              // 0x58
    char pad_5c[0xe8 - 0x5c];
    unsigned field_e8;              // 0xe8
};

struct ThreadState {
    char pad_0[0x850];
    ProfileState *field_850;        // 0x850
    char pad_854[0xdccc - 0x854];
    DcccInfo *field_dccc;          // 0xdccc
    char pad_dcd0[0xdcf4 - 0xdcd0];
    int optimizing;                 // 0xdcf4
    char pad_dcf8[0xeae0 - 0xdcf8];
    unsigned field_eae0;            // 0xeae0
    char pad_eae4[0xeba4 - 0xeae4];
    int field_eba4;                 // 0xeba4
    char pad_eba8[0x1073c - 0xeba8];
    int pogoPhase;                  // 0x1073c
    char pad_10740[0x113f4 - 0x10740];
    tagSYM *regs;                   // 0x113f4
    char pad_113f8[0x114cc - 0x113f8];
    SsaDefUses *defUses;            // 0x114cc
};
#pragma pack(pop)

extern __declspec(thread) ThreadState tls_0;
extern const unsigned long RegAttrib[];
extern const __int64 Opcode_dope[];
extern TupleType g_103fa2e0;

enum tagMEMPOOL { MP_8 = 8 };
void freemem(tagMEMPOOL);

bool __fastcall SSGetEEAlwaysPartialInline(tagSYMBOL *sym);
void __fastcall MscCheckNoReturn(tagFUNC *func);
void __fastcall PogoCgInlBenefit(tagFUNC *func);
class BottomUpInformation {
public:
    static bool __fastcall IsReadDeterministic(tagSYMBOL *sym);
};
int __fastcall SSGetIsExpanding(tagSYMBOL *sym);
void __fastcall FgFreeDomInfoGraph(tagFLOWGRAPH *graph);
int __fastcall FgNumberBlocksHelper(tagFLOWGRAPH *graph, tagSYMBOL *sym, int verbose);
void __fastcall FgFindDominatorsGraph(tagFLOWGRAPH *graph);
void __fastcall FgFindDominatedGraph(tagFLOWGRAPH *graph);
void __fastcall GrInitUnvisited(tagGRAPH *graph);
unsigned __fastcall InlCollectBlockCmpInfo(tagFUNC *func, tagBLOCK *root, Tuple *params,
                                           tagPARAMCMP (**table)[], unsigned short *size, unsigned short *total,
                                           unsigned *effects);
unsigned char __fastcall InlGetMaxLoopSize(tagFUNC *func);
void __fastcall InlFixRelativeCmpSize(tagPARAMCMP (*t)[], unsigned long n, unsigned long d);
void __fastcall LgFreeReachInfoGraph(tagFLOWGRAPH *graph);
unsigned char __fastcall WvmComputeRegisterPressure(tagFUNC *func, void (__fastcall *visit)(tagBLOCK *, Tuple *, unsigned char),
                                               unsigned char a, int b);
unsigned char __fastcall WvmComputeMaxLifeTimes(tagFUNC *func);
void __fastcall WvmCollectDirectSubstCandidates(tagFUNC *func);
int __fastcall MscIsTupCopy(Tuple *t, int flag);
Tuple *__fastcall PpSsaFindDef(Tuple *use, Tuple **definition);
int __fastcall PpCanPropagateForward(Tuple *a, Tuple *b, Tuple *c);
void __fastcall SsaRemoveAllUses(Tuple *t);
void __fastcall SsaAddAllUses(Tuple *t);
unsigned long __fastcall LoMoveOpcode(TupleType type);
unsigned long __fastcall MapOpcode(unsigned long op);
void __fastcall PpSsaTupRemove(Tuple *t);
Tuple *__fastcall SzoRetypeLeaf(Tuple *t, TupleType type, int extra);

// The kind tests keep their mask in a value: the compiler then leaves the
// `shl`/`and` pair alone instead of turning it into a `test` (docs/codegen.md).
__forceinline int Reg12Mask(unsigned char kind)
{
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

__forceinline int Reg56Mask(unsigned char kind)
{
    int mask = (1 << kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

// Each helper below reads its leaf again, as the original does.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

__forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

// Reads that stay apart: each use of an accessor is a load of its own.
__forceinline unsigned char Read_kind(Tuple *t)
{
    _ReadWriteBarrier();
    return t->kind;
}

__forceinline tagSYM *Read_reg(Tuple *t)
{
    __assume(t != 0);
    return t->reg;
}

// Whether a leaf is a physical register.
__forceinline bool IsPhysReg(Tuple *leaf)
{
    if (Read_kind(leaf) != 1)
        return false;
    tagSYM *reg = Read_reg(leaf);
    return reg && reg->kind == 1;
}

// Whether SSA covers a leaf: not a register with a fixed use.
__forceinline bool InSsa(Tuple *leaf)
{
    unsigned char kind = Read_kind(leaf);
    if (!Reg12Mask(kind) && !Reg56Mask(kind))
        return false;
    if (kind == 1) {
        tagSYM *reg = Read_reg(leaf);
        if (reg && reg->kind == 1 && (RegAttrib[reg->number] & 4))
            return false;
    }
    return true;
}

__forceinline Tuple *Read_prev(Tuple *t)
{
    __assume(t != 0);
    return t->prev;
}

// The definition an SSA leaf refers to.
__forceinline Tuple *SsaDef(Tuple *leaf)
{
    if (!InSsa(leaf))
        return 0;
    return leaf->prev;
}

__forceinline DcccInfo *Dccc(ThreadState *state)
{
    __assume(state != 0);
    return state->field_dccc;
}

__forceinline SsaDefUses *DefUses(ThreadState *state)
{
    __assume(state != 0);
    return state->defUses;
}

__forceinline char Read_field_363(ThreadState *state)
{
    char value = state->field_850->field_363;
    __assume(state != 0);
    return value;
}

__forceinline unsigned UseCount(ThreadState *state, Tuple *def)
{
    unsigned number = def->field_14 >> 2;
    __assume(state != 0);
    return state->defUses[number].count;
}

// @ 0x101ae5c0 open 96% frame: with the tuple-kind masks computed apart and the block order forced, what is left is the slot of the TupleType the constructor fills (the original shares the one of idx), and registers
int __fastcall PpSsaShuffleToScalar(Tuple *t, Tuple **out)
{
    int base = t->type.Base();
    if (!(base == 0xc && t->type.Size() <= 0x10) && !(base == 0xd && t->type.Size() <= 0x10) &&
        !(base == 0xe && t->type.Size() <= 0x10))
        return 0;

    Tuple *src1 = t->src;
    if (!src1)
        return 0;
    Tuple *src2 = src1->next;
    if (!src2)
        return 0;
    Tuple *src3 = src2->next;
    __int64 n;
    if (src3) {
        if (src3->kind != 7)
            return 0;
        *(__int64 volatile *)&n = src3->value;
        *(unsigned *)&n = *(unsigned char *)&n;
        ((unsigned *)&n)[1] = 0;
    }

    unsigned elemSize;
    switch (t->opcode) {
    case 0x3d5:
    case 0x28c:
        n &= 1;
        elemSize = 8;
        break;
    case 0x28d:
    case 0x3d6:
        n &= 3;
        elemSize = 4;
        break;
    case 0x2a8:
    case 0x3e4:
        n = 1;
        elemSize = 8;
        break;
    case 0x2aa:
    case 0x3e6:
        n = 0;
        elemSize = 8;
        break;
    default:
        return 0;
    }

    Tuple *dst = t->dst;
    if (!dst || !SsaDef(dst) || dst->kind != 1 || !dst->reg || dst->reg->kind != 1)
        return 0;

    unsigned idx = dst->field_14 >> 2;
    for (unsigned i = 0; i < DefUses(&tls_0)[idx].count; ++i) {
        Tuple **name = DefUses(&tls_0)[idx].list[i].sym;
        Tuple *use = DefUses(&tls_0)[idx].list[i].use;
        if (use->opcode == 0x52a)
            return 0;
        if ((*name)->reg->field_28 != 0)
            return 0;
        if ((MscIsTupCopy(use, 0) ? use : *name)->type.Size() > elemSize)
            return 0;
    }

    Tuple *defSrc;
    int propagate;
    {
        Tuple *defLeaf;
        Tuple *def = PpSsaFindDef(src1, &defLeaf);
        if (!def)
            return 0;
        defSrc = def->src;
        if (MscIsTupCopy(def, 0) && (defSrc->kind == 6 || defSrc->kind == 2) && !(defSrc->operandFlags & 0x100) &&
            defSrc->type.Size() >= (n + 1) * elemSize && PpCanPropagateForward(defSrc, def, t))
            propagate = 1;
        else
            propagate = 0;

        Tuple *use = DefUses(&tls_0)[idx].list[0].use;
        SsaRemoveAllUses(t);
        if (Read_field_363(&tls_0) && n != 0 &&
            (!propagate || UseCount(&tls_0, defLeaf) != 0) && MscIsTupCopy(use, 0) &&
            KindOf(use->src) == 1 && (KindOf(use->dst) == 2 || KindOf(use->dst) == 6) && DefUses(&tls_0)[idx].count == 1 &&
            (t->next == use || PpCanPropagateForward(src1, t->next, use))) {
            SsaAddAllUses(t);
            SsaRemoveAllUses(use);
            Tuple::RemoveSrc(use, use->src);
            Tuple::InsertSrc1(use, Tuple::UseLeaf(src1));
            if (elemSize == 4) {
                Tuple::InsertSrc2(use, Tuple::MakeIntConst(g_103fa2e0, n));
                use->opcode = MapOpcode((Opcode_dope[use->opcode] & 0x4000000) ? 0x310 : 0x247);
            } else {
                use->opcode = MapOpcode((Opcode_dope[use->opcode] & 0x4000000) ? 0x32d : 0x145);
            }
            SsaAddAllUses(use);
            PpSsaTupRemove(t);
            *out = use->next;
            return 1;
        }
        SsaAddAllUses(t);
    }

    Tuple *leaf;
    TupleType type;
    if (propagate) {
        leaf = Tuple::UseLeaf(defSrc);
        leaf->operandFlags &= ~0x40;
        type = TupleType(t->type.Base(), (unsigned short)elemSize);
        SzoRetypeLeaf(leaf, type, (int)n * elemSize);
    } else {
        if (n != 0)
            return 0;
        type = t->type;
        leaf = Tuple::UseLeaf(src1);
        leaf->operandFlags &= ~0x40;
    }
    SsaRemoveAllUses(t);
    Tuple::RemoveSrc(t, src1);
    Tuple::RemoveSrc(t, src2);
    if (src3)
        Tuple::RemoveSrc(t, src3);
    Tuple::PrependSrc(t, leaf);
    SsaAddAllUses(t);
    t->opcode = MapOpcode(LoMoveOpcode(type));
    *out = t->next;
    return 1;
}

extern TupleType g_103fa300;
int __fastcall PpDstUse(Tuple *a, Tuple *b);
int __fastcall PpSsaCanReplaceByAnotherRegister(Tuple *t, Tuple *reg);
int __fastcall PpSsaMdCanDelete(Tuple *t);
Tuple *__fastcall PpSsaSimpleHigh32BitsZero(Tuple *t);
int __fastcall PpSsaHigh32BitsZero(Tuple *t, int flag, int *out);
tagSYM *__fastcall RegGetSubReg(tagSYM *reg, int offset, int flag);

__forceinline unsigned Number(tagSYM *reg)
{
    unsigned number = reg->number;
    _ReadWriteBarrier();
    return number;
}

__forceinline int IsZeroExtension(Tuple *t, Tuple *src, int *high)
{
    if (t->opcode == 0x13b)
        return 1;
    if (t->opcode == 0x161 && SsaDef(src) && PpSsaHigh32BitsZero(src, 0, high))
        return 1;
    return 0;
}

// @ 0x10076630 open 90% regalloc: with the tuple-kind masks computed apart and the block order forced, the same instructions but for the registers and slots of use, name and extends in the use-list loop
int __fastcall PpSsaMov(Tuple *t, Tuple **out)
{
    Tuple *src = t->src;
    if (!IsPhysReg(src))
        return 0;
    Tuple *dst = t->dst;
    if (!SsaDef(dst) || !SsaDef(src))
        return 0;

    if (IsPhysReg(dst)) {
        if (PpDstUse(src, t))
            return 0;
    } else {
        if (Read_kind(dst) != 2)
            return 0;
        tagSYM *sym = dst->sym;
        if (dst->operandFlags & 0x2100)
            return 0;
        if (tls_0.defUses[dst->field_14 >> 2].count == 0 && PpSsaMdCanDelete(t) && sym->kind == 4 &&
            !(sym->flags_9 & 2)) {
            *out = t->next;
            PpSsaTupRemove(t);
            return 1;
        }
        return 0;
    }

    if (Dccc(&tls_0)->field_58 && Number(dst->reg) == Dccc(&tls_0)->field_58)
        return 0;
    if (((Dccc(&tls_0)->field_e8 & 0x4000000) || (Dccc(&tls_0)->field_e8 & 0x8000000)) &&
        dst->reg == &tls_0.regs[6])
        return 0;

    Tuple *srcDef = src->prev;
    int extends = 0;
    int result = 0;
    unsigned idx = dst->field_14 >> 2;
    int size = src->type.Size();
    int ignoreHigh;
    if (t->opcode == 0x13b || (t->opcode == 0x161 && SsaDef(src) && PpSsaSimpleHigh32BitsZero(src))) {
        ignoreHigh = 1;
    } else {
        int zero = IsZeroExtension(t, src, &extends);
        ignoreHigh = extends ? 0 : zero;
    }
    extends = ignoreHigh;

    unsigned i = 0;
    while (i < tls_0.defUses[idx].count) {
        Tuple **sym = DefUses(&tls_0)[idx].list[i].sym;
        Tuple *use = DefUses(&tls_0)[idx].list[i].use;
        Tuple *name = *sym;
        do {
            if (name->type.Size() > size) {
                if (size != 4 || t->opcode != 0x161)
                    break;
                if (use->opcode != 0x13b && !(name->operandFlags & 0x80))
                    break;
            }
            if (!(name->operandFlags & 0x80) || !extends) {
                if (!PpSsaCanReplaceByAnotherRegister(use, name))
                    break;
                if (!IsPhysReg(use->dst) && (t->opcode != 0x13b || DefUses(&tls_0)[idx].count != 1))
                    break;
                if (t->field_2c != use->field_2c)
                    break;
            }
            if (!PpCanPropagateForward(t->src, t, use))
                break;
            name = *sym;
            SsaRemoveAllUses(use);
            Tuple *leaf = *sym;
            if (!(leaf->operandFlags & 0x80) && leaf->type.Size() > size) {
                use->opcode = MapOpcode(0x161);
                Tuple::ChangeLeafType(use->src, g_103fa300);
                Tuple *wide = use->src;
                wide->reg = RegGetSubReg(&tls_0.regs[wide->reg->root->number], 0x20, 0);
            }
            Tuple *next;
            for (Tuple *p = use->src; p; p = next) {
                next = p->next;
                if (InSsa(p) && Read_prev(p) == dst && Read_prev(p) &&
                    ((p->operandFlags & 0x80) || p == name)) {
                    TupleType type = p->type;
                    Tuple *replaced = Tuple::ReplaceSrc(use, p, t->src);
                    if (replaced->type.Size() != type.Size())
                        SzoRetypeLeaf(replaced, type, 0);
                    replaced->field_14 &= ~3u;
                    replaced->set_ssa_DefNo(0);
                    replaced->prev = srcDef;
                    result = 1;
                }
            }
            SsaAddAllUses(use);
        } while (0);
        if (tls_0.defUses[idx].list[i].sym == sym)
            ++i;
    }

    if (result)
        *out = t->next;
    if (DefUses(&tls_0)[idx].count == 0) {
        *out = t->next;
        PpSsaTupRemove(t);
        result = 1;
    }
    return result;
}

// The size is read again at every use.
static __forceinline unsigned FuncSize(ThreadState *state)
{
    __assume(state != 0);
    return state->field_eae0;
}

typedef tagPARAMCMP (*CmpTable)[];

// The table lives in this helper: its stack slot is then free for other values
// before the call, as in the original.
static __forceinline CmpTable Collect(tagFUNC *func, tagBLOCK *first, Tuple *t, unsigned short &size,
                                      unsigned short &total, unsigned &effects)
{
    CmpTable table;
    total = 0;
    InlCollectBlockCmpInfo(func, first, t, &table, &size, &total, &effects);
    return table;
}

// @ 0x10083710 forced 0,2,3,4,5,6,7,9,10,11,12,13,14,16,19,20,23,25,26,21,22,17,18,15,1/8,24; prio node last; reg scaled ecx; conv ?WvmComputeRegisterPressure@@YIEPAUtagFUNC@@P6IXPAUtagBLOCK@@PAVTuple@@E@ZEH@Z dead=2,3; reg t582 eax; reg t559 edx; order 8 16 < 15
void __fastcall InlCollectInfo(tagFUNC *func)
{
    unsigned effects = 0;
    tls_0.field_eba4 = 0;
    if (tls_0.pogoPhase == 1)
        PogoCgInlBenefit(func);
    else if (!SSGetEEAlwaysPartialInline(func->symbol))
        MscCheckNoReturn(func);

    tagSYMBOL *sym = func->symbol;
    if (!(sym->instantiationFlags & 0x40) || !tls_0.optimizing || !sym->node)
        return;
    if (!BottomUpInformation::IsReadDeterministic(sym) && !NoCodeGenPass.value)
        return;
    if (SSGetIsExpanding(sym))
        return;

    Tuple *t = Tuple::FindNext(func->flowGraph->first->firstTuple, 0x17);
    tls_0.field_eae0 = 0;
    for (Tuple *p = t->parameters; p; p = p->next)
        ((tagSYM *)p->sym)->root->flags &= ~1;

    FgFreeDomInfoGraph(func->flowGraph);
    FgNumberBlocksHelper(func->flowGraph, func->symbol, 1);
    FgFindDominatorsGraph(func->flowGraph);
    FgFindDominatedGraph(func->flowGraph);
    GrInitUnvisited((tagGRAPH *)func->flowGraph);

    unsigned short size;
    unsigned short total;
    CmpTable table = Collect(func, func->flowGraph->first, t, size, total, effects);

    InlNode *node = func->symbol->node;
    node->field_20 = table;
    node->field_bb = (int)FuncSize(&tls_0) > 0 ? (int)FuncSize(&tls_0) : 1;
    node->field_e9 = size;
    node->field_eb = total;
    node->flags = (node->flags & ~0x20) | (((effects == 0) << 5) & 0x20);
    node->flags = (node->flags & ~0x10) | (((func->field_c != 0) << 4) & 0x10);

    unsigned char loopSize = InlGetMaxLoopSize(func);
    unsigned scaled;
    if (loopSize && FuncSize(&tls_0))
        scaled = (unsigned char)(loopSize * 0xfe / FuncSize(&tls_0) + 1);
    else
        scaled = 0;
    unsigned long count = size; // read before the store below
    node->field_f0 = (unsigned char)scaled;
    InlFixRelativeCmpSize(table, count, FuncSize(&tls_0));
    unsigned short ed = node->field_ed;
    if (ed && FuncSize(&tls_0))
        ed = (unsigned short)(ed * 0xfffe / FuncSize(&tls_0) + 1);
    else
        ed = 0;
    node->field_ed = ed;

    if (tls_0.field_850->flags & 2) {
        node->field_f1 = WvmComputeRegisterPressure(func, 0, 0, 0);
        node->field_f2 = WvmComputeMaxLifeTimes(func);
        WvmCollectDirectSubstCandidates(func);
    }
    freemem(MP_8);
    FgFreeDomInfoGraph(func->flowGraph);
    LgFreeReachInfoGraph(func->flowGraph);
}
