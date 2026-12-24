// ssapeeps.obj: the x86 "Md" callback of the shared CleanSsa pass: how instruction t changes the
// value-equivalence sets (redundant load / copy removal).
#include "accessors.h"
#include <intrin.h>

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
    Tuple *ud_link;                 // 0x18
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
    char field_0[0x11cd0];
    Tuple **def_tuples;             // 0x11cd0: by definition number
    char field_11cd4[0x123e0 - 0x11cd4];
    unsigned next_value;            // 0x123e0
    unsigned field_123e4;
    unsigned *def_values;           // 0x123e8: by definition number
};
extern __declspec(thread) ThreadState tls_0;

// The same from offset 8 on, where the SSA part of the state starts.
struct SsaState {
    char field_8[0x123e0];
    unsigned *def_values;
};
extern __declspec(thread) SsaState tls_8;

extern const unsigned long RegAttrib[];
extern const TupleType g_103e7370;
extern const TupleType g_103e736c;
extern const TupleType g_103e7368;

unsigned CleanSsaMakeSet(unsigned idx, Tuple *t);
void CleanSsaAddToSet(unsigned a, unsigned b, Tuple *t);
void CleanSsaAddToSetData(unsigned set, Tuple *t);
void CleanSsaMakeSubset(unsigned a, unsigned b, Tuple *t);
int MscIsTupCopy(Tuple *t, int mode);

static __forceinline unsigned DefNo(Tuple *t)
{
    return t->field_14 >> 2;
}

