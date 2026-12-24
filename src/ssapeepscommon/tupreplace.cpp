// Preserve the original operand's width and volatility when replacing a use.
struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[0x1f];
    int bitOffset;
};

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &ty) : bits(ty.bits) {}
    unsigned short Size() const { return (unsigned short)bits & 0xfff; }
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

extern __declspec(thread) int tls_ec38;
extern const TupleType g_103fa2d0;
void SsaRemoveAllUses(Tuple *);
void SsaAddAllUses(Tuple *);
Tuple *SzoRetypeLeaf(Tuple *, TupleType, int);

static __forceinline int readsVolatile(Tuple *p)
{
    return Tuple::HasVolatile(p) ||
        ((1u << p->kind & 0x60) && p->src && Tuple::HasVolatile(p->src));
}

// @ 0x10062270 open 83% layout: the original splits the selector and volatility changes into cold paths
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
        int offset = 0;
        if (old->kind == 1 && old->reg && old->reg->kind == 1)
            offset = old->reg->bitOffset / 8;
        SzoRetypeLeaf(src, old->type, offset);
    }

    if (tls_ec38) {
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
