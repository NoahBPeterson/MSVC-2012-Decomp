#include "context.h"
class Tuple {
public:
    int field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    int field_10[3];
    unsigned operandFlags;
    int field_20[5];
    Tuple *dst;
    static int HasVolatileDst(Tuple *);
    static int HasVolatileSrc(Tuple *);
    static void AddVolatilePAS(Tuple *, int, Tuple *(*)(Tuple *, unsigned));
    static void RemoveVolatilePASes(Tuple *, int);
    static Tuple *AppendDstSymSet(Tuple *, unsigned);
    static Tuple *AppendSrcSymSet(Tuple *, unsigned);
    static Tuple *Volatilize(Tuple *, int);
    static Tuple *UseLeaf(Tuple *);
    static void AppendSrcMemRefRegs(Tuple *, Tuple *);
    static void UnlinkMemRefRegs(Tuple *, Tuple *);
    static Tuple *ReplaceAndUnlinkDst(Tuple *, Tuple *, Tuple *);
};
void GCSetPtrRefTuple(Tuple *);

// @ 0x10099400 forced 0,5,6,8,10,11,12,7,9,1,2,3,4
Tuple *Tuple::Volatilize(Tuple *t, int mode)
{
    if (!tlsContext.tls_dd44) {
        if (t->opcode == 0x510)
            t->opcode = 0x511;
        else if (t->opcode == 0x525)
            t->opcode = 0x527;
    }
    if (((int &)tlsContext.aliasSym)) {
        if (HasVolatileDst(t)) {
            AddVolatilePAS(t, mode, AppendDstSymSet);
            AddVolatilePAS(t, mode, AppendSrcSymSet);
        } else {
            if (HasVolatileSrc(t))
                AddVolatilePAS(t, mode, AppendDstSymSet);
            else
                RemoveVolatilePASes(t, 0);
            RemoveVolatilePASes(t, 1);
        }
    }
    return t;
}

static __forceinline unsigned MemRefMask(Tuple *p)
{
    unsigned mask = (1u << p->kind) & 0x60;
    __assume(mask <= 0x60);
    return mask;
}

// @ 0x100a6360 forced 0,1,3,5,6,7,8,10,11,14,9,12,13,2,4
Tuple *Tuple::ReplaceAndUnlinkDst(Tuple *t, Tuple *old, Tuple *replacement)
{
    Tuple *leaf = UseLeaf(replacement);
    leaf->next = old->next;
    old->next = leaf;
    Tuple *prev = 0;
    for (Tuple *p = t->dst; p && p != old; p = p->next)
        prev = p;
    if (prev)
        prev->next = leaf;
    else
        t->dst = leaf;
    old->next = 0;
    unsigned char kind = old->kind;
    unsigned mask = (1u << kind) & 0xffe;
    __assume(mask <= 0xffe);
    if (mask)
        old->operandFlags &= ~0x40;
    __assume(kind <= 0xff);
    // Signed promotion on the second kind test keeps the two shifts separate.
    unsigned memory = (1u << (signed char)kind) & 0x60;
    __assume(memory <= 0x60);
    if (memory)
        UnlinkMemRefRegs(t, old);
    if (MemRefMask(leaf) && !(leaf->operandFlags & 0x8000))
        AppendSrcMemRefRegs(t, leaf);
    GCSetPtrRefTuple(t);
    return leaf;
}
