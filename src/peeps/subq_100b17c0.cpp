// build: ltcg
// Extra compare peephole: folds a compare of a register against a constant into
// the condition code of the instruction that set the flags, then rewrites the
// branch (or other flag user) that consumed them.
#include <stddef.h>
#include <intrin.h>

struct tagSYM;
struct tagBLOCK;
struct tagREGION;
struct tagFUNC;

class Tuple;

enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };

// The SSA use record of one definition, at tls_114cc: 12 bytes per definition.
struct SsaDefUses {
    unsigned count;                 // 0x00
    void *list;                     // 0x04
    unsigned field_8;               // 0x08
};

struct tagSYM {
    int field_0;                    // 0x00
    int field_4;                    // 0x04
    union {
        int field_8;
        struct {
            unsigned char opcode;   // 0x08
            unsigned char field_9;
            unsigned char field_a;
            unsigned char field_b;
        };
    };
    union {
        tagSYM *field_c;            // 0x0c
        unsigned char byte_c;
    };
    int field_10;                   // 0x10
    int field_14;                   // 0x14
    Tuple *def;                     // 0x18 the instruction that defines this symbol
    int field_1c;                   // 0x1c
    int number;                     // 0x20 register number
    int field_24;                   // 0x24
    int field_28;                   // 0x28
    int field_2c;                   // 0x2c
    int field_30;                   // 0x30
    int field_34;                   // 0x34
    int field_38;                   // 0x38
    int field_3c;                   // 0x3c
    int field_40;                   // 0x40
    int field_44;                   // 0x44
};

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    TupleType type;                 // 0x10
    int field_14;                   // 0x14 SSA definition number, low bits are flags
    union {
        Tuple *prev;                // 0x18
        Tuple *ud_link;
    };
    union {
        tagBLOCK *block;            // 0x1c
        unsigned operandFlags;
        tagREGION *region;
    };
    unsigned short line;            // 0x20
    union {
        unsigned short field_22;
        unsigned short symbolTag;
    };
    union {
        int field_24;
        tagSYM *sym;                // 0x24
        unsigned short rangeNumber;
    };
    union {
        int field_28;
        tagSYM *reg;                // 0x28
    };
    union {
        int field_2c;
        tagSYM *indirectSym;        // 0x2c
        Tuple *parameters;
    };
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    int field_38;                   // 0x38
    int field_3c;                   // 0x3c
    int field_40;                   // 0x40
    int field_44;                   // 0x44

    static void __fastcall Free(Tuple *t);
    static void __fastcall Remove(Tuple *t, int how);
    static void __fastcall RemoveDst(Tuple *t, Tuple *dst);
    static Tuple *__fastcall Copy(Tuple *t, tagMEMPOOL pool);
    void set_ssa_DefNo(unsigned value);
    static Tuple *__fastcall AppendSrc(Tuple *t, Tuple *a);
    static void __fastcall InsertAfter(Tuple *where, Tuple *t);
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
    static Tuple *__fastcall MakeBranch(unsigned long opcode, unsigned char cond, Tuple *a,
                                        Tuple *b, Tuple *c, void (__fastcall *fn)(Tuple *, Tuple *),
                                        Tuple *extra);
    static Tuple *__fastcall MakeExcept(unsigned long code, TupleType type);
    static Tuple *__fastcall FindDef(Tuple *t, Tuple *leaf, Tuple **out);
    static Tuple *__fastcall FindDefSym(Tuple *t, tagSYM *sym, Tuple **out);
    static Tuple *__fastcall FindSrcSym(Tuple *t, tagSYM *sym);
    static Tuple *__fastcall FindDstSym(Tuple *t, tagSYM *sym);
    static Tuple *__fastcall FindSrcRegInterf(Tuple *t, tagSYM *sym);
    static Tuple *__fastcall FindDstRegInterf(Tuple *t, tagSYM *sym);
    static int __fastcall CmpLeafs(Tuple *a, Tuple *b);
    static int __fastcall HasBranchLabel(Tuple *t);
    static void __fastcall InvertCBranchCondCode(Tuple *t);
};

