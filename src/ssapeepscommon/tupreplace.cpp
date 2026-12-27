// Preserve the original operand's width and volatility when replacing a use.
#include "context.h"
struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[0x1f];
    int bitOffset;
};

class TupleType {
public:
    unsigned bits;
    __forceinline TupleType(const TupleType &ty) : bits(ty.bits) {}
    __forceinline unsigned short Size() const { return (unsigned short)bits & 0xfff; }
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind;
    char field_d[3];
    TupleType type;
    char field_14[8];
    unsigned operandFlags;
    char field_20[8];
    union { tagSYM *reg; int low; };
    int high;
    Tuple *src, *dst;

    static Tuple *UseLeaf(Tuple *);
    static int HasVolatile(Tuple *);
    static Tuple *ReplaceAndUnlinkSrc(Tuple *, Tuple *, Tuple *);
    static Tuple *ReplaceSrcVolatile(Tuple *, Tuple *, int, Tuple *, int);
    static void Free(Tuple *);
};

extern const TupleType g_103fa2d0;
void SsaRemoveAllUses(Tuple *);
void SsaAddAllUses(Tuple *);
Tuple *SzoRetypeLeaf(Tuple *, TupleType, int);

static __forceinline int readsVolatile(Tuple *p)
{
    return Tuple::HasVolatile(p) ||
        ((1u << p->kind & 0x60) && p->src && Tuple::HasVolatile(p->src));
}

// @ 0x10062270 forced 0,6,2,3,8,19,20,25,10,21,12,4,5,26,27,28,14,15,30,31,22,23,24,11,16,29,32,33/7,1,17,18,9,13; frame align pad; speed off; counts entry=1000 fill; conv ?ReplaceSrcVolatile@Tuple@@SIPAV1@PAV1@0H0H@Z dead=4; reg t369 ecx; reg t360 ecx; reg s22 edx
void __fastcall PpSsaTupReplaceSrc(Tuple *t, Tuple *old, Tuple *src)
{
    SsaRemoveAllUses(t);
    if ((t->opcode == 0x248 || t->opcode == 0x316) && old->kind == 1 && src->kind != 1) {
        src = Tuple::UseLeaf(src);
        src->operandFlags &= ~0x40u;
        // The high bits of the selector become a byte offset.
        int index = t->src->next->next->low >> 6;
        SzoRetypeLeaf(src, g_103fa2d0, index * 4);
        t->src->next->next->low &= 0x3f;
    } else if (src->type.Size() != old->type.Size() && src->kind != 7) {
        src = Tuple::UseLeaf(src);
        src->operandFlags &= ~0x40u;
        int offset;
        if (old->kind == 1 && old->reg && old->reg->kind == 1)
            offset = old->reg->bitOffset / 8;
        else
            offset = 0;
        SzoRetypeLeaf(src, old->type, offset);
    }

    if (((int &)tlsContext.aliasSym)) {
        int wasVolatile = readsVolatile(old);
        int isVolatile = readsVolatile(src);
        if (wasVolatile ^ isVolatile) {
            Tuple::ReplaceSrcVolatile(t, old, wasVolatile, src, isVolatile);
            SsaAddAllUses(t);
            return;
        }
    }
    Tuple::ReplaceAndUnlinkSrc(t, old, src);
    Tuple::Free(old);
    SsaAddAllUses(t);
}
