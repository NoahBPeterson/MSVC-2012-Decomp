// @ 0x100b00b0 open 89% regalloc: written branch by branch from the original. Left: the 8-aligned frame (frame align on applies); t in edi and next in ebx (reg refuses both, other values hold them); and, probably from the profile, 0x13b tested before the switch, FWvmSafe compared with 0 and not with a register, a second epilogue. counts entry=1000 fill gave 90% and still another code size; fit found no register line
// The final lowering pass over every instruction of the function (finlower.obj).
// build: /O2

struct tagBV;
class Tuple;
struct tagMOD;

// The symbol a source name stands for, as far as this file reads it.
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;                 // 0x20
    char field_24[0x10];
    unsigned char field_34;         // 0x34
};

// A register or variable. The machine's registers are a table of these.
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;              // 0x04
    unsigned char storage;          // 0x08
    char field_9[3];
    tagSYM *base;                   // 0x0c: the widest register it is a part of
    char field_10[8];
    Tuple *uses;                    // 0x18: not null when something after it reads it
    int field_1c;
    unsigned long number;           // 0x20
    long size, offset;              // 0x24: its bits in the widest register
    Tuple *constant;                // 0x2c: the constant this symbol holds
    char field_30[0x34];
};

enum TyBaseType { TY_UNKNOWN = 0 };
enum TyFEAlign { TY_ALIGN_DEFAULT = 0 };
enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };

class TupleType {
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
public:
    unsigned bits;                  // bits 0..11: the size, bits 12..16: the base type
    TupleType() {}
    TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    unsigned short Size() const { return (unsigned short)bits & 0xfff; }
    static bool EquivType(const TupleType &a, const TupleType &b);
};

enum { KIND_REG = 1, KIND_EA = 5, KIND_CONST = 7, KIND_REGSET = 10, KIND_BLOCK_END = 0x18 };

class Tuple {
public:
    void *vtable;
    Tuple *next;                    // 0x04
    unsigned long opcode;           // 0x08
    unsigned char kind;             // 0x0c
    unsigned char isInstr : 1;      // 0x0d
    unsigned char field_e[2];
    TupleType type;                 // 0x10
    int field_14;
    Tuple *prev;                    // 0x18
    unsigned scale : 4;             // 0x1c: of an address leaf's index
    unsigned field_1c_4 : 4;
    unsigned isVolatile : 1;
    unsigned field_1c_9 : 23;
    unsigned short line;            // 0x20
    unsigned short field_22;
    union { tagSYM *sym; tagBV *regs; };            // 0x24
    union {
        __int64 value;              // 0x28: of a constant
        struct { tagSYM *reg; tagSYM *indirectSym; };       // 0x28, 0x2c
    };
    Tuple *src;                     // 0x30: of an address leaf, the base
    Tuple *dst;                     // 0x34: of an address leaf, the index
    long offset;                    // 0x38
    unsigned char field_3c;

    static void Remove(Tuple *t, int how);
    static void Free(Tuple *t);
    static Tuple *AppendDst(Tuple *t, Tuple *leaf);
    static Tuple *AppendSrc(Tuple *t, Tuple *leaf);
    static Tuple *InsertSrc1(Tuple *t, Tuple *leaf);
    static Tuple *InsertSrc2(Tuple *t, Tuple *leaf);
    static void RemoveSrc(Tuple *t, Tuple *leaf);
    static void RemoveDst(Tuple *t, Tuple *leaf);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *leaf);
    static Tuple *ReplaceDst(Tuple *t, Tuple *old, Tuple *leaf);
    static Tuple *ReplaceAndUnlinkSrc(Tuple *t, Tuple *old, Tuple *leaf);
    static void ReplaceBranchTarget(Tuple *t, Tuple *label, int);
    static unsigned char AreSameFinalLeaf(Tuple *a, Tuple *b);
    static Tuple *ChangeLeafType(Tuple *leaf, TupleType type);
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *UseLeaf(Tuple *leaf);
    static Tuple *FindDstRegInterf(Tuple *t, tagSYM *sym);
    static Tuple *FindPrev(Tuple *t, unsigned char kind);
    static __int64 FixIval(__int64 value, TupleType type);
    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *MakeLabel(tagSYMBOL *symbol);
    static Tuple *MakePhysReg(unsigned long reg, TupleType type);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeEa(unsigned long opcode, TupleType type, tagSYM *sym, long offset, Tuple *base, Tuple *index);
    static Tuple *MakeIndir(unsigned long opcode, TupleType type, tagSYM *sym, long offset, Tuple *base, Tuple *index,
                            unsigned int n, unsigned char cc);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
};

