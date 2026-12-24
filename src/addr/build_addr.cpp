// build: ltcg /O2
// BuildAddr: folds the chain of additions, subtractions, multiplications and copies that computes an address into
// one x86 addressing expression, base + index * scale + offset. The result either replaces the operand `ref` of the
// instruction `t`, or turns `t` itself into the cheapest instruction that computes it.

#include "accessors.h"
struct tagSYM;
struct SymInfo {
    char field_0[0x10];
    int field_10;
};

class Tuple;

struct tagSYM {
    char field_0[0xa];
    unsigned char flags_a;
    char field_b;
    union {
        SymInfo *info;          // 0x0c
        tagSYM *root;           // the symbol of which this one is a part
    };
    char field_10[8];
    Tuple *def;                 // 0x18
    char field_1c[0x8];
    long size;                  // 0x24
    long offset;                // 0x28: inside the root
    char field_2c[0x18];
    int field_44;
};

struct RegInfo {
    char field_0[8];
    unsigned char field_8;
};

class TupleType {
public:
    union {
        unsigned bits;
        unsigned short size;                    // bits 0..11: the size in bytes
    };
    __forceinline TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned short Size() const { return size & 0xfff; }
};

// The bits of an operand's flags word (0x1c) that this function touches.
struct OperandBits {
    unsigned scale : 4;         // log2 of the index's scale
    unsigned field_4 : 2;
    unsigned field_6 : 1;
    unsigned field_7 : 1;
    unsigned field_8 : 1;
    unsigned field_9 : 1;
    unsigned segment : 3;
    unsigned field_13 : 1;
};

// Operand kinds.
enum {
    KIND_REG = 1,
    KIND_SYM = 3,
    KIND_MEM = 6,
    KIND_CONST = 7,
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned short field_e;
    TupleType type;
    int field_14;
    Tuple *prev;
    OperandBits bits;           // 0x1c
    int field_20;
    tagSYM *sym;                // 0x24
    union {
        __int64 value;          // 0x28: an integer constant
        struct {
            RegInfo *reg;       // 0x28
            int field_2c;
        };
    };
    Tuple *src;                 // 0x30
    Tuple *dst;                 // 0x34
    int offset;                 // 0x38
    unsigned char field_3c;

