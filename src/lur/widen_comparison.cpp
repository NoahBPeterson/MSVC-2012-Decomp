// LurWidenComparison (lur.obj): the sources of a comparison made as wide as the induction variable: every source
// that is not a constant is replaced by the induction variable found for it (or added to the hash and made with a
// new assignment of opcode 0x514 after the loop's insertion point), and the constants are fixed up for the type.
// The type is the global at 0x103e7fc4; the line worked on is noted for the thread, and the bits of the induction
// variables in use get the variable's bit.
#include "tuple.h"
#include "context.h"
struct tagBV;
enum SR_Action { SR_None = 0 };


struct tagBLOCK {
    unsigned char pad_0[8];
    tagBLOCK *inner;                // 0x08: the block inside a nested loop
};


struct tagLOOP {
    unsigned char pad_0[0x10];
    tagBLOCK *field_10;             // 0x10: where the new assignment goes after
    unsigned char pad_14[0x4c - 0x14];
    unsigned char field_4c;         // 0x4c: bit 1: the sources are two loops further in
};

extern TupleType g_103e7fc4;

Tuple *__fastcall LurFindInIvHash(Tuple *t, tagBLOCK *block, int action, SR_Action sr);
Tuple *__fastcall LurAddToIvHash(Tuple *t, TupleType type, int action, SR_Action sr);
Tuple *__fastcall LurFindIvWidenInsertionPoint(tagBLOCK *block);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);

// @ 0x1019b800 forced 0,1,2,3,4,6,8,9,10,5,7
int __fastcall LurWidenComparison(tagLOOP *loop, Tuple *t)
{
    TupleType type = g_103e7fc4;
    t->type = type;
    tagBLOCK *b = loop->field_10;
    if (loop->field_4c & 2)
        b = b->inner->inner;
    for (Tuple *s = t->src; s; s = s->next) {
        ((unsigned &)tlsContext.line) = t->line;
        if (s->kind == 7) {
            s->value = Tuple::FixIval(s->value, type);
        } else {
            Tuple *x = s->iv;
            Tuple *iv = LurFindInIvHash(x, b, 1, SR_None);
            if (!iv) {
                iv = LurAddToIvHash(x, type, 0, SR_None);
                Tuple *where = LurFindIvWidenInsertionPoint(b);
                Tuple *u = Tuple::MakeUnary(0x514, type, iv, x, Tuple::InsertAfter, where);    // iv = (0x514) x, after the insertion point
                u->widenBlock = loop->field_10;
                u->src->iv = x;
                u->src->ssaBits &= ~3;
                iv->iv = u;
                SbvSetBit(tlsContext.tls_f2dc, iv->ssaBits >> 2);
            }
            s = Tuple::ReplaceSrc(t, s, iv);
            s->ssaBits &= ~3;
            s->iv = iv;
        }
        s->type = type;
    }
    return 1;
}