struct LoBlock {
    char field_0[0x1c];
    Tuple *first;                   // 0x1c
    Tuple *end;                     // 0x20
};
struct LoBody {
    LoBlock *first, *last;
};
struct tagFUNC {
    char field_0[8];
    LoBody *body;                   // 0x08
    char field_c[0x48 - 0xc];
    int baseLine;                   // 0x48
    char field_4c[0xe4 - 0x4c];
    unsigned flags_e4;              // 0xe4
};
struct tagMOD {
    char field_0[0x35c];
    unsigned short cpu;             // 0x35c
    char field_35e[6];
    unsigned char field_364;        // 0x364
};

// A sparse bit vector.
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    unsigned __int64 bits;
    tagSBV *next;
};
#pragma pack(pop)
struct tagBV {
    tagSBV *head;
};
extern const unsigned __int64 BIT_masks[];

enum { REG_EBP = 6, REG_FLAGS = 0x161 };

class ValidateNoWorkerWrite {};
template<class T, class V> class AccessControlled {
    T value;
public:
    __forceinline operator T() const { return value; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern const char Opcode_oprnum[];
extern const __int64 Opcode_dope[];
extern TupleType g_103fa638, g_103fa63c, g_103fa64c, g_103fa650, g_103fa654, g_103fa658;
extern const TupleType g_103e8184, g_103e8188, g_103e818c;
extern const TupleType g_103e7368, g_103e736c, g_103e7370;

extern __declspec(thread) int tls_dcb0;             // the line in the source file
extern __declspec(thread) int tls_dcbc;             // the line in the function
extern __declspec(thread) tagSYM *tls_113f4;        // the machine's registers
extern __declspec(thread) int tls_dcf4;
extern __declspec(thread) int tls_dd08;
extern __declspec(thread) int tls_ec38;
extern __declspec(thread) tagMOD *tls_850;

unsigned char SbvTestBit(tagBV *bv, unsigned long bit);
unsigned long MapOpcode(unsigned long opcode);
void LoFinalXorRegReg(Tuple *t, int setCC);
int LoFinalLEAtoMOV(Tuple *t);
int LoFinalAddSubToIncDecWithLiveCCIsOk(Tuple *t, tagSYM *sym);
int LfTryAnd0ToXorPeep(Tuple *t);
void TrySignBitTestPeep(Tuple *t);
void MscVolatileCleanup(tagFUNC *func);
tagSYM *MscGetCorrespondingXMMRegister(tagSYM *reg, int);
int MdmRegsEqual(tagSYM *a, tagSYM *b);
Tuple *PpExtraCompare(Tuple *t, tagSYM **live, int, int, int *changed);
tagSYM *RegGetSubRegIfCan(tagSYM *reg, int bits, int);
Tuple *SzoRetypeLeaf(Tuple *leaf, TupleType type, int);
void CCSetUse(Tuple *t);
tagSYMBOL *newlabel();
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
__declspec(noreturn) void assert(const wchar_t *file, int line);

// Fields the original reads again at every use.
#define READ_AGAIN(type, field) \
    template<class T> static __forceinline type Read_##field(T *p) { return *(type volatile *)&p->field; }
typedef Tuple *TuplePointer;
typedef tagSYM *SymPointer;
typedef tagSYMBOL *SymbolPointer;
READ_AGAIN(TuplePointer, next)
READ_AGAIN(TuplePointer, constant)
READ_AGAIN(SymPointer, sym)
READ_AGAIN(SymbolPointer, symbol)
READ_AGAIN(unsigned long, opcode)
READ_AGAIN(unsigned long, number)
READ_AGAIN(unsigned char, kind)
READ_AGAIN(__int64, value)

// The same with an assertion, which leaves the read in the compare that uses it.
template<class T> static __forceinline tagSYM *RegOf(T *leaf)
{
    __assume(leaf != 0);
    return leaf->reg;
}
template<class T> static __forceinline __int64 ValueOf(T *leaf)
{
    __assume(leaf != 0);
    return leaf->value;
}
template<class T> static __forceinline Tuple *BaseOf(T *leaf)
{
    __assume(leaf != 0);
    return leaf->src;
}
template<class T> static __forceinline Tuple *IndexOf(T *leaf)
{
    __assume(leaf != 0);
    return leaf->dst;
}

// The kind goes through a register before it is tested: the assertion stands after the read.
static __forceinline unsigned char KindOf(Tuple *leaf)
{
    unsigned char kind = leaf->kind;
    __assume(leaf != 0);
    return kind;
}

static __forceinline tagSYM *FlagsReg()
{
    return &tls_113f4[REG_FLAGS];
}

static __forceinline bool MayRewrite()
{
    return tls_dcf4 && !FWvmSafe;
}

static __forceinline unsigned char Has364()
{
    unsigned char has = tls_850->field_364;
    __assume(tls_850 != 0);
    return has;
}

static __forceinline bool IsReg(Tuple *leaf)
{
    return Read_kind(leaf) == KIND_REG;
}

// The same for the second operand.
static __forceinline bool IsNextReg(Tuple *leaf)
{
    return KindOf(Read_next(leaf)) == KIND_REG;
}
static __forceinline bool IsNextConst(Tuple *leaf)
{
    return KindOf(Read_next(leaf)) == KIND_CONST;
}

// Tests of the kind against a set. The mask is kept in a local, or the test of it becomes a `test`.
static __forceinline int KindMask(Tuple *leaf, int kinds)
{
    int mask = (1 << Read_kind(leaf)) & kinds;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline int SymMask(Tuple *leaf) { return KindMask(leaf, 6); }
static __forceinline int OperandMask(Tuple *leaf) { return KindMask(leaf, 0x7e); }
static __forceinline int ConstMask(Tuple *leaf) { return KindMask(leaf, 0x180); }
static __forceinline int MemSymMask(Tuple *leaf)
{
    int mask = (1 << leaf->kind) & 0x18;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline bool IsVolatileLeaf(Tuple *leaf)
{
    return OperandMask(leaf) && leaf->isVolatile;
}
static __forceinline bool IsVolatileNext(Tuple *leaf)
{
    return OperandMask(Read_next(leaf)) && Read_next(leaf)->isVolatile;
}

// Whether something reads what the leaf writes.
static __forceinline bool IsUsed(Tuple *leaf)
{
    return leaf && SymMask(leaf) && leaf->sym->uses;
}

static __forceinline bool Overlaps(tagSYM *a, tagSYM *b)
{
    return a == b || (a->offset < b->offset + b->size && b->offset < a->offset + a->size);
}

// Tuple::FindSrcRegInterf, Tuple::FindDstRegInterf and SbvTestBit as the link inlined them here.
static __forceinline Tuple *FindSrcRegInterf(Tuple *p, tagSYM *sym)
{
    tagSYM *base = sym->base;
    while (p) {
        if (p->kind == KIND_REG && p->reg && p->reg->base == base && Overlaps(p->reg, sym))
            return p;
        if (p->kind == KIND_REGSET && SbvTestBit(p->regs, base->number))
            return p;
        p = p->next;
    }
    return p;
}

static __forceinline bool TestBit(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63;
    tagSBV *node;
    for (node = bv->head; node; node = node->next) {
        if (node->firstBit >= first)
            break;
    }
    if (!node || node->firstBit != first)
        return false;
    return (node->bits & BIT_masks[bit & 63]) != 0;
}

static __forceinline Tuple *FindDstRegInterf(Tuple *t, tagSYM *sym)
{
    tagSYM *base = sym->base;
    Tuple *p = t->dst;
    while (p) {
        if (p->kind == KIND_REG) {
            tagSYM *reg = p->reg;
            if (reg && reg->base == base && Overlaps(reg, sym))
                return p;
        } else if (p->kind == KIND_REGSET && TestBit(p->regs, base->number)) {
            return p;
        }
        p = p->next;
    }
    return p;
}

static __forceinline void CopyVolatile(Tuple *to, Tuple *from)
{
    unsigned isVolatile = from->isVolatile;
    __assume(from != 0);
    to->isVolatile = isVolatile;
}

static __forceinline unsigned char Cc(Tuple *leaf)
{
    unsigned char cc = leaf->field_3c;
    __assume(leaf != 0);
    return cc;
}

// [reg*1] without a symbol takes more bytes than [reg+reg*1].
static __forceinline void RewriteOpscale(Tuple *t, Tuple *leaf)
{
    if (Read_opcode(leaf) == 0x501 && leaf->scale == 1 && !leaf->indirectSym) {
        Tuple *made;
        if (leaf->kind == KIND_EA)
            made = Tuple::MakeEa(0x4ff, leaf->type, 0, leaf->offset, leaf->dst, leaf->dst);
        else
            made = Tuple::MakeIndir(0x4ff, leaf->type, 0, leaf->offset, leaf->dst, leaf->dst, (unsigned)leaf->reg,
                                    Cc(leaf));
        CopyVolatile(made, leaf);
        Tuple::ReplaceSrc(t, leaf, made);
    }
}

// ebp as the base needs an offset byte: make it the index.
static __forceinline bool HasEbpBase(Tuple *leaf)
{
    return Read_opcode(leaf) == 0x4ff && BaseOf(leaf)->reg == &tls_113f4[REG_EBP] && !leaf->scale;
}
static __forceinline Tuple *MakeSwapped(Tuple *leaf)
{
    Tuple *made;
    if (leaf->kind == KIND_EA)
        made = Tuple::MakeEa(0x4ff, leaf->type, leaf->indirectSym, leaf->offset, leaf->dst, leaf->src);
    else
        made = Tuple::MakeIndir(0x4ff, leaf->type, leaf->indirectSym, leaf->offset, leaf->dst, leaf->src,
                                (unsigned)leaf->reg, Cc(leaf));
    CopyVolatile(made, leaf);
    return made;
}
static __forceinline void RewriteEbpSrc(Tuple *t, Tuple *leaf)
{
    if (HasEbpBase(leaf))
        Tuple::ReplaceSrc(t, leaf, MakeSwapped(leaf));
}
static __forceinline void RewriteEbpDst(Tuple *t, Tuple *leaf)
{
    if (HasEbpBase(leaf))
        Tuple::ReplaceDst(t, leaf, MakeSwapped(leaf));
}

static __forceinline bool HoldsZero(Tuple *leaf)
{
    return leaf->sym->storage == 0xd && KindOf(Read_constant(leaf->sym)) == KIND_CONST && !Read_constant(leaf->sym)->value;
}

static __forceinline Tuple *RemoveSelf(Tuple *t)
{
    t = t->prev;
    Tuple::Remove(t->next, 0);
    return t;
}

// The same as RemoveSelf, with Tuple::Remove inlined.
static __forceinline Tuple *UnlinkSelf(Tuple *t)
{
    t = t->prev;
    Tuple *dead = t->next;
    dead->prev->next = dead->next;
    dead->next->prev = dead->prev;
    Tuple::Free(dead);
    return t;
}

static __forceinline bool IsOneOf(const TupleType &type, const TupleType &a, const TupleType &b, const TupleType &c)
{
    return TupleType::EquivType(type, a) || TupleType::EquivType(type, b) || TupleType::EquivType(type, c);
}

static __forceinline void MakeThreeOperands(Tuple *t)
{
    Tuple *rest = Tuple::Copy(t->dst, MEMPOOL_DEFAULT);
    t->src = rest;
    rest->next = Tuple::Copy(t->dst, MEMPOOL_DEFAULT);
}

static __forceinline bool IsWide(const TupleType &type)
{
    if (IsOneOf(type, g_103e7370, g_103e736c, g_103e7368))
        return true;
    if (type.BaseType() == 0xc && type.Size() <= 0x10)
        return true;
    if (type.BaseType() == 0xd && type.Size() <= 0x10)
        return true;
    if (type.BaseType() == 0xe && type.Size() <= 0x10)
        return true;
    return false;
}

static __forceinline bool IsXmmNumber(Tuple *leaf)
{
    return Read_number(leaf->reg) >= 0x90 && Read_number(leaf->reg) <= 0x15f;
}

// A move between registers without a type that needs more: with the whole xmm registers it is shorter.
static __forceinline void UseXmm(Tuple *t, Tuple *dst, Tuple *src)
{
    if (IsWide(dst->type) || IsWide(src->type))
        return;
    t->opcode = MapOpcode(0x13d);
    src->type = g_103fa658;
    dst->type = g_103fa658;
    src->reg = MscGetCorrespondingXMMRegister(src->reg, 0);
    dst->reg = MscGetCorrespondingXMMRegister(dst->reg, 0);
    src->sym = src->reg;
    dst->sym = dst->reg;
}

// x & 0xff, x & 0xffff and x & 0xffffffff are moves with zero extension, when nothing reads the flags.
static __forceinline bool AndToMove(Tuple *t)
{
    Tuple *flags = Tuple::FindDstRegInterf(t, FlagsReg());
    if (SymMask(flags) && flags->sym->uses)
        return false;
    TupleType type;
    unsigned long opcode;
    Tuple *mask = Read_next(t->src);
    if (Read_value(mask) == 0xff) {
        type.bits = g_103fa64c.bits;
        opcode = 0x160;
    } else if (Read_value(mask) == 0xffff) {
        type.bits = g_103fa650.bits;
        opcode = 0x162;
    } else if (Read_value(mask) == 0xffffffff) {
        type.bits = g_103fa654.bits;
        opcode = 0x161;
    } else {
        return false;
    }
    if (!((unsigned short)(t->type.bits ^ type.bits) & 0xfff))
        opcode = 0x13b;
    tagSYM *part = RegGetSubRegIfCan(t->src->reg, (type.bits & 0xfff) * 8, 0);
    if (!part)
        return false;
    Tuple::RemoveDst(t, flags);
    Tuple::RemoveSrc(t, t->src->next);
    t->src->reg = part;
    Tuple::ChangeLeafType(t->src, type);
    t->opcode = MapOpcode(opcode);
    return true;
}

// An instruction whose second operand does nothing: x + 0, x & -1, x | 0.
static __forceinline void LoFinalNoopInst(Tuple *t, tagSYM **live)
{
    unsigned opcode = t->opcode;
    if (!opcode || opcode >= 0x4f5 || Opcode_oprnum[opcode] != 2 || !(Opcode_dope[opcode] & 0x40))
        return;
    Tuple *src = t->src;
    if (!IsNextConst(src))
        return;
    int neutral;
    if (opcode == 3 || opcode == 0x29e)
        neutral = 0;
    else if (opcode == 0xa)
        neutral = -1;
    else if (opcode == 0x16d)
        neutral = 0;
    else
        return;
    Tuple *constant = src->next;
    if (constant->value == Tuple::FixIval(neutral, constant->type) && !*live)
        Tuple::Remove(t, 0);
}

void LoFinalLower(tagFUNC *func)
{
    tagSYM *live = 0;               // the flags the instruction sets, when something reads them
    Tuple *label = 0;
    Tuple *a, *b;
    Tuple *end = func->body->last->end;
    Tuple *next;
    for (Tuple *t = func->body->first->first->next; t != end; t = next) {
        next = t->next;
        if (!t->isInstr)
            continue;
        tls_dcbc = t->line;
        if (t->line)
            tls_dcb0 = t->line + func->baseLine;
        Tuple *srcs = t->src;
        if (IsUsed(FindSrcRegInterf(srcs, FlagsReg()))) {
            live = 0;
            _ReadWriteBarrier();    // keeps the branch: without it c2 makes neg/sbb/and of it
        }
        Tuple *flags = FindDstRegInterf(t, FlagsReg());
        if (IsUsed(flags))
            live = flags->sym;
        if (srcs) {
            RewriteOpscale(t, srcs);
            RewriteEbpSrc(t, t->src);
            if (Read_next(t->src))
                RewriteEbpSrc(t, Read_next(t->src));
        }
        if (t->dst)
            RewriteEbpDst(t, t->dst);

        unsigned long opcode = t->opcode;
        switch (opcode) {
        case 0x13b: {
            Tuple *src = t->src;
            if (MemSymMask(src)) {
                if (!(src->kind == 3 && Read_symbol(Read_sym(src)) && Read_symbol(Read_sym(src))->field_34 == 1 &&
                      (Read_symbol(Read_sym(src))->flags & 0x1000))) {
                    t->opcode = MapOpcode(0x114);
                    continue;
                }
            }
            if (!IsReg(t->dst))
                break;
            if (!live) {
                if (opcode == 0x13b) {
                    a = t->dst;
                    b = src;
                }
                if (ConstMask(src) && !src->value) {
                    LoFinalXorRegReg(t, 1);
                    break;
                }
                if (KindOf(a) == KIND_REG && IsReg(b) && HoldsZero(b) && a->reg != b->reg) {
                    Tuple::Free(b);
                    LoFinalXorRegReg(t, 1);
                    break;
                }
            }
            if (IsReg(src) && t->dst->reg == src->reg)
                t = UnlinkSelf(t);
            break;
        }
        case 0x32: {
            int changed;
            next = PpExtraCompare(t, &live, 0, 0, &changed);
            if (changed)
                continue;
            if (Read_opcode(t) == 0x32) {
                a = t->src;
                if (IsReg(a) && HoldsZero(a)) {
                    b = a;
                    a = a->next;
                } else {
                    b = a->next;
                }
            }
            Tuple *src = t->src;
            if (IsReg(src) && IsNextConst(src) && !Read_next(src)->value) {
                t->opcode = MapOpcode(0x2a4);
                Tuple *zero = src->next;
                Tuple::ReplaceAndUnlinkSrc(t, zero, t->src);
                Tuple::Free(zero);
            }
            break;
        }
        case 0x10a: {
            Tuple *rest = t->src;
            t->opcode = MapOpcode(0x21b);
            MakeThreeOperands(t);
            t->src->next->next = rest;
            if (!rest)
                Tuple::AppendDst(t, Tuple::MakePhysReg(REG_FLAGS, g_103fa63c));
            break;
        }
        case 0x10b: {
            Tuple *rest = t->src->next;
            t->opcode = MapOpcode(2);
            MakeThreeOperands(t);
            t->src->next->next = rest;
            break;
        }
        case 0x10c:
            Tuple::Remove(t, 0);
            continue;
        case 0x10f:
            Tuple::InsertSrc1(t, Tuple::UseLeaf(t->dst));
            Tuple::InsertSrc2(t, Tuple::UseLeaf(t->dst));
            if (IsOneOf(t->type, g_103e8184, g_103e8188, g_103e818c))
                t->opcode = MapOpcode(0x364);
            else
                t->opcode = MapOpcode(0x1ac);
            break;
        case 0x110:
            LoFinalXorRegReg(t, 0);
            break;
        case 0x111:
            MakeThreeOperands(t);
            if (IsOneOf(t->type, g_103e8184, g_103e8188, g_103e818c))
                t->opcode = MapOpcode(0x3e9);
            else
                t->opcode = MapOpcode(0x1ff);
            break;
        case 0x112:
            MakeThreeOperands(t);
            if (IsOneOf(t->type, g_103e8184, g_103e8188, g_103e818c))
                t->opcode = MapOpcode(0x3e8);
            else
                t->opcode = MapOpcode(0x2b6);
            break;
        case 0x113:
            MakeThreeOperands(t);
            if (IsOneOf(t->type, g_103e8184, g_103e8188, g_103e818c))
                t->opcode = MapOpcode(0x3e9);
            else
                t->opcode = MapOpcode(0x2b7);
            break;
        case 0x114: {
            // An address: a shorter instruction when it does the same.
            if (t->src->kind != KIND_EA || t->src->indirectSym)
                break;
            if (LoFinalLEAtoMOV(t))
                continue;
            if (live)
                break;
            Tuple *src = t->src;
            if (Read_opcode(src) == 0x4fe && src->src->reg == t->dst->reg) {
                long offset = src->offset;
                Tuple::ReplaceSrc(t, src, t->dst);
                if (offset == 1) {
                    t->opcode = MapOpcode(0xf7);
                } else if (offset == -1) {
                    t->opcode = MapOpcode(0x75);
                } else {
                    t->opcode = MapOpcode(3);
                    Tuple::AppendSrc(t, Tuple::MakeIntConst(t->type, offset));
                }
                CCSetUse(t);
                break;
            }
            if (MayRewrite() && Read_opcode(src) == 0x4ff && Read_opcode(next) == 3) {
                Tuple *sum = next->src;
                if (IsReg(sum) && IsNextReg(sum) && RegOf(Read_next(sum)) == RegOf(t->dst) &&
                    RegOf(src->src) == RegOf(src->dst) && !src->scale && RegOf(t->dst) != RegOf(next->dst) &&
                    !IsUsed(Tuple::FindDstRegInterf(next, FlagsReg()))) {
                    Tuple *address = Tuple::MakeEa(0x4ff, t->src->type, 0, t->src->offset, sum, t->src->dst);
                    CopyVolatile(address, t->src);
                    address->scale = 1;
                    Tuple *made = Tuple::MakeUnary(0x114, next->type, next->dst, address, Tuple::InsertBefore, t);
                    Tuple::Remove(next, 0);
                    next = made;
                    break;
                }
                src = t->src;
            }
            if (Read_opcode(src) == 0x4ff && !src->offset && !src->scale) {
                tagSYM *other;
                if (RegOf(src->src) == RegOf(t->dst))
                    other = src->dst->reg;
                else if (RegOf(src->dst) == RegOf(t->dst))
                    other = src->src->reg;
                else {
                    if (next && Read_opcode(next) == 0x29e && IsNextReg(next->src) &&
                        Tuple::AreSameFinalLeaf(t->dst, next->dst) &&
                        !IsUsed(Tuple::FindDstRegInterf(next, FlagsReg()))) {
                        Tuple *left;
                        if (RegOf(t->src->src) == RegOf(Read_next(next->src)))
                            left = t->src->dst;
                        else if (RegOf(t->src->dst) == RegOf(Read_next(next->src)))
                            left = t->src->src;
                        else
                            break;
                        int number = left->reg->number;
                        t->opcode = MapOpcode(0x13b);
                        Tuple::ReplaceSrc(t, t->src, Tuple::MakePhysReg(number, g_103fa638));
                        SzoRetypeLeaf(t->src, t->type, 0);
                        Tuple::Remove(next, 0);
                        next = t;
                    }
                    break;
                }
                int number = other->number;
                Tuple::ReplaceSrc(t, src, t->dst);
                t->opcode = MapOpcode(3);
                Tuple::AppendSrc(t, Tuple::MakePhysReg(number, g_103fa638));
                SzoRetypeLeaf(t->src->next, t->type, 0);
                next = t;
                CCSetUse(t);
                break;
            }
            if (Read_opcode(src) == 0x501 && src->scale > 1 && !src->offset && !(MayRewrite() && tls_dd08)) {
                int scale = src->scale;
                __assume(src != 0);
                Tuple *to = t->dst;
                if (IndexOf(src)->reg != RegOf(to))
                    Tuple::MakeUnary(0x13b, t->type, t->dst, src->dst, Tuple::InsertBefore, t);
                Tuple::ReplaceSrc(t, t->src, t->dst);
                t->opcode = MapOpcode(0x288);
                Tuple::AppendSrc(t, Tuple::MakeIntConst(t->type, scale));
                CCSetUse(t);
            }
            break;
        }
        case 3:
        case 0x11f:
        case 0x29e: {
            if (live) {
                if (!IsNextConst(t->src) || !LoFinalAddSubToIncDecWithLiveCCIsOk(t, live))
                    break;
            } else {
                if (next && Read_opcode(next) == (opcode == 3 ? 0x29e : 3) && Tuple::AreSameFinalLeaf(t->dst, next->dst) &&
                    !IsVolatileLeaf(t->dst) && !IsVolatileLeaf(next->dst) &&
                    Tuple::AreSameFinalLeaf(t->src->next, next->src->next) &&
                    !IsVolatileNext(t->src) && !IsVolatileNext(next->src) &&
                    !IsUsed(Tuple::FindDstRegInterf(next, FlagsReg()))) {
                    Tuple *prev = t->prev;
                    Tuple::Remove(t, 0);
                    Tuple::Remove(next, 0);
                    next = prev->next;
                    continue;
                }
                if (!IsNextConst(t->src))
                    break;
            }
            __int64 value = Read_next(t->src)->value;
            if (value != 1 && value != -1)
                break;
            Tuple::RemoveSrc(t, t->src->next);
            if (Read_opcode(t) == 3) {
                if (value == 1)
                    t->opcode = MapOpcode(0xf7);
                else
                    t->opcode = MapOpcode(0x75);
            } else if (Read_opcode(t) == 0x11f) {
                if (value == 1)
                    t->opcode = MapOpcode(0x123);
                else
                    t->opcode = MapOpcode(0x124);
            } else {
                if (value == 1)
                    t->opcode = MapOpcode(0x75);
                else
                    t->opcode = MapOpcode(0xf7);
            }
            break;
        }
        case 0xa:
            if (MayRewrite() && IsReg(t->src) && IsNextConst(t->src)) {
                if (AndToMove(t))
                    break;
                if (t->type.Size() == 8 &&
                    Tuple::FixIval(t->src->next->value, g_103fa654) == Read_next(t->src)->value) {
                    // The upper half of the constant is only its sign: 32 bits do.
                    TupleType half((TyBaseType)t->type.BaseType(), 4, TY_ALIGN_DEFAULT);
                    SzoRetypeLeaf(t->dst, half, 0);
                    SzoRetypeLeaf(t->src, half, 0);
                    SzoRetypeLeaf(t->src->next, half, 0);
                    t->type = half;
                    break;
                }
            }
            // fall through
        case 0x16d:
            if (MayRewrite()) {
                if (Read_opcode(next) == t->opcode && IsNextConst(t->src) && IsNextConst(next->src) &&
                    Tuple::AreSameFinalLeaf(t->src, next->src)) {
                    __int64 value;
                    if (Read_opcode(t) == 0x16d)
                        value = Read_next(next->src)->value | Read_next(t->src)->value;
                    else
                        value = Read_next(next->src)->value & Read_next(t->src)->value;
                    value = Tuple::FixIval(value, next->type);
                    next->src->next->value = value;
                    Tuple::Remove(t, 0);
                    continue;
                }
                if (Read_opcode(t) == 0xa && LfTryAnd0ToXorPeep(t))
                    continue;
            }
            // fall through
        case 0x2a4:
            if (Read_opcode(t) == 0x2a4)
                TrySignBitTestPeep(t);
            break;
        case 0x18:
            break;
        case 0x159:
        {
            Tuple *dst = t->dst;
            if (IsReg(dst)) {
                Tuple *src = t->src;
                if (IsReg(src))
                    UseXmm(t, dst, src);
            }
        }
            // fall through
        case 0x13c: case 0x13d: case 0x142: case 0x154: case 0x326: case 0x327: case 0x32a:
            if (IsReg(t->dst) && IsReg(t->src) && MdmRegsEqual(t->dst->reg, t->src->reg))
                t = RemoveSelf(t);
            break;
        case 0x215:
        case 0x216:
            if (tls_850->cpu == 2 && Has364() && !live && IsReg(t->src) && t->src->type.Size() >= 2 &&
                IsNextConst(t->src)) {
                t->opcode = MapOpcode(opcode == 0x215 ? 0x289 : 0x28b);
                Tuple::InsertSrc1(t, Tuple::Copy(t->src, MEMPOOL_DEFAULT));
            }
            break;
        case 0x288:
            if (MayRewrite() && IsReg(t->src) && ConstMask(Read_next(t->src)) && Read_next(t->src)->value == 1) {
                Tuple *src = t->src;
                t->opcode = MapOpcode(3);
                Tuple::ReplaceSrc(t, src->next, src);
            }
            break;
        case 0x33e:
        case 0x342:
            if (IsReg(t->dst) && IsXmmNumber(t->dst) && IsReg(t->src) && IsXmmNumber(t->src) &&
                MdmRegsEqual(t->dst->reg, t->src->reg))
                t = RemoveSelf(t);
            break;
        case 0x33f:
        case 0x343: {
            Tuple *src = t->src;
            if (Read_next(src) && !(IsNextReg(src) && Read_next(src)->reg->number >= 0x90 && Read_next(src)->reg->number <= 0x15f))
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\finlower.c", 0x314);
            if (MdmRegsEqual(t->dst->reg, src->reg) && MdmRegsEqual(src->reg, Read_next(src)->reg))
                t = RemoveSelf(t);
            break;
        }
        case 0x54e:
            if (MayRewrite() || (func->flags_e4 & 0xa00000)) {
                if (!label)
                    label = Tuple::MakeLabel(newlabel());
                Tuple::ReplaceBranchTarget(t, label, 0);
            } else {
                Tuple::Remove(t, 0);
            }
            continue;
        case 0x577:
            continue;
        }
        LoFinalNoopInst(t, &live);
    }
    if (label)
        Tuple::InsertBefore(Tuple::FindPrev(func->body->last->end, KIND_BLOCK_END), label);
    if (tls_ec38)
        MscVolatileCleanup(func);
}