int __fastcall LoTupMayTrashCC(Tuple *t);
int __fastcall ItfPartialInterf(Tuple *a, Tuple *b);
unsigned long __fastcall MapOpcode(unsigned long op);
unsigned char __fastcall CCPTupCondcode(Tuple *t);
void __fastcall CCPChangeCC(Tuple *t, unsigned char cc);
int __fastcall PpIsTwoDTwoU(Tuple *t);
Tuple *__fastcall PpTestFold(Tuple *t, Tuple *next);
void __fastcall PogoTupCondToUncondBranch(Tuple *t, int flag);
void __fastcall FgRemoveBranch(Tuple *t);
void __fastcall PogoFixCBranch(Tuple *t, unsigned char cc);
void __fastcall PpSsaTupRemove(Tuple *t);
void __fastcall PpSsaTupReplaceSrc(Tuple *t, Tuple *oldSrc, Tuple *newSrc);

extern int tls_index;
class ValidateNoWorkerWrite;
template <class T, class Validate> class AccessControlled {
    T value;
public:
    __forceinline operator T() const { return value; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern const unsigned long RegAttrib[];
extern const unsigned char TupCCInverse[];
// The standalone LTCG link places this part of the thread block at +0x200.
struct ThreadState {
    char field_200[0x850 - 0x200];
    char *field_850;
    char pad_854[0xdcf4 - 0x854];
    int field_dcf4;
    char pad_dcf8[0xdd28 - 0xdcf8];
    int field_dd28;
    char pad_dd2c[0x1073c - 0xdd2c];
    int field_1073c;
    char pad_10740[0x113f4 - 0x10740];
    unsigned char *field_113f4;
    char pad_113f8[0x114cc - 0x113f8];
    char *field_114cc;
};
extern __declspec(thread) ThreadState tls_200;

// The flags register symbol, and the register-symbol set it belongs to.
static __forceinline tagSYM *FlagsSym()
{
    return (tagSYM *)(tls_200.field_113f4 + 0x89e4);
}

static __forceinline unsigned char KindOf(Tuple *leaf)
{
    unsigned char kind = leaf->kind;
    __assume(leaf != 0);
    return kind;
}

static __forceinline unsigned char KindRead(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

static __forceinline unsigned short ShiftModel()
{
    unsigned short model = *(unsigned short *)(tls_200.field_850 + 0x35c);
    __assume(tls_200.field_850 != 0);
    return model;
}

// A leaf that names a physical register.
static __forceinline int IsPhysReg(Tuple *leaf)
{
    return KindOf(leaf) == 1 && leaf->reg != 0 && leaf->reg->opcode == 1
        && (RegAttrib[leaf->reg->number] & 4) != 0;
}

// Read from memory at every use, as the original does.
static __forceinline Tuple *Get_next(Tuple *t) { _ReadWriteBarrier(); return t->next; }
static __forceinline Tuple *Get_prev(Tuple *t) { _ReadWriteBarrier(); return t->prev; }
static __forceinline tagSYM *Get_reg(Tuple *t) { _ReadWriteBarrier(); return t->reg; }
static __forceinline int Get_field_28(Tuple *t) { _ReadWriteBarrier(); return t->field_28; }
static __forceinline int Get_field_28(tagSYM *s) { _ReadWriteBarrier(); return s->field_28; }

static __forceinline unsigned IsSymLeaf(Tuple *leaf)
{
    unsigned char kind = leaf->kind;
    __assume(leaf != 0);
    unsigned bit = (1 << kind) & 6;
    __assume(leaf != 0);
    return bit;
}

static __forceinline unsigned IsMemLeaf(Tuple *leaf)
{
    unsigned char kind = leaf->kind;
    __assume(leaf != 0);
    unsigned bit = (1 << kind) & 0x60;
    __assume(leaf != 0);
    return bit;
}

// A register or memory operand.
static __forceinline int IsRegOrMemLeaf(Tuple *leaf)
{
    return IsSymLeaf(leaf) || IsMemLeaf(leaf);
}

// The body of Tuple::set_ssa_DefNo (tupleGetSet/operands.cpp): it leaves ecx alone, and the caller uses that.
__declspec(noinline) void Tuple::set_ssa_DefNo(unsigned value)
{
    field_14 = (value << 2) | (field_14 & 3);
}

// Not in the original: a stand-in for the other callers of set_ssa_DefNo. The link drops the argument when every caller
// passes the same constant, and the original pushes it.
void SsaSetDefNo(Tuple *t, unsigned value)
{
    t->set_ssa_DefNo(value);
}

// The body of Tuple::Remove (cgintrin/memory_sources.cpp): it does not read its second argument, and the link drops it.
__declspec(noinline) void __fastcall Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

// How many uses the definition with this number has.
static __forceinline unsigned SsaUseCount(Tuple *t)
{
    return ((SsaDefUses *)tls_200.field_114cc)[(unsigned)t->field_14 >> 2].count;
}

// A register or memory operand, not a physical register, with a link to its definition.
static __forceinline int IsLinkedLeaf(Tuple *leaf)
{
    return IsRegOrMemLeaf(leaf) && !IsPhysReg(leaf) && Get_prev(leaf) != 0;
}

// The same, and nothing but the link uses it.
static __forceinline int UsableLeaf(Tuple *leaf)
{
    return IsLinkedLeaf(leaf) && SsaUseCount(leaf) <= 1;
}

// The barrier makes the caller read the operand after this one again, as the original does.
static __forceinline int IsIntConst(Tuple *leaf)
{
    unsigned char kind = leaf->kind;
    _ReadWriteBarrier();
    return kind == 7;
}

static __forceinline __int64 IntValue(Tuple *leaf)
{
    _ReadWriteBarrier();
    return *(__int64 *)&leaf->field_28;
}

// Whether the instruction writes the operand, or a register its address is made of.
static __forceinline int MayWriteLeaf(Tuple *def, Tuple *operand, Tuple *saved, int safe)
{
    if (tls_200.field_dcf4 == 0 || safe != 0)
        return 1;
    Tuple *base = 0;
    Tuple *index = 0;
    Tuple *leaf = saved != 0 ? saved : operand;
    if (leaf->kind == 6) {
        base = leaf->src;
        index = leaf->dst;
    }
    for (Tuple *dst = def->dst; dst != 0; dst = dst->next) {
        if (ItfPartialInterf(dst, leaf))
            return 1;
        if (base != 0 && ItfPartialInterf(dst, base))
            return 1;
        if (index != 0 && ItfPartialInterf(dst, index))
            return 1;
    }
    return 0;
}

static __forceinline unsigned char *ThreadRegs()
{
    _ReadWriteBarrier();
    return tls_200.field_113f4;
}

// The register the original compares the flags with, read again at every use.
static __forceinline tagSYM *WholeFlagsSym()
{
    return (tagSYM *)(ThreadRegs() + 0x8d68);
}

// field_28 is a register's first bit and field_24 its width.
static __forceinline int RegEnd(tagSYM *reg)
{
    return reg->field_24 + reg->field_28;
}

// The barrier stands behind the read: the next register is read again, and its load may still move up.
static __forceinline int WholeFlagsEnd()
{
    int end = WholeFlagsSym()->field_24 + ((tagSYM *)(tls_200.field_113f4 + 0x8d68))->field_28;
    _ReadWriteBarrier();
    return end;
}

// Takes the other end by value: the original computes it before it reads this register.
static __forceinline int FlagsStartBefore(int end)
{
    return ((tagSYM *)(tls_200.field_113f4 + 0x8d68))->field_28 < end;
}

static __forceinline int RegEndNow(tagSYM *reg)
{
    _ReadWriteBarrier();
    return reg->field_24 + reg->field_28;
}

// Whether the count, the operand after this one, is a constant the shift sets the flags for.
static __forceinline int CountKeepsFlags(Tuple *shifted)
{
    if (!IsIntConst(Get_next(shifted)))
        return 0;
    Tuple *count = Get_next(shifted);
    if (Get_field_28(count) <= 0 || Get_field_28(count) >= 0x20)
        return 0;
    return Get_field_28(count) == 1 || ShiftModel() == 1;
}

// The end of a list of tuples. Two returns: c2 leaves a loop on this as it is, as in the original.
static __forceinline bool IsEndTuple(Tuple *t)
{
    unsigned char kind = t->kind;
    if (kind == 0x1a)
        return true;
    return false;
}

enum FlagKind { FLAG_NONE, FLAG_CARRY, FLAG_OTHER };

// Which of the flag registers this is. With the numbers in a switch of the function itself, c2 sends `cc = 2` through
// the test `cc == 0`; the original jumps past it.
static __forceinline FlagKind KindOfFlag(tagSYM *flag)
{
    switch ((unsigned)flag->number) {
    case 0x162:
    case 0x163:
        return FLAG_NONE;
    case 0x164:
        return FLAG_CARRY;
    }
    return FLAG_OTHER;
}

// @ 0x100b17c0 forced 0,3,4,5,6,14,15,16,17,18,27,8,21,9,10,22,23,24,33,34,36,37,38,39,46,43,44,45,50,60,52,53,54,55,56,35,69,70,11,12,13,28,29,30,40,41,42,215,216,217,218,160,161,162,167,168,1,2,57,58,59,68,65,66,19,20~,47,48,49,64,62,7,51,32~,169,170,180,181,182,183,192,185,186,187,188,189,194,195,207,208,209,196,197,198,200,201,210,211,212,202,203,25,26,31,61,163,164,73,74,227,228,229,230,231,233,75,76,77,78,84,85,80,81,82,83,86,90,91,92,93,234,235,106,107,108,109,110,113,114,115,116,117,118,131,132,133,142,143,144,150,151,152,158,159,121,122,123,124,134,135,136,137,149,173,174,176,177,165,166,67~,221,222,223,224,226,171,172,178,179,242,308,309,310,311,312,313,148,315,316,317,318,320,321,322,323,324,325,139,236,237,238,239,240,241,147~,326,327,335,153,154,155,63~,156,157,243,244,245,246,302,303,304,305,306,307,314,247,248,251,252,253,263,265,266,267,268,269,270,271,273,274,275,276,277,278,279,94,95,96,105,145,146,319,328,334,280,281,282,283,284,285,286,287,288,289,291,292,293,297,298,299,300,301,249,71,72,225,97,98,99,100,125,126,127,128,138~,79,290~,254,184,190,191~,294,295,296,129,130,232/213,214,193,199,204,205,206,175,219,220,87,88,101,102,103,104,119,120,89,250,255,256,257,258,259,260,261,262,264,272,329,330,331,332,333,336,337,338,339,340,341,342,111,112,140,141,343; counts entry=2000000000 L368#1=3/1 L380#1=3/1 L391#2=1/0 L43#5=1/0 L50#1=3/1 L55#2=1/3 L97#1=0/1 v@5=32:900,36:500,34:10 fill; speed off; prio _safe$1 first; cse L111#5 off; cse L118#5 off; cse L252#6 off; cse L254#6 off; cse L257#5 off; cse L320#13 off; prio _constant$1 first; reg _other$1#2 ecx; cjoin _flagSrc$1 _dst$1; corder _dst$1 < _resultDst$8725 < _t$1 < _saved$1 < _tsrc$1 < _flagDst$1; reg _setter$2#2 ecx; reg t2487 edx; reg t2489 eax; reg s3145 edx; reg _storedCC$1#1 al; reg _storedCC$1#2 al; reg k1#35 edx; order 0 4 < 5 < 10; swap 552
Tuple *__fastcall PpExtraCompare(Tuple *t, tagSYM **pend, int a, int b, int *out)
{
    Tuple *flagDst = 0;
    *out = 0;
    Tuple *next = t->next;
    Tuple *saved = 0;
    char haveSaved = 0;
    char isPow2 = 0;
    int isZero = 0;
    Tuple *setter = 0;
    Tuple *resultDst, *found; // found: the call's own result; the original compares it from its register

    if (tls_200.field_dcf4 == 0)
        return next;
    int safe = FWvmSafe;
    if (safe != 0)
        return next;
    Tuple *tsrc = t->src;
    if (!IsSymLeaf(tsrc))
        return next;
    if (LoTupMayTrashCC(t))
        return next;

    // The compare is with zero, or tests one bit.
    char isConst;
    if (IsIntConst(Get_next(tsrc))) {
        isConst = 1;
        Tuple *constant = tsrc->next;
        if (IntValue(constant) > 0 && ((IntValue(constant) - 1) & IntValue(constant)) == 0)
            isPow2 = 1;
        if (IntValue(Get_next(tsrc)) == 0)
            isZero = 1;
    } else {
        isConst = 0;
    }
    if (b != 0 && (!isConst || isPow2))
        return next;

    // Walk back to the instruction that set the flags, or made the operand.
    Tuple *def;
    for (def = t->prev;; def = def->prev) {
        unsigned char kind = def->kind;
        if (IsEndTuple(def) || kind == 0x19 || (kind == 0x14 && def->opcode == 0x58f)
            || (kind == 0x15 && def->opcode == 0x555))
            break;
        if ((def->flags & 1) == 0)
            continue;
        if (LoTupMayTrashCC(def))
            return next;
        flagDst = Tuple::FindDstRegInterf(def, FlagsSym());
        if (flagDst != 0)
            break;
        if (!haveSaved && (resultDst = found = Tuple::FindDstSym(def, tsrc->sym)) != 0) {
            if (def->opcode != 0x13b)
                break;
            if (Tuple::CmpLeafs(found, tsrc) != 0 && Tuple::CmpLeafs(def->src, tsrc) != 0)
                break;
            // Read again: the original loads it here a second time, and tests the register in the walk.
            safe = FWvmSafe;
            haveSaved = 1;
            saved = def->src;
        } else if (MayWriteLeaf(def, tsrc, saved, safe)) {
            break;
        }
        if (Tuple::FindSrcRegInterf(def, FlagsSym()) != 0)
            break;
    }

    unsigned op = def->opcode;
    switch (op) {
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x126:
    case 0x4eb:
    case 0x4ee:
    case 0x51b:
        return next;
    }
    switch (op) {
    case 0x121:
    case 0x4ea:
    case 0x4ed:
        if (b != 0)
            return next;
        isPow2 = 0;
        break;
    default:
        if (!isConst)
            return next;
        Tuple *operand = t->src;
        if (IntValue(operand->next) != 0 && !isPow2)
            return next;
        if (flagDst != 0) {
            if (isPow2) {
                if (op != 0xa)
                    return next;
                if (Tuple::CmpLeafs(Get_next(operand), def->src->next) != 0)
                    return next;
                if (b != 0)
                    return 0;
            }
        } else {
            if (op > 0x285 || op < 0x276) {
                if (b == 0)
                    return next;
                if (op != 0x160)
                    return next;
                if (!isZero)
                    return next;
                saved = def->src;
                if (!IsLinkedLeaf(saved))
                    return next;
                Tuple *link = Get_prev(saved);
                if (link == 0 || (link->field_14 & 3) != 2)
                    return next;
                haveSaved = 1;
                setter = link->prev;
                if (!UsableLeaf(setter->dst))
                    return next;
                if (!UsableLeaf(def->dst))
                    return next;
                if ((unsigned)setter->opcode < 0x276 || (unsigned)setter->opcode > 0x285)
                    return next;
                def = setter;
            }
            if (isPow2)
                return next;
        }
        break;
    }

    // The instruction has to make what the compare reads.
    if (haveSaved) {
        Tuple *made;
        switch (def->opcode) {
        case 0x121:
        case 0x4ea:
        case 0x4ed:
            made = def->dst->next;
            break;
        default:
            made = def->dst;
            break;
        }
        if (Tuple::CmpLeafs(saved, made) != 0)
            return next;
    } else {
        switch (def->opcode) {
        case 0x126:
        case 0x2b2:
        case 0x4eb:
        case 0x4ee:
            resultDst = def->dst;
            break;
        default:
            resultDst = Tuple::FindDstSym(def, tsrc->sym);
            break;
        }
        if (Tuple::CmpLeafs(resultDst, tsrc) != 0)
            return next;
    }

    // The instruction that reads the compare's flags.
    Tuple *user;
    for (user = t->next; !IsEndTuple(user); user = user->next) {
        if ((user->flags & 1) != 0 && Tuple::FindSrcSym(user, t->dst->sym) != 0)
            break;
    }
    if (KindRead(user) == 0x1a)
        return next;
    if (user->opcode == 0x10a || user->opcode == 0x10b)
        return next;
    if (isPow2) {
        if (user->opcode != 0xff)
            return next;
        unsigned char userCC = user->condition & 0x1f;
        if (userCC != 1 && userCC != 2)
            return next;
        if (b != 0)
            return next;
        *out = 1;
        Tuple::InvertCBranchCondCode(user);
        if (tls_200.field_1073c != 0)
            PogoFixCBranch(user, TupCCInverse[user->condition & 0x1f]);
    }
    Tuple *flagSrc = Tuple::FindSrcRegInterf(user, FlagsSym());
    unsigned char cc = CCPTupCondcode(user);

    switch ((unsigned)def->opcode) {
    case 0xf:
    case 0x10:
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x18:
    case 0x76:
    case 0xf3:
    case 0xf4:
    case 0xf5:
    case 0xf6:
    case 0x10a:
    case 0x10b:
    case 0x163:
    case 0x200:
    case 0x203:
    case 0x215:
    case 0x216:
    case 0x289:
    case 0x28b:
        return next;

    case 0xa:
    case 0x16d:
    case 0x2a4:
    case 0x2b5:
        break;

    case 0x121:
    case 0x4ea:
    case 0x4ed: {
        // A compare of the high half: the low half has to be compared as well.
        if (cc != 1 && cc != 2)
            return next;
        if (a == 0 || b != 0)
            return next;
        setter = flagSrc->sym->def;
        Tuple *copy = Tuple::FindDef(def, def->src->next->next, 0);
        if (copy->opcode != 0x13b)
            return next;
        Tuple *other = setter->src->next;
        if (Tuple::CmpLeafs(copy->src, other) != 0)
            return next;
        Tuple *low = setter->src;
        if (other->kind == 2 && (other->sym->field_9 & 2) != 0)
            return next;
        Tuple *first = Tuple::FindDefSym(setter, low->sym, 0);
        if (Tuple::CmpLeafs(def->dst->next, first->src) != 0)
            return next;
        break;
    }

    case 0x276: case 0x277: case 0x278: case 0x279:
    case 0x27a: case 0x27b: case 0x27c: case 0x27d:
    case 0x27e: case 0x27f: case 0x280: case 0x281:
    case 0x282: case 0x283: case 0x284: case 0x285: {
        // A flag stored in a register: use the flags it was made from.
        if (a == 0)
            return next;
        Tuple *flagLeaf;
        if (b != 0) {
            if (haveSaved && (setter == 0 || !UsableLeaf(setter->dst)))
                return next;
            if (!UsableLeaf(def->dst))
                return next;
            flagLeaf = def->src;
            if (!IsLinkedLeaf(flagLeaf) || SsaUseCount(Get_prev(flagLeaf)) != 1)
                return next;
        } else {
            flagLeaf = def->src;
            if (!IsSymLeaf(flagLeaf))
                return next;
            tagSYM *flagSym = flagLeaf->sym;
            if (haveSaved || flagSym->def == 0)
                return next;
        }
        if (!IsSymLeaf(def->dst))
            return next;
        tagSYM *stored = def->dst->sym;
        if (stored->opcode != 3 || stored->def != 0)
            return next;
        if (b == 0 && (stored->field_c->field_40 != 1 || stored->field_c->field_44 != 1))
            return next;
        if (cc != 1 && cc != 2)
            return next;
        unsigned char storedCC = CCPTupCondcode(def);
        if (cc == 1)
            storedCC = TupCCInverse[storedCC];
        Tuple *store = def;
        if (b != 0) {
            Tuple *link = def->src->prev;
            if (link == 0 || (link->field_14 & 3) != 2)
                return next;
            def = link->prev;
        } else {
            def = flagLeaf->sym->def;
        }
        if (store->src->next != 0)
            return next;
        *out = 1;
        if (b == 0)
            Tuple::Remove(store, 0);
        flagDst = Tuple::FindDstRegInterf(def, FlagsSym());
        resultDst = 0;
        cc = storedCC;
        break;
    }

    case 0x21a:
    case 0x288:
    case 0x28a:
        // A shift leaves the flags alone when its count is zero.
        if (!CountKeepsFlags(def->src))
            return next;
        // fall through
    default: {
        if (b != 0)
            return next;
        tagSYM *flag = flagSrc->reg;
        FlagKind flagKind = KindOfFlag(flag);
        if (flagKind == FLAG_NONE)
            return next;
        if (flagKind == FLAG_CARRY) {
            if (cc == 3)
                cc = 0xb;
            else
                cc = 0xc;
        } else {
            if (flag != WholeFlagsSym()
                && !(flag->field_28 < WholeFlagsEnd() && FlagsStartBefore(RegEnd(flag)))) {
                if (Get_field_28(Get_reg(flagDst)) > flag->field_28)
                    return next;
                int flagEnd = RegEndNow(flag);
                if (RegEnd(flagDst->reg) < flagEnd)
                    return next;
                break;
            }
            // The overflow flag is clear after a compare with zero.
            switch (cc) {
            case 7:
                if (user->kind != 0x11 || !Tuple::HasBranchLabel(user))
                    return next;
                if (user == next)
                    next = user->next;
                if (tls_200.field_1073c != 0)
                    PogoTupCondToUncondBranch(user, 0);
                *pend = 0;
                FgRemoveBranch(user);
                return next;
            case 8:
                cc = 2;
                break;
            case 9:
                cc = 1;
                break;
            default: {
                if (user->kind != 0x11 || !Tuple::HasBranchLabel(user))
                    return next;
                Tuple *target = *(Tuple **)((char *)user->src->sym + 0x37);
                next = user->next;
                if (tls_200.field_1073c != 0)
                    PogoTupCondToUncondBranch(user, 1);
                FgRemoveBranch(user);
                Tuple::MakeBranch(0x103, 0, target, 0, 0, Tuple::InsertBefore, next);
                *pend = 0;
                return next;
            }
            }
        }
        break;
    }
    }

    if (cc == 0)
        return next;
    *out = 1;
    CCPChangeCC(user, cc);
    if (b != 0) {
        Tuple *copy = Tuple::Copy(flagDst, MEMPOOL_DEFAULT);
        copy->field_14 &= ~3;
        copy->set_ssa_DefNo(0);
        copy->prev = flagDst;
        PpSsaTupReplaceSrc(user, flagSrc, copy);
    } else {
        flagDst->sym = flagSrc->sym;
        *pend = flagSrc->sym;
    }
    if (tls_200.field_dd28 != 0)
        flagDst->sym->def = def;
    if (b != 0)
        PpSsaTupRemove(t);
    else
        Tuple::Remove(t, 0);

    // Nobody else reads the result: drop it.
    if (!haveSaved && a != 0 && b == 0 && resultDst != 0 && PpIsTwoDTwoU(resultDst)) {
        if (resultDst->kind == 1 && resultDst->reg != 0 && resultDst->reg->opcode == 1) {
            resultDst->sym = resultDst->reg;
        } else if (def->opcode == 0xa && resultDst->next == flagDst && flagDst->next == 0) {
            Tuple::RemoveDst(def, resultDst);
        } else if (IsSymLeaf(resultDst) && resultDst->sym->def != 0) {
            Tuple *except = Tuple::MakeExcept(0x577, resultDst->type);
            Tuple::AppendSrc(except, resultDst);
            Tuple::InsertAfter(def, except);
            except->flags |= 0x10;
        }
    }

    // A subtraction with only the flags left is a compare.
    if (def->opcode == 0xa && def->dst == flagDst && flagDst->next == 0 && b == 0) {
        def->opcode = MapOpcode(0x2a4);
        if (tls_200.field_1073c != 1)
            next = PpTestFold(def, next);
    }
    return next;
}