    static int HasVolatile(Tuple *t);
    static void Free(Tuple *t);
    static void Remove(Tuple *t, int how);
    static Tuple *AppendSrc(Tuple *t, Tuple *src);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *nw);
    static void RemoveSrc(Tuple *t, Tuple *src);
    static void SwapSrcs(Tuple *t);
    static Tuple *FindUse(Tuple *t, Tuple **out);
    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeIndir(unsigned long op, TupleType type, tagSYM *sym, long off, Tuple *base, Tuple *index,
                            unsigned int n, unsigned char info);
    static Tuple *MakeEa(unsigned long op, TupleType type, tagSYM *sym, long off, Tuple *base, Tuple *index);
    static Tuple *MakeSym(unsigned long op, TupleType type, tagSYM *sym);
    static Tuple *MakeDataAddr(unsigned long op, tagSYM *sym);
    static Tuple *ChangeLeafType(Tuple *t, TupleType type);
    static Tuple *MakeUnary(unsigned long op, TupleType type, Tuple *dst, Tuple *src,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeBinary(unsigned long op, TupleType type, Tuple *dst, Tuple *a, Tuple *b,
                             void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeTmpUnary(unsigned long op, TupleType type, Tuple *src,
                               void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeTmpBinary(unsigned long op, TupleType type, Tuple *a, Tuple *b,
                                void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
};

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

// The part of the thread's data that is reached here.
struct ThreadState {
    char field_8[0xdcf4 - 0x8];
    int field_dcf4;
    char field_dcf8[0x115b0 - 0xdcf8];
    int field_115b0;
    char field_115b4[0x123f4 - 0x115b4];
    int field_123f4;
};
struct ThreadBlock {
    int field_0[2];
    ThreadState state;
};
__declspec(thread) ThreadBlock tls_0;

static __forceinline ThreadState *State() { ThreadState *state = &tls_0.state; __assume(state != 0); return state; }

extern TupleType g_103fa5ac;
extern TupleType g_103fa5b0;

void LoadIndirs(Tuple *t);
int ItfPartialInterf(Tuple *, Tuple *);
int AdrUsedInAdr(Tuple *t);
int DefBetween(Tuple *def, Tuple *start, Tuple *end);
void AddrFixOffset(__int64 offset, Tuple *operand, Tuple *t);
unsigned long MapOpcode(unsigned long op);
// The body of the callee (src/sym/checkequiv.cpp): it leaves edx alone, and the original's caller relies on that.
__declspec(noinline) unsigned char SymCheckEquiv(tagSYM *sym, long off)
{
    if (sym->flags_a & 0x40)
        return 0;
    return sym->offset + off >= sym->root->offset;
}
tagSYM *SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long off);
void SymSetSyDef(tagSYM *sym, Tuple *def);

CHECKED_READ(kind)
CHECKED_READ(sym)
CHECKED_READ(def)
CHECKED_READ(next)
CHECKED_READ(value)
CHECKED_READ(reg)
CHECKED_READ(field_115b0)

// Every kind is a bit number of the masks below.
static __forceinline unsigned char Kind(const Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(kind <= 0x1f);
    return kind;
}
static __forceinline unsigned Segment(const Tuple *t)
{
    unsigned value = t->bits.segment;
    __assume(value < 8);
    return value;
}
static __forceinline unsigned Field8(const Tuple *t)
{
    unsigned value = t->bits.field_8;
    __assume(value < 2);
    return value;
}
static __forceinline unsigned Field13(const Tuple *t)
{
    unsigned value = t->bits.field_13;
    __assume(value < 2);
    return value;
}
static __forceinline int IsReg(const Tuple *t)
{
    int mask = (1 << Kind(t)) & 6;
    __assume((unsigned)mask <= 6);
    return mask;
}
static __forceinline int IsSymKind(const Tuple *t)
{
    int mask = (1 << Read_kind(t)) & 0x18;
    __assume((unsigned)mask <= 0x18);
    return mask;
}
static __forceinline int IsConstKind(const Tuple *t)
{
    int mask = (1 << Read_kind(t)) & 0x180;
    __assume((unsigned)mask <= 0x180);
    return mask;
}

// Is the operand a register with a single definition?
#define HAS_DEF(t) (IsReg(t) && Read_sym(t)->def)
#define FITS_INT32(v) ((v) >= -2147483647 - 1 && (v) <= 2147483647)
static __forceinline int FitsInt32(__int64 value)
{
    if (value < -2147483647 - 1)
        return 0;
    return value <= 2147483647;
}
#define SCALE_LOG(scale) ((unsigned char)((scale) < 8 ? (scale) >> 1 : 3))

#define SET_OFFSET(operand, value, t)                  \
    if (FITS_INT32(value))                             \
        (operand)->offset = (int)(value);              \
    else                                               \
        AddrFixOffset(value, operand, t)

static __forceinline int AnyVolatile(Tuple *list)
{
    for (; list; list = list->next)
        if (Tuple::HasVolatile(list))
            return 1;
    return 0;
}

// The source of `a` becomes part of the address; `a` itself goes, unless it is the instruction being rewritten.
#define DETACH_SOURCES(a, t)                           \
    (a)->src = 0;                                      \
    if ((a) != (t))                                    \
        Tuple::Remove(a, 0)

// a = x * factor: x becomes the index.
#define FOLD_SCALED(factor)                            \
    if (fromBase) {                                    \
        if (scale != 1 && index)                       \
            break;                                     \
        LoadIndirs(a);                                 \
        scale = (factor);                              \
        if (base)                                      \
            Tuple::Free(base);                         \
        base = index;                                  \
        index = a->src;                                \
        Tuple::Free(index->next);                      \
        index->next = 0;                               \
        DETACH_SOURCES(a, t);                          \
        changed = 1;                                   \
        if (index->sym->def)                           \
            fromBase = 0;                              \
    } else {                                           \
        if (scale != 1)                                \
            break;                                     \
        LoadIndirs(a);                                 \
        scale = (factor);                              \
        Tuple::Free(index);                            \
        index = a->src;                                \
        Tuple::Free(index->next);                      \
        index->next = 0;                               \
        a->src = 0;                                    \
        Tuple::Remove(a, 0);                           \
        changed = 1;                                   \
        if (!index->sym->def)                          \
            fromBase = 1;                              \
    }                                                  \
    folded = 1

// The bodies of two more callees: the compiler then leaves out the arguments that they do not read.
__declspec(noinline) int AdrKilledBetween(Tuple *address, Tuple *start, Tuple *end, tagSYM *)
{
    for (Tuple *t = start->next; t != end; t = t->next) {
        if (t->flags & 1) {
            Tuple *dst = t->dst;
            if (!dst)
                continue;
            int enabled = tls_0.state.field_dcf4;
            do {
                if (!enabled || FWvmSafe.value || ItfPartialInterf(dst, address))
                    return 1;
                dst = dst->next;
            } while (dst);
        }
    }
    return 0;
}

// Do two symbols name the same storage, in whole or in part?
static __forceinline bool Overlaps(const tagSYM *a, const tagSYM *b)
{
    return a == b || (a->root == b->root && a->offset < b->offset + b->size && b->offset < a->offset + a->size);
}

// The next instruction that uses what `t` defines; `*out` is the operand that names it. The compiler has to see that
// `out` is not kept anywhere.
__declspec(noinline) Tuple *__fastcall Tuple::FindUse(Tuple *t, Tuple **out)
{
    tagSYM *sym = t->dst->sym;
    for (Tuple *use = t->next; use; use = use->next) {
        if (use->flags & 1) {
            Tuple *s = use->src;
            while (s && !(IsReg(s) && Overlaps(s->sym, sym)))
                s = s->next;
            if (s) {
                if (out)
                    *out = s;
                return use;
            }
        } else if (((1 << use->kind) & 0xffe) && IsReg(use) && Overlaps(use->sym, sym)) {
            if (out)
                *out = use;
            break;
        }
    }
    return 0;
}

__declspec(noinline) void __fastcall Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Tuple::Free(t);
}

// @ 0x10062950 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,306,23,24,25,26,27,330,28,29,30,31,32,33,34,35,36,37,38,39,40,41,285,286,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,103,85,86,87,235,88,89,90,91,183,184,310,311,312,313,314,315,316,317,318,319,320,321,322,323,397,193,194,65,92,111,112,113,114,115,116,117,118,119,120,124,125,303,304,305,272,105,106,107,108,109,110,66,67,68,69,70,71,72,73,74,75,76,77,78,79,80,81,82,83,84,144,145,287,288,289,290,291,121,126,127,128,130,131,132,133,134,135,136,137,237,138,139,140,141,142,143,104~,150,151,152,153,156,93,269,94,95,96,97,98,99,100,101,102,157,300,301,245,246,247,248,249,222,223,324,332,325,326,327,328,329~,158,159,188,189,190,217,218,219,214,215,216,224,225,226,227,228,229,230,122,123,169,170,171,172,173,174,175,231,232,233,148,154,155,206,207,234~,296,297,302,161,162,163,164,202,203,204,205,347,348,349,350,358,359,360,361,362,201,149,236~,177,178,176,179,180,181,182,267,165,166,167,168,333,334,335,336,363,364,365,366,367,146,147,331~,191,192,199,200,307,308,298,299,241,195,196,197,282,259,260,261,262,263,264,265,266,208,209,210,211,212,213,238,239,198,309,244,129~,337,338,339,277,278,279,280,281,283,276,185,186,187,340,341,342,343,344,345,271,257,258,274,275,270,351,352,353,354,355,356,357,250,292,293,294,295,251,252,253,254,388,389,240,284,346,386,220,221,255,256,160,273,242,243/377,378,368,369,372,373,374,375,370,371,379,376,380,381,382,383,384,385,390,391,392,393,394,387,395,396,398,399,400,402,401,403,406,404,405,407,408,409,410,411,412,413,414,415,416,417,418,438,439,440,441,442,443,444,445,446,447,448,419,420,421,422,423,424,425,268~,426,427,428,429,430,431,432,433,434,435,436,437; lines docs/forced/10062950.txt
void BuildAddr(Tuple *t, Tuple *a, Tuple *ref, __int64 offset,
               Tuple *(__fastcall *replace)(Tuple *, Tuple *, Tuple *))
{
    Tuple *base = 0;
    Tuple *index = 0;
    Tuple *lastBaseDef = 0;
    Tuple *lastIndexDef = 0;
    int scale = 1;
    int fromBase = 1;           // whether `a` defines the base or the index
    int changed = 0;
    unsigned refSize = 0;
    int haveDataAddr = 0;       // a data symbol's address is already the base

    if (t->opcode == 0x114)
        return;
    if (ref)
        refSize = ref->type.Size();
    unsigned size = a->type.Size();

    for (;;) {
        if (AnyVolatile(a->src))
            break;

        int folded = 0;
        Tuple *src;
        Tuple *constant;
        switch (a->opcode) {
        case 0x510:             // copy
            if (a == t)
                break;
            switch (a->src->kind) {
            case 1:
            case 2:
                if (fromBase) {
                    if (base)
                        Tuple::Free(base);
                    base = a->src;
                    if (!base->sym->def)
                        fromBase = 0;
                } else {
                    Tuple::Free(index);
                    index = a->src;
                    if (!index->sym->def)
                        fromBase = 1;
                }
                a->src = 0;
                Tuple::Remove(a, 0);
                changed = 1;
                folded = 1;
                break;
            case KIND_CONST:
                if (fromBase) {
                    if (base) {
                        Tuple::Free(base);
                        base = 0;
                    }
                    offset += a->src->value;
                    fromBase = 0;
                } else {
                    Tuple::Free(index);
                    index = 0;
                    offset += scale * Read_value(a->src);
                    fromBase = 1;
                }
                Tuple::Remove(a, 0);
                changed = 1;
                folded = 1;
                break;
            case KIND_SYM:
                if (a->src->opcode != 0x4fc || haveDataAddr)
                    break;
                if (fromBase) {
                    if (base)
                        Tuple::Free(base);
                    base = a->src;
                } else {
                    if (scale != 1)
                        break;
                    Tuple::Free(index);
                    index = a->src;
                }
                a->src = 0;
                Tuple::Remove(a, 0);
                haveDataAddr = 1;
                changed = 1;
                break;
            }
            break;

        case 0x52c: {           // add
            int pair = 0;       // two registers: regroup them with the base and the index
            int fromMemory = 0;
            switch (a->src->kind) {
            case KIND_MEM:
                fromMemory = 1;         // and on as for a register
            case 1:
            case 2:
                switch (Kind(Read_next(a->src))) {
                case KIND_CONST:
                    LoadIndirs(a);
                    src = a->src;
                    if (fromBase) {
                        offset += src->next->value;
                        if (base)
                            Tuple::Free(base);
                        base = a->src;
                        Tuple::Free(base->next);
                        base->next = 0;
                        DETACH_SOURCES(a, t);
                        changed = 1;
                        if (!base->sym->def)
                            fromBase = 0;
                    } else {
                        index = a->src;
                        offset += scale * Read_value(index->next);
                        Tuple::Free(index->next);
                        index->next = 0;
                        a->src = 0;
                        Tuple::Remove(a, 0);
                        changed = 1;
                        if (!index->sym->def)
                            fromBase = 1;
                    }
                    folded = 1;
                    break;
                case KIND_REG:
                    if (fromMemory) {   // let the source that the user of the sum can take stand first
                        Tuple *dst = a->dst;
                        if (HAS_DEF(dst)) {
                            Tuple *leaf;
                            Tuple *use = Tuple::FindUse(a, &leaf);
                            if (use) {
                                if (use->opcode == 0x510 || use->opcode == 0x528 || use->opcode == 0x53d)
                                    Tuple::SwapSrcs(a);
                                else if (use->opcode == 0x50d && Kind(use->src) == KIND_REG)
                                    Tuple::SwapSrcs(a);
                            }
                        }
                    }
                case 2:
                case KIND_MEM:
                    if (fromBase) {
                        if (index) {
                            pair = 1;
                            break;
                        }
                        LoadIndirs(a);
                        if (base)
                            Tuple::Free(base);
                        base = a->src;
                        index = base->next;
                        base->next = 0;
                        DETACH_SOURCES(a, t);
                        changed = 1;
                        if (!base->sym->def)
                            fromBase = 0;
                        folded = 1;
                    } else {
                        if (base) {
                            pair = 1;
                            break;
                        }
                        if (scale != 1)
                            break;
                        LoadIndirs(a);
                        base = a->src;
                        Tuple::Free(index);
                        index = a->src->next;
                        base->next = 0;
                        a->src = 0;
                        Tuple::Remove(a, 0);
                        changed = 1;
                        if (!index->sym->def)
                            fromBase = 1;
                        folded = 1;
                    }
                    break;
                case KIND_SYM:
                    if (fromBase) {
                        if (a->src->next->opcode != 0x4fc || index || haveDataAddr) {
                            pair = 1;
                            break;
                        }
                        LoadIndirs(a);
                        if (base)
                            Tuple::Free(base);
                        index = a->src;
                        base = index->next;
                        index->next = 0;
                        DETACH_SOURCES(a, t);
                        changed = 1;
                        fromBase = 0;
                        haveDataAddr = 1;
                    } else {
                        if (scale != 1 || a->src->next->opcode != 0x4fc || base) {
                            pair = 1;
                            break;
                        }
                        if (haveDataAddr)
                            break;
                        LoadIndirs(a);
                        base = a->src->next;
                        Tuple::Free(index);
                        index = a->src;
                        index->next = 0;
                        a->src = 0;
                        Tuple::Remove(a, 0);
                        changed = 1;
                        haveDataAddr = 1;
                    }
                    folded = 1;
                    break;
                }
                break;

            case KIND_SYM:
                if (IsReg(a->src->next) || Kind(Read_next(a->src)) == KIND_MEM) {
                    if (!fromBase || a->src->opcode != 0x4fc || index || haveDataAddr) {
                        pair = 1;
                        break;
                    }
                    LoadIndirs(a);
                    if (base)
                        Tuple::Free(base);
                    base = a->src;
                    index = base->next;
                    base->next = 0;
                    DETACH_SOURCES(a, t);
                    changed = 1;
                    fromBase = 0;
                    haveDataAddr = 1;
                    folded = 1;
                    break;
                } else {
                    if (Kind(Read_next(a->src)) != KIND_CONST)
                        break;
                    if (a->src->opcode != 0x4fc || haveDataAddr || !fromBase) {
                        pair = 1;
                        break;
                    }
                    offset += a->src->next->value;
                    if (base)
                        Tuple::Free(base);
                    base = a->src;
                    Tuple::Free(base->next);
                    base->next = 0;
                    DETACH_SOURCES(a, t);
                    changed = 1;
                    fromBase = 0;
                    haveDataAddr = 1;
                }
                folded = 1;
                break;

            case KIND_CONST:
                if (!IsReg(a->src->next) && Kind(Read_next(a->src)) != KIND_MEM)
                    break;
                LoadIndirs(a);
                constant = a->src;
                if (fromBase) {
                    offset += constant->value;
                    if (base)
                        Tuple::Free(base);
                    base = a->src->next;
                    Tuple::Free(a->src);
                    DETACH_SOURCES(a, t);
                    changed = 1;
                    if (!base->sym->def)
                        fromBase = 0;
                } else {
                    offset += scale * Read_value(constant);
                    Tuple::Free(index);
                    index = a->src->next;
                    a->src->next = 0;
                    Tuple::Remove(a, 0);
                    changed = 1;
                    if (!index->sym->def)
                        fromBase = 1;
                }
                folded = 1;
                break;
            }

            if (pair && base && index) {        // no room for both: exchange one with a source of the add
                Tuple *first = a->src;
                bool firstDef = HAS_DEF(first);
                if (firstDef && HAS_DEF(first->next)) {
                    if (scale != 1)
                        break;
                    if (fromBase) {
                        if (HAS_DEF(index))
                            break;
                        if (!IsConstKind(index) && !IsSymKind(index) && AdrKilledBetween(index, a, t, 0))
                            break;
                        Tuple *other = index;
                        index = base;
                        base = first;
                        other->next = base->next;
                        a->src = other;
                        base->next = 0;
                    } else {
                        if (HAS_DEF(base))
                            break;
                        if (!IsConstKind(base) && !IsSymKind(base) && AdrKilledBetween(base, a, t, 0))
                            break;
                        Tuple *other = index;
                        index = first->next;
                        first->next = base;
                        base = other;
                    }
                    folded = 1;
                } else if (firstDef || HAS_DEF(first->next)) {
                    if (scale != 1)
                        break;
                    if (fromBase) {
                        if (!HAS_DEF(index) || lastIndexDef != index->sym->def || DefBetween(lastIndexDef, a, t))
                            break;
                        Tuple *other = index;
                        if (HAS_DEF(first)) {
                            index = first;
                            other->next = first->next;
                            a->src = other;
                            index->next = 0;
                        } else {
                            // the second source is the one with a definition
                            index = first->next;
                            other->next = index->next;
                            index->next = 0;
                            a->src->next = other;
                        }
                        fromBase = 0;
                    } else {
                        if (!HAS_DEF(base) || lastBaseDef != base->sym->def || DefBetween(lastBaseDef, a, t))
                            break;
                        Tuple *other = base;
                        if (HAS_DEF(first)) {
                            base = first;
                            other->next = first->next;
                            a->src = other;
                            base->next = 0;
                        } else {
                            // here too it is the second source
                            base = first->next;
                            other->next = base->next;
                            base->next = 0;
                            a->src->next = other;
                        }
                        fromBase = 1;
                    }
                    folded = 1;
                }
            }
            break;
        }

        case 0x52d:             // subtract
            if (Kind(a->src->next) == KIND_CONST && (IsReg(a->src) || a->src->kind == KIND_MEM)) {
                LoadIndirs(a);
                constant = a->src->next;
                if (fromBase) {
                    offset -= constant->value;
                    if (base)
                        Tuple::Free(base);
                    base = a->src;
                    Tuple::Free(base->next);
                    base->next = 0;
                    DETACH_SOURCES(a, t);
                    changed = 1;
                    if (!base->sym->def)
                        fromBase = 0;
                } else {
                    offset -= scale * Read_value(constant);
                    Tuple::Free(index);
                    index = a->src;
                    Tuple::Free(index->next);
                    index->next = 0;
                    a->src = 0;
                    Tuple::Remove(a, 0);
                    changed = 1;
                    if (!index->sym->def)
                        fromBase = 1;
                }
                folded = 1;
            }
            break;

        case 0x52e:             // multiply
            if (Kind(Read_next(a->src)) == KIND_CONST && (IsReg(a->src) || a->src->kind == KIND_MEM)) {
                __int64 factor = Read_next(a->src)->value;
                if (factor != 1 && factor != 2 && factor != 4 && factor != 8)
                    break;
                if (State()->field_123f4 && a->src->next->type.Size() > 4)
                    break;
                FOLD_SCALED((int)factor);
            }
            break;

        case 0x530:             // shift left
            if (Kind(a->src->next) == KIND_CONST) {
                if (State()->field_123f4 && FWvmSafe.value)
                    break;
                if (!IsReg(a->src) && Read_kind(a->src) != KIND_MEM)
                    break;
                __int64 shift = a->src->next->value;
                if (shift != 1 && shift != 2 && shift != 3)
                    break;
                FOLD_SCALED(1 << (int)shift);
            }
            break;
        }
        if (!folded)            // nothing more on this side: try the other one
            fromBase ^= 1;

        // go on with the instruction that defines the base or the index
        if (fromBase) {
            if (!base || !base->sym->def)
                break;
            Tuple *def = Read_def(base->sym);
            if (def == lastBaseDef || def->type.Size() != size)
                break;
            lastBaseDef = def;
            a = def;
        } else {
            if (!index || !index->sym->def)
                break;
            Tuple *def = Read_def(index->sym);
            if (def == lastIndexDef || def->type.Size() != size)
                break;
            lastIndexDef = def;
            a = def;
        }
    }

    unsigned long op;           // the kind of operand
    if (base) {
        base->bits.field_6 = 0;
        base->next = 0;
        if (base->kind == KIND_SYM) {
            if (index) {
                index->bits.field_6 = 0;
                index->next = 0;
                op = 0x500;             // symbol + index * scale
            } else {
                op = 0x4fc;             // symbol
            }
        } else if (index) {
            index->bits.field_6 = 0;
            index->next = 0;
            op = 0x4ff;                 // base + index * scale
        } else {
            op = 0x4fe;                 // base
        }
    } else if (index) {
        index->bits.field_6 = 0;
        index->next = 0;
        if (scale > 1) {
            op = 0x501;                 // index * scale
        } else {
            base = index;
            op = 0x4fe;
            index = 0;
        }
    } else {
        op = 0x4f7;                     // a constant
    }
    if (!changed)
        return;

    if (ref) {
        switch (op) {
        case 0x4f7:
            if (FITS_INT32(offset)) {
                ref->src->bits.field_7 = 0;
                Tuple::RemoveSrc(t, ref->src);
                ref->src = 0;
                ref->offset = (int)offset;
                ref->opcode = MapOpcode(0x504);
            } else {
                Tuple *reg = ref->src;
                Tuple *load = Tuple::MakeUnary(0x13b, reg->type, reg, Tuple::MakeIntConst(reg->type, offset),
                                               Tuple::InsertBefore, t);
                tagSYM *sym = reg->sym;
                if (sym->info->field_10)
                    SymSetSyDef(sym, load);
                else
                    sym->def = load;
            }
            break;
        case 0x4fc:
            if (SymCheckEquiv(base->sym, (long)offset)) {
                tagSYM *sym = SymMakeEquiv(base->sym, ref->type, refSize, (long)offset);
                Tuple *operand = Tuple::MakeSym(0x4fc, ref->type, sym);
                operand->bits.field_13 = Field13(ref);
                operand->bits.field_8 = Field8(ref);
                replace(t, ref, operand);
                Tuple::Free(base);
            } else {
                ref->src->sym->def = Tuple::MakeBinary(0x52c, g_103fa5ac, ref->src, base,
                                                       Tuple::MakeIntConst(g_103fa5ac, offset),
                                                       Tuple::InsertBefore, t);
            }
            break;
        case 0x4fe: {
            unsigned char info = ref->field_3c;
            Tuple *operand = Tuple::MakeIndir(0x4fe, ref->type, 0, 0, base, 0, (unsigned)ref->reg,
                                              info);
            SET_OFFSET(operand, offset, t);
            operand->bits.segment = Segment(ref);
            operand->bits.field_13 = Field13(ref);
            operand->bits.field_8 = Field8(ref);
            replace(t, ref, operand);
            break;
        }
        case 0x4ff:
            if (scale > 1 || base->kind == KIND_REG || index->kind == KIND_REG) {
                unsigned char info = ref->field_3c;
                Tuple *operand = Tuple::MakeIndir(0x4ff, ref->type, 0, 0, base, index, (unsigned)ref->reg,
                                                  info);
                SET_OFFSET(operand, offset, t);
                operand->bits.scale = SCALE_LOG(scale);
                operand->bits.segment = Segment(ref);
                operand->bits.field_13 = Field13(ref);
                operand->bits.field_8 = Field8(ref);
                replace(t, ref, operand);
            } else {
                Tuple *source = ref->src;
                ref->src->sym->def = Tuple::MakeBinary(3, base->type, source, base, index, Tuple::InsertBefore, t);
                if (FITS_INT32(offset)) {
                    ref->offset = (int)offset;
                } else {
                    ref->offset = 0;
                    AddrFixOffset(offset, ref, t);
                }
            }
            break;
        case 0x500: {
            unsigned char info = ref->field_3c;
            Tuple *operand = Tuple::MakeIndir(0x500, ref->type, base->sym, 0, 0, index, (unsigned)ref->reg,
                                              info);
            SET_OFFSET(operand, offset, t);
            operand->bits.scale = SCALE_LOG(scale);
            operand->bits.field_13 = Field13(ref);
            operand->bits.field_8 = Field8(ref);
            replace(t, ref, operand);
            Tuple::Free(base);
            break;
        }
        case 0x501: {
            unsigned char info = ref->field_3c;
            Tuple *operand = Tuple::MakeIndir(0x501, ref->type, 0, 0, 0, index, (unsigned)ref->reg,
                                              info);
            SET_OFFSET(operand, offset, t);
            operand->bits.scale = SCALE_LOG(scale);
            operand->bits.segment = Segment(ref);
            operand->bits.field_13 = Field13(ref);
            operand->bits.field_8 = Field8(ref);
            replace(t, ref, operand);
            break;
        }
        default:
            __assume(0);
        }
    } else {
        switch (op) {
        case 0x4f7:
            t->opcode = MapOpcode(0x13b);
            Tuple::AppendSrc(t, Tuple::MakeIntConst(t->type, offset));
            break;
        case 0x4fc:
            t->opcode = MapOpcode(0x114);
            if (offset == 0) {
                Tuple::AppendSrc(t, base);
            } else if (SymCheckEquiv(base->sym, (long)offset)) {
                Tuple::AppendSrc(t, Tuple::ChangeLeafType(Tuple::MakeDataAddr(0x4fc,
                    SymMakeEquiv(base->sym, g_103fa5b0, base->type.Size(), (long)offset)), base->type));
                Tuple::Free(base);
            } else {
                t->opcode = MapOpcode(0x52c);
                Tuple::AppendSrc(t, base);
                Tuple::AppendSrc(t, Tuple::MakeIntConst(t->type, offset));
            }
            break;
        case 0x4fe:
            if (offset == 0) {
                t->opcode = MapOpcode(0x13b);
                Tuple::AppendSrc(t, base);
            } else if ((HAS_DEF(t->dst) && (base->kind != KIND_REG || base->sym->def))
                       || (base->kind == KIND_REG && base->sym == t->dst->sym)) {
                Tuple::AppendSrc(t, base);
                if (offset > 0) {
                    t->opcode = MapOpcode(3);
                } else {
                    t->opcode = MapOpcode(0x29e);
                    offset = -offset;
                }
                Tuple::AppendSrc(t, Tuple::MakeIntConst(t->type, offset));
            } else {
                t->opcode = MapOpcode(0x114);
                Tuple::AppendSrc(t, Tuple::MakeEa(0x4fe, t->type, 0, 0, base, 0));
                SET_OFFSET(t->src, offset, t);
            }
            break;
        case 0x4ff:
            if (scale <= 1 && (State()->field_115b0 || offset == 0)
                && !(State()->field_115b0 && !FitsInt32(offset))
                && (HAS_DEF(t->dst) || base->kind == KIND_REG || t->dst->sym != base->sym)
                && !(base->kind == KIND_REG && index->kind == KIND_REG && t->dst->kind == KIND_REG
                     && ((t->dst->reg && Read_reg(t->dst)->field_8 == 2) || (base->reg && Read_reg(base)->field_8 == 2))
                     && base->sym != t->dst->sym)) {
                // a plain add
                if (offset != 0)
                    base = Tuple::MakeTmpBinary(3, t->type, base, Tuple::MakeIntConst(t->type, offset),
                                                Tuple::InsertBefore, t)->dst;
                t->opcode = MapOpcode(3);
                Tuple::AppendSrc(t, base);
                Tuple::AppendSrc(t, index);
                if (HAS_DEF(index)) {
                    Tuple *def = Read_def(index->sym);
                    if (def->opcode == 0x13b) {
                        Tuple::ReplaceSrc(t, index, def->src);
                        Tuple::Remove(def, 0);
                    }
                }
            } else if (State()->field_115b0 && offset != 0 && FITS_INT32(offset)) {
                TupleType type = t->type;
                Tuple *operand;
                if (scale == 1) {
                    operand = Tuple::MakeEa(0x4fe, type, 0, (long)offset, index, 0);
                } else {
                    operand = Tuple::MakeEa(0x501, type, 0, (long)offset, 0, index);
                    operand->bits.scale = SCALE_LOG(scale);
                }
                Tuple *part = Tuple::MakeTmpUnary(0x114, type, operand, Tuple::InsertBefore, t);
                t->opcode = MapOpcode(0x114);
                Tuple::AppendSrc(t, Tuple::MakeEa(0x4ff, type, 0, 0, base, part->dst));
            } else {
                t->opcode = MapOpcode(0x114);
                Tuple *operand = Tuple::MakeEa(0x4ff, t->type, 0, 0, base, index);
                SET_OFFSET(operand, offset, t);
                operand->bits.scale = SCALE_LOG(scale);
                Tuple::AppendSrc(t, operand);
            }
            break;
        case 0x500:
            if (State()->field_115b0 && FITS_INT32(offset)) {
                Tuple *part;
                if (offset == 0)
                    part = Tuple::MakeTmpUnary(0x114, t->type, base, Tuple::InsertBefore, t);
                else
                    part = Tuple::MakeTmpBinary(3, t->type, base, Tuple::MakeIntConst(g_103fa5ac, offset),
                                                Tuple::InsertBefore, t);
                t->opcode = MapOpcode(0x114);
                Tuple *operand = Tuple::MakeEa(0x4ff, t->type, 0, 0, part->dst, index);
                operand->bits.scale = SCALE_LOG(scale);
                Tuple::AppendSrc(t, operand);
            } else {
                t->opcode = MapOpcode(0x114);
                Tuple *operand = Tuple::MakeEa(0x500, t->type, base->sym, 0, 0, index);
                SET_OFFSET(operand, offset, t);
                operand->bits.scale = SCALE_LOG(scale);
                Tuple::AppendSrc(t, operand);
                Tuple::Free(base);
            }
            break;
        case 0x501: {
            Tuple *dst;
            if (offset == 0
                && (dst = t->dst,
                    (HAS_DEF(dst) && (index->kind != KIND_REG || index->sym->def) && !AdrUsedInAdr(t))
                    || (index->kind == KIND_REG && Read_sym(index) == t->dst->sym))
                && !index->sym->field_44) {
                t->opcode = MapOpcode(0x288);
                Tuple::AppendSrc(t, index);
                Tuple::AppendSrc(t, Tuple::MakeIntConst(t->type, SCALE_LOG(scale)));
            } else {
                t->opcode = MapOpcode(0x114);
                Tuple *operand = Tuple::MakeEa(0x501, t->type, 0, 0, 0, index);
                SET_OFFSET(operand, offset, t);
                operand->bits.scale = SCALE_LOG(scale);
                Tuple::AppendSrc(t, operand);
            }
            break;
        }
        default:
            __assume(0);
        }
    }
}
