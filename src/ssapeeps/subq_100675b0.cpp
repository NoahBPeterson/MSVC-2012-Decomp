// build: ltcg
// The x86 part of CleanSSA: how an instruction changes the sets of definitions that hold the same value.
#include "accessors.h"

struct tagSYM {
    char field_0[8];
    unsigned char storage;          // 0x08: 1 is a register
    char field_9[0x17];
    unsigned reg;                   // 0x20: register number
    unsigned field_24;              // 0x24
    long offset;                    // 0x28
};

enum TyBaseType { TY_INT = 2 };
enum TyFEAlign { ALIGN_DEFAULT = 0 };

class TupleType {
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
public:
    unsigned bits;                  // bits 0..11: the size; bits 12..16: the base type

    TupleType(TyBaseType base, unsigned short size, TyFEAlign align);
    __forceinline TupleType(TyBaseType base, unsigned short size) { Init(base, size, ALIGN_DEFAULT); }
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    __forceinline unsigned short Size() const { return (unsigned short)bits & 0xfff; }
    static bool EquivType(const TupleType &a, const TupleType &b);
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    TupleType type;                 // 0x10
    unsigned field_14;              // 0x14: the SSA definition number above two flag bits
    Tuple *def;                     // 0x18
    char field_1c[8];
    tagSYM *sym;                    // 0x24
    tagSYM *reg;                    // 0x28
    char field_2c[4];
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34

    static Tuple *MakeIntConst(TupleType type, __int64 value);
};

// The state of the thread.
struct ThreadState {
    char field_8[0x11cd0 - 8];
    Tuple **defTuples;              // 0x11cd0: by definition number
    char field_11cd4[0x123e0 - 0x11cd4];
    unsigned nextValue;             // 0x123e0
    unsigned field_123e4;
    unsigned *defValues;            // 0x123e8: by definition number
};
struct ThreadBlock { char field_0[8]; ThreadState state; };
__declspec(thread) ThreadBlock tls_0;

extern const unsigned long RegAttrib[];
extern const TupleType g_103e7370;
extern const TupleType g_103e736c;
extern const TupleType g_103e7368;

__declspec(noinline) bool TupleType::EquivType(const TupleType &a, const TupleType &b)
{
    return a.bits == b.bits;
}
// Not in the original: with its address taken, the calls below may change any scratch register, as the original assumes.
bool (__fastcall *g_equiv)(const TupleType &, const TupleType &) = TupleType::EquivType;

// As in src/tupleType/init.cpp. It does not read its last parameter, so the call leaves that word of the stack as it is.
__declspec(noinline) void TupleType::Init(TyBaseType base, unsigned short size, TyFEAlign)
{
    bits = ((base & 0x1f) << 12) | (size & 0xfff);
}

// Not in the original: a caller with another base type, so that the link does not take TY_INT below for the only one and drop it from the call.
TupleType::TupleType(TyBaseType base, unsigned short size, TyFEAlign align)
{
    Init(base, size, align);
}

unsigned CleanSsaMakeSet(unsigned idx, Tuple *t);
void CleanSsaAddToSetData(unsigned set, Tuple *t);
void CleanSsaMakeSubset(unsigned a, unsigned b, Tuple *t);
int MscIsTupCopy(Tuple *t, int mode);

CHECKED_READ(kind)
CHECKED_READ(def)

static __forceinline ThreadState *State()
{
    ThreadState *state = &tls_0.state;
    __assume(state != 0);
    return state;
}

static __forceinline unsigned DefNo(Tuple *t)
{
    return t->field_14 >> 2;
}

// These three read a field through a reference: c2 then keeps every read apart, as in the original.
static __forceinline tagSYM *RegOf(Tuple *leaf)
{
    tagSYM *const &reg = leaf->reg;
    return reg;
}

static __forceinline Tuple *NextOf(Tuple *leaf)
{
    Tuple *const &next = leaf->next;
    return next;
}

static __forceinline unsigned char KindOf(Tuple *leaf)
{
    const unsigned char &kind = leaf->kind;
    return kind;
}

