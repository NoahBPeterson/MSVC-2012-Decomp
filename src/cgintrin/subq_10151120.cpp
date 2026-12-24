// @ 0x10151120 open 82% regalloc: the instructions agree; the original keeps the result in esi beside the copy it tests, spills src, its type and the pointer to it, and hoists 16 (edi) but not 0xfff (edx) out of the loop, where c2 hoists both here. With the result in a variable of its own and src and srcType forced to spill only the two constants change places
// CgiMMPickBaseType: the type an MMX, SSE or AVX intrinsic works on (cgintrin.obj).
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
extern const TupleType g_103fa5d4, g_103fa5d8, g_103fa5e0, g_103fa5e4, g_103fa5e8, g_103fa5ec, g_103fa5f0, g_103fa5f4,
    g_103fa5f8, g_103fa5fc;
extern const TupleType g_103e7368, g_103e736c, g_103e7370;

static __forceinline unsigned BaseOf(const TupleType &type) { return (type.bits >> 12) & 0x1f; }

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
    TupleType type = t->type;
    if (g_102faf5c[t->intrinNum].flags & 0x2c800)
        return g_102faf60[t->intrinNum].type;
    if (TupleType::EquivType(type, g_103fa5ec)) {
        for (Tuple *src = t->src; src; src = src->next) {
            const TupleType *p = &src->type;
            TupleType srcType = *p;
            unsigned base = BaseOf(srcType);
            if (base == 0xf || TupleType::EquivType(*p, g_103e7370)
                || TupleType::EquivType(*p, g_103e736c) || TupleType::EquivType(*p, g_103e7368)
                || (base == 0xc && p->size <= 16) || (base == 0xd && p->size <= 16)
                || (base == 0xe && p->size <= 16)) {
                if (type.bits == g_103fa5ec.bits)
                    type = srcType;
            }
        }
    }
    return type;
}