// Whether the kind is one of those in the mask. The mask is kept in a local: the original tests it with an `and`. The
// barrier emits nothing; it keeps c2 from sharing one shift between the tests, which the original repeats every time.
CHECKED_READ(kind)
static __forceinline int KindIn(Tuple *leaf, int kinds)
{
    int mask = (1 << leaf->kind) & kinds;
    _ReadWriteBarrier();
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int IsRegister(Tuple *leaf)
{
    return leaf->kind == 1 && leaf->reg && leaf->reg->storage == 1;
}

// Whether the leaf takes part in SSA and has a definition. A register with attribute 4 never does.
static __forceinline int IsDefined(Tuple *leaf)
{
    unsigned char kind = leaf->kind;
    if (!KindIn(leaf, 6) && !KindIn(leaf, 0x60))
        return 0;
    if (kind == 1 && leaf->reg && leaf->reg->storage == 1 && (RegAttrib[leaf->reg->reg] & 4))
        return 0;
    if (!leaf->ud_link)
        return 0;
    return 1;
}

// Whether a value of the type fits a register as it is.
static __forceinline int TypeFits(const TupleType &type)
{
    if (TupleType::EquivType(type, g_103e7370) || TupleType::EquivType(type, g_103e736c) || TupleType::EquivType(type, g_103e7368))
        return 1;
    unsigned base = type.BaseType();
    if (base == 0xc && type.Size() <= 0x10)
        return 1;
    if (base == 0xd && type.Size() <= 0x10)
        return 1;
    if (base == 0xe && type.Size() <= 0x10)
        return 1;
    return 0;
}

static __forceinline int IsMove(Tuple *t, Tuple *dst, Tuple *src)
{
    switch (t->opcode) {
    case 0x151: case 0x33c:
        if (!TypeFits(src->type) || !TypeFits(dst->type))
            return 0;
        // fall through
    case 0x154: case 0x159: case 0x33e: case 0x342:
        if (t->type.Size() >= 0x10)
            return 0;
        // fall through
    case 0x13b: case 0x13c: case 0x13d: case 0x142: case 0x143: case 0x15e: case 0x15f:
    case 0x326: case 0x327: case 0x32a: case 0x32b: case 0x344: case 0x345:
        return 1;
    }
    return 0;
}

// The second half can never hold, but the original tests it too.
static __forceinline int IsSymbol(Tuple *leaf)
{
    if (leaf->kind == 2)
        return 1;
    _ReadWriteBarrier();
    unsigned char kind = leaf->kind;
    if (kind == 2) {
        _ReadWriteBarrier();
        if (leaf->kind == 6)
            return 1;
    }
    return 0;
}

// A register-to-register copy: dst joins src's definition set (the union is written out here, as the original does).
static __forceinline void CopyRegToReg(Tuple *dst, Tuple *src)
{
    if (!IsDefined(dst) || !IsDefined(src))
        return;
    unsigned from = DefNo(src->ud_link);
    unsigned to = DefNo(dst);
    unsigned value = tls_0.def_values[from];
    if (!value) {
        value = tls_0.next_value++;
        tls_0.def_values[from] = value;
    }
    tls_0.def_values[to] = value;
}

// @ 0x100675b0 open 86% regalloc: the original keeps the source's kind in a byte on the stack, dst in edi, src in esi and 0xfff and 0x10 in stack slots; the tails of the repeated tests are merged differently and the profile moves a third of the function to the cold section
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
        unsigned char kind = src->kind;
        if (IsDefined(src)) {
            // The definition may be of another part of the register or symbol.
            if (kind == 1) {
                if (src->reg->offset != src->ud_link->reg->offset)
                    return;
            } else if (kind == 2) {
                if (src->sym->offset != src->ud_link->sym->offset)
                    return;
            }
        }
        if (IsMove(t, dst, src) && dst->kind == 1 && src->kind == 1) {
            CopyRegToReg(dst, src);
            return;
        }
        if (MscIsTupCopy(t, 0) && dst->kind == 1 && IsSymbol(src)) {
            if (IsDefined(src)) {
                if (!IsDefined(dst))
                    return;
                unsigned to = DefNo(dst);
                unsigned from = DefNo(src->ud_link);
                Tuple *def = tls_0.def_tuples[from];
                if (def && def->sym->offset == src->sym->offset)
                    CleanSsaAddToSet(from, to, src->ud_link);
            } else if (IsDefined(dst)) {
                CleanSsaMakeSet(DefNo(dst), src);
            }
            return;
        }
        if (MscIsTupCopy(t, 0) && src->kind == 1 && IsSymbol(dst)) {
            if (IsDefined(dst)) {
                if (IsDefined(src))
                    CleanSsaAddToSet(DefNo(src->ud_link), DefNo(dst), src->ud_link);
            } else if (IsDefined(src)) {
                unsigned from = DefNo(src->ud_link);
                SsaState *state = &tls_8;
                __assume(state != 0);
                unsigned value = state->def_values[from];
                if (value)
                    CleanSsaAddToSetData(value, dst);
                else
                    CleanSsaMakeSet(from, dst);
            }
            return;
        }
        if (kind == 7 && IsDefined(dst))
            CleanSsaMakeSet(DefNo(dst), src);
        return;
    }

    case 0x2b5: {
        // xor r, r: the register becomes the constant 0.
        if (!IsDefined(dst))
            return;
        Tuple *src = t->src;
        if (IsRegister(src) && IsRegister(src->next) && src->reg == src->next->reg)
            CleanSsaMakeSet(DefNo(dst), Tuple::MakeIntConst(TupleType(TY_INT, dst->type.Size()), 0));
        return;
    }

    case 0x53f: {
        // dst's set follows src, or the definition after the constant.
        if (!IsDefined(dst))
            return;
        Tuple *src = t->src;
        if (src->kind == 7)
            CleanSsaMakeSubset(DefNo(src->next->ud_link), DefNo(dst), src);
        else if (IsDefined(src))
            CleanSsaMakeSubset(DefNo(src->ud_link), DefNo(dst), 0);
        return;
    }

    case 0x540:
        // dst's set follows the definition of the second operand.
        if (IsDefined(dst))
            CleanSsaMakeSubset(DefNo(t->src->next->ud_link), DefNo(dst), 0);
        return;
    }
}