// Two returns keep the mask as a value.
static __forceinline int KindIn(Tuple *leaf, int kinds)
{
    int mask = 1 << Read_kind(leaf) & kinds;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int IsRegister(Tuple *leaf)
{
    return KindOf(leaf) == 1 && leaf->reg && leaf->reg->storage == 1;
}

// The body of CleanSsaAddToSet (src/ssapeepscommon/sets.cpp), which the original has inline at the first of the three calls.
// It does not read t: the original pushes a word for it without loading it.
static __forceinline void AddToSet(unsigned a, unsigned b, Tuple *)
{
    unsigned value = tls_0.state.defValues[a];
    if (!value) {
        value = tls_0.state.nextValue++;
        tls_0.state.defValues[a] = value;
    }
    tls_0.state.defValues[b] = value;
}

__declspec(noinline) void CleanSsaAddToSet(unsigned a, unsigned b, Tuple *t)
{
    AddToSet(a, b, t);
}

// Whether the leaf takes part in SSA and has a definition. A register with attribute 4 never does.
static __forceinline int IsDefined(Tuple *leaf)
{
    if (!KindIn(leaf, 6) && !KindIn(leaf, 0x60))
        return 0;
    if (leaf->kind == 1 && leaf->reg && leaf->reg->storage == 1 && (RegAttrib[leaf->reg->reg] & 4))
        return 0;
    if (!Read_def(leaf))
        return 0;
    return 1;
}

static __forceinline const TupleType &TypeOf(Tuple *t)
{
    __assume(t != 0);
    return t->type;
}

// Whether a value of the type fits a register as it is.
static __forceinline bool TypeFits(const TupleType &type)
{
    if (TupleType::EquivType(type, g_103e7370) || TupleType::EquivType(type, g_103e736c) || TupleType::EquivType(type, g_103e7368))
        return true;
    unsigned base = type.BaseType();
    return base == 0xc && type.Size() <= 0x10 || base == 0xd && type.Size() <= 0x10 || base == 0xe && type.Size() <= 0x10;
}

// The body of MscIsTupCopy (src/misc/istupcopy.cpp), which the original has inline at the first of the three calls.
static __forceinline int IsTupCopy(Tuple *t, int)
{
    switch (t->opcode) {
    case 0x13b: case 0x13c: case 0x13d: case 0x142: case 0x143:
    case 0x15e: case 0x15f: case 0x326: case 0x327: case 0x32a:
    case 0x344: case 0x345:
        return 1;
    case 0x32b:
        return 1;
    case 0x151: case 0x33c:
        if (!TypeFits(TypeOf(t->src)) || !TypeFits(TypeOf(t->dst)))
            return 0;
        // fall through
    case 0x154: case 0x159: case 0x33e: case 0x342:
        if (TypeOf(t).Size() < 16)
            return 1;
        break;
    }
    return 0;
}

__declspec(noinline) int MscIsTupCopy(Tuple *t, int mode)
{
    return IsTupCopy(t, mode);
}

// The second half can never hold, but the original tests it, at both uses. The order matters: with the test for 6 between
// the two for 2, FgCompareMerge cannot fold them, and PogoOptPeeps, which runs later and only with a profile, puts the
// second test for 2 in front of the one for 6. So the original has `cmp al, 2 / je / cmp al, 2 / je`.
static __forceinline int IsSymbol(Tuple *leaf)
{
    if (KindOf(leaf) == 2)
        return 1;
    if (KindOf(leaf) == 6)
        if (KindOf(leaf) == 2)
            return 1;
    return 0;
}

// The profile is a guess, not measured: the odds of four branches, the others filled in from them.
// @ 0x100675b0 forced 0,1,2,3,4,5,6,179,52,54,55,56,57,58,59,60,63,64,65,66,67,96,95,97,98,117,118,119,120,140,141,169,22,23,24,53~,99,101,102,103,104,105,106,108,109,110,111,112,113,114,115,122,124,128,170,172,173,174,175,176,177,178,142,143,145,147,151,160,162,163,164,165,166,167,168,7,9,10,11,12,13,14,15,16,17,18,19,20,21,94~,121,129,131,132,133,134,135,136,137,138,139,61,62,171~,152,154,155,156,157,158,159,8~,116/25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,68,69,70,71,72,73,74,75,76,77,78,79,80,81,82,83,84,85,86,87,88,89,90,91,92,93,100,107,123,125,126,127,130,144,146,148,149,150,153,161; speed off; counts entry=1000 fill L3#1=1000/0 L36#2=1000/0 L43#2=970/30 L57#2=999/1
void CleanSsaMdUpdateSets(Tuple *t)
{
    Tuple *dst = t->dst;
    if (!dst)
        return;
    switch (t->opcode) {
    case 0x13b:
    case 0x154:
    case 0x159:
    case 0x33e:
    case 0x342: {
        Tuple *src = t->src;
        if (IsDefined(src)) {
            // The definition may be of another part of the register or symbol.
            if (src->kind == 1) {
                tagSYM *reg = src->reg;
                if (reg->offset != src->def->reg->offset)
                    return;
            } else if (src->kind == 2) {
                tagSYM *sym = src->sym;
                if (sym->offset != src->def->sym->offset)
                    return;
            }
        }
        if (IsTupCopy(t, 0) && KindOf(dst) == 1 && KindOf(src) == 1) {
            if (IsDefined(dst) && IsDefined(src))
                AddToSet(DefNo(src->def), DefNo(dst), src->def);
            return;
        }
        if (MscIsTupCopy(t, 0) && KindOf(dst) == 1 && IsSymbol(src)) {
            if (IsDefined(src)) {
                if (!IsDefined(dst))
                    return;
                unsigned to = DefNo(dst);
                unsigned from = DefNo(Read_def(src));
                Tuple *def = tls_0.state.defTuples[from];
                if (def && def->sym->offset == src->sym->offset)
                    CleanSsaAddToSet(from, to, src->def);
            } else if (IsDefined(dst)) {
                CleanSsaMakeSet(DefNo(dst), src);
            }
            return;
        }
        if (MscIsTupCopy(t, 0) && KindOf(src) == 1 && IsSymbol(dst)) {
            if (IsDefined(dst)) {
                if (IsDefined(src))
                    CleanSsaAddToSet(DefNo(src->def), DefNo(dst), src->def);
            } else if (IsDefined(src)) {
                unsigned from = DefNo(src->def);
                unsigned value = State()->defValues[from];
                if (!value)
                    CleanSsaMakeSet(from, dst);
                else
                    CleanSsaAddToSetData(value, dst);
            }
            return;
        }
        if (src->kind == 7 && IsDefined(dst))
            CleanSsaMakeSet(DefNo(dst), src);
        return;
    }

    case 0x2b5: {
        // xor r, r: the register becomes the constant 0.
        if (!IsDefined(dst))
            return;
        Tuple *src = t->src;
        if (IsRegister(src) && IsRegister(src->next) && RegOf(src) == NextOf(src)->reg) {
            unsigned to = DefNo(dst);
            CleanSsaMakeSet(to, Tuple::MakeIntConst(TupleType(TY_INT, dst->type.Size()), 0));
        }
        return;
    }

    case 0x53f: {
        // dst's set follows src, or the definition after the constant.
        if (!IsDefined(dst))
            return;
        Tuple *src = t->src;
        unsigned to = DefNo(dst);
        if (src->kind == 7)
            CleanSsaMakeSubset(DefNo(src->next->def), to, src);
        else if (IsDefined(src))
            CleanSsaMakeSubset(DefNo(src->def), to, 0);
        return;
    }

    case 0x540:
        // dst's set follows the definition of the second operand.
        if (IsDefined(dst)) {
            unsigned to = DefNo(dst);
            CleanSsaMakeSubset(DefNo(t->src->next->def), to, 0);
        }
        return;
    }
}
