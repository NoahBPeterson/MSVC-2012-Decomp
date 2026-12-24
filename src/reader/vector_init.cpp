struct tagSYM;

// The types of tuple.h, as far as this function reads them. The copy constructor is __forceinline here: the function's
// profile (forced) would otherwise leave it out of line in the block that ran less often.
class TupleType {
public:
    unsigned bits;                                  // 0x00: bits 0..11 the size
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d: bit 0, an instruction
    unsigned char field_e;                          // 0x0e
    unsigned char condition;                        // 0x0f
    TupleType type;                                 // 0x10
    int field_14[4];                                // 0x14
    tagSYM *sym;                                    // 0x24
    int field_28[2];                                // 0x28
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
};
struct tagSYM {
    int field_0[3];
    tagSYM *base;                                   // 0x0c
    int field_10[6];
    int offset;                                     // 0x28
};
Tuple *RdrRevertZeroInit(Tuple *, tagSYM *, TupleType, int, int);

// The last of the assignments that fill base[offset..end) with constants, element by element.
// @ 0x101a6760 forced 0,4,7,8,10,11,12,14,15,16,17,1,2,5,6,3,13~,9; counts entry=1000 bi@1.0=0:0:0 fill; speed off; reg _src$1 ebx; reg _size$1 edx; reg _offset$1 edi; reg _dst$1 edx
Tuple *RdrConstantVectorInitHelper(Tuple *t, tagSYM *base, TupleType type, int offset, int end)
{
    Tuple *last = 0;
    int size = type.bits & 0xfff;
    while (t) {
        if (offset >= end)
            break;
        if (!(t->flags & 1))
            return 0;
        if (t->opcode == 0x50d)
            return RdrRevertZeroInit(t, base, type, offset, end);
        if (t->opcode != 0x510)
            return 0;
        Tuple *dst = t->dst;
        if (dst->kind != 2)
            return 0;
        Tuple *src = t->src;
        if (src->kind != 7 && src->kind != 8)
            return 0;
        tagSYM *sym = dst->sym;
        if (sym->base != base || t->type.bits != type.bits || sym->offset != offset)
            return 0;
        offset += size;
        last = t;
        t = t->next;
    }
    Tuple *stop = t;
    __assume(stop == t);    // Keeps the test below; without it c2 knows that t is not null after the break.
    if (!stop)
        return 0;
    return last;
}
