class TupleType {
public:
    union {
        unsigned bits;
        unsigned short size : 12;
        struct {
            unsigned : 12;
            unsigned base : 5;
        };
    };
    TupleType(const TupleType &t) : bits(t.bits) { }
    static bool EquivType(const TupleType &a, const TupleType &b);
};
class Tuple {
public:
    void *vtable;
    Tuple *next;                                   // 0x04
    unsigned long opcode;
    unsigned field_c;
    TupleType type;                                // 0x10
    char field_14[0x1c];
    Tuple *src;                                    // 0x30
    Tuple *dst;                                    // 0x34
    char field_38[0x10];
    unsigned short intrinNum;                      // 0x48
};
struct IntrinsicInfo {
    unsigned flags;                                // 0x2c800: field_4 names the type
    TupleType type;
    int field_8;
};
extern const IntrinsicInfo g_102faf5c[];
struct IntrinsicType { TupleType type; int field_4[2]; };
extern const IntrinsicType g_102faf60[];            // the same table from its second field on
extern TupleType g_103fa5fc;
extern TupleType g_103fa5f8;
extern TupleType g_103fa5f4;
extern TupleType g_103fa5f0;
extern TupleType g_103fa5ec;
extern TupleType g_103fa5e8;
extern TupleType g_103fa5e4;
extern TupleType g_103fa5e0;
extern TupleType g_103fa5d8;
extern TupleType g_103fa5d4;
extern const TupleType g_103e7368, g_103e736c, g_103e7370;

// The type picked so far, or the source's own when none is picked yet and the source has one of the MMX, SSE or AVX
// types. It has no public name; that it is a function of its own is inferred from the code. The two early returns at
// the last test are needed for the bytes: each failing side then keeps a copy of `result` of its own, and c2 reloads
// src once in front of that test.
static __forceinline unsigned MergeSourceType(unsigned result, const Tuple *src)
{
    const TupleType *p = &src->type;
    unsigned srcBits = p->bits, base = (srcBits >> 12) & 0x1f;
    if (!(base == 0xf || TupleType::EquivType(*p, g_103e7370)
          || TupleType::EquivType(*p, g_103e736c) || TupleType::EquivType(*p, g_103e7368)
          || (base == 0xc && p->size <= 16) || (base == 0xd && p->size <= 16))) {
        if (base != 0xe)
            return result;
        if (p->size > 16)
            return result;
    }
    if (result == g_103fa5ec.bits)
        return srcBits;
    return result;
}

// @ 0x10151120 forced 0,1,2,3,4,5,6,7,8,29,31,52,53,54,30,12,22,23,24,25,26,27,9,10,17,20,11,28/18,21,13,14,15,16,19,32,33,34,35,36,37,38,39,40,41,42,44~,46,45,47,48,49,43,50,51
// CgiMMPickBaseType: the type an MMX, SSE or AVX intrinsic works on (cgintrin.obj).
TupleType CgiMMPickBaseType(Tuple *t, int, Tuple **const)
{
    switch (t->intrinNum) {
    case 0x323: case 0x613: case 0x913:
        return g_103fa5e8;
    case 0x326: case 0x912:
        return g_103fa5e4;
    case 0x7eb: case 0xaef: case 0xaf0: case 0xb04: case 0xb05:
        return g_103fa5fc;
    case 0x7ec: case 0xab3: case 0xab4:
        return g_103fa5d4;
    case 0x80d:
        return g_103fa5f8;
    case 0x80f:
        return g_103fa5d8;
    case 0x811:
        return g_103fa5f4;
    case 0x813:
        return g_103fa5f0;
    case 0x911:
        return g_103fa5e0;
    }
    TupleType result = t->type;
    bool fromSources;
    {
        TupleType type = result;        // in a block of its own: its stack slot is used again in the loop
        if (g_102faf5c[t->intrinNum].flags & 0x2c800)
            return g_102faf60[t->intrinNum].type;
        fromSources = TupleType::EquivType(type, g_103fa5ec);
    }
    if (fromSources) {
        for (Tuple *src = t->src; src; src = src->next)
            result.bits = MergeSourceType(result.bits, src);
    }
    return result;
}
