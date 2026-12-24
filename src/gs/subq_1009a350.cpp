// GSOptCheckUseIsSafe (gs.obj): can this use of a parameter's value be followed to one base symbol, offset and scale?
#include "accessors.h"

struct tagSYM;
class Tuple;

class TupleType {
public:
    unsigned bits;
    __forceinline TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}   // makes c2 build the arguments in place
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};
class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned long opcode;           // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char allocationFlags;  // 0x0e
    unsigned char field_f;          // 0x0f
    TupleType type;                 // 0x10
    int field_14;                   // 0x14
    Tuple *prev;                    // 0x18
    unsigned operandFlags;          // 0x1c
    unsigned short line;            // 0x20
    unsigned short field_22;        // 0x22
    tagSYM *sym;                    // 0x24
    __int64 value;                  // 0x28
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    int field_38;                   // 0x38

    static Tuple *FindUse(Tuple *instr, Tuple **leaf);
    static __int64 FixIval(__int64 value, TupleType type);
    static Tuple *FindMemRef(Tuple *instr, Tuple *leaf, Tuple **out);
};
struct tagSYM {
    unsigned type;                  // 0x00
    char pad_4[0x14];
    Tuple *def;                     // 0x18
};

int GSOptCheckOffsetAndScale(Tuple *, tagSYM **, unsigned __int64 *, unsigned __int64 *);
int GSOptCheckCallUseIsSafe(Tuple *, Tuple *, tagSYM **, unsigned __int64 *, unsigned __int64 *, int *);
int GSOptCheckIntrinUseIsSafe(Tuple *, Tuple *, tagSYM **, unsigned __int64 *, unsigned __int64 *);

// The size bits of the type, computed in 16 bits.
static __forceinline unsigned short SizeOf(Tuple *t)
{
    unsigned short size = (unsigned short)t->type.bits & 0xfff;
    return size;
}

static __forceinline bool IsIntegral(Tuple *t)
{
    return ((1 << t->type.BaseType()) & 0x1e) != 0;
}

static __forceinline int AddOperand(Tuple *other, tagSYM **pbase, unsigned __int64 *poffset, unsigned __int64 *pscale)
{
    unsigned __int64 offset = 0;
    unsigned __int64 scale = 1;
    tagSYM *sym = 0;
    if (!GSOptCheckOffsetAndScale(other, &sym, &offset, &scale))
        return 0;
    if (sym != 0) {
        if (*pbase != 0)
            return 0;
        *pbase = sym;
    }
    *poffset += offset;
    *pscale *= scale;
    return 1;
}

// @ 0x1009a350 open 96% layout: with `counts entry=1000 bi@1.0=0:0:0 fill` and `speed off` every instruction is the original's but for the jumps, and prove finds the block order; but the comparisons of the switch have no count in a guessed profile, so c2 moves them to the cold section (51 bytes stay in the main one). Tried 13 sets of branch weights, `switch@` and `v@` keys (refused), the tail as a recursive call (c2 keeps the call: a local has its address taken)
int GSOptCheckUseIsSafe(Tuple *t, Tuple *use, tagSYM **pbase, unsigned __int64 *poffset,
                        unsigned __int64 *pscale, int *pflag)
{
    // The whole-program link knew that these point to different variables: __restrict tells this build.
    tagSYM **__restrict base = pbase;
    unsigned __int64 *__restrict offsetOut = poffset;
    unsigned __int64 *__restrict scaleOut = pscale;
    for (;;) {
        Tuple *__restrict leaf = use;
        Tuple *found = 0;
        *base = 0;
        *offsetOut = 0;
        *scaleOut = 1;
        if (leaf->operandFlags & 0x80) {
            Tuple *owner;
            Tuple *ref = Tuple::FindMemRef(t, use, &owner);
            if (owner == t->dst) {
                *offsetOut = (int)SizeOf(ref);
            } else {
                *offsetOut = 0;
                *base = 0;
            }
            return 1;
        }
        Tuple *user;
        Tuple *dst;
        switch (t->opcode) {
        case 0x50d:
            user = Tuple::FindUse(t, &found);
            if (user->kind == 0xe)
                return GSOptCheckCallUseIsSafe(user, found, base, offsetOut, scaleOut, pflag);
            if (user->kind == 0x12)
                return GSOptCheckIntrinUseIsSafe(user, found, base, offsetOut, scaleOut);
            return 0;
        case 0x52c: {
            Tuple *other = t->src;
            if (use == other)
                other = other->next;
            dst = t->dst;
            if (!((1 << dst->kind) & 6) || dst->sym->def == 0)
                return 0;
            user = Tuple::FindUse(t, &found);
            if (!GSOptCheckUseIsSafe(user, found, base, offsetOut, scaleOut, pflag))
                return 0;
            if (!AddOperand(other, base, offsetOut, scaleOut))
                return 0;
            *offsetOut = Tuple::FixIval(*offsetOut, user->type);
            return 1;
        }
        case 0x514:
        case 0x579:
            dst = t->dst;
            if (dst == 0)
                return 1;
            if (!((1 << dst->kind) & 6) || dst->sym->def == 0)
                return 0;
            if (!IsIntegral(dst) || !IsIntegral(t->src))
                return 0;
            t = Tuple::FindUse(t, &found);
            use = found;
            continue;
        case 0x528:
            *pflag = 1;
            return 1;
        case 0x53d:
            return 1;
        }
        return 0;
    }
}
