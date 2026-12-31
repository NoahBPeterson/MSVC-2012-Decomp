// Whether the tree that defines a leaf gives the same value on every trip of the loop.
#include "tuple.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
struct tagBLOCK;
struct tagLOOP;
struct tagSYMLINK { char field_0[0x10]; int field_10; };
struct tagSYM {
    char field_0[8];
    unsigned char kind;
    unsigned char bits9;
    unsigned char bitsA;
    unsigned char field_b;
    tagSYMLINK *owner;
    char field_10[8];
    Tuple *def;
    char field_1c[4];
    int number;
    char field_24[0x16];
    unsigned short flags;
    char field_3c[8];
    unsigned char bits44;
};
struct tagTUPLIST { Tuple *instr; char field_4[0x10]; tagTUPLIST *next; };
struct LURINFO {
    char field_0[0x10];
    int peeled;
    int unrolled;
    char field_18[0x20];
    Tuple *first;
    int field_3c;
    Tuple *limit;
    Tuple *step;
    Tuple *induction;
    Tuple *increment;
    char field_50[0xc];
    tagTUPLIST *modified;
};
struct tagBLOCK {
    tagBLOCK *next;
    char field_4[0x18];
    Tuple *first;
    Tuple *last;
    char field_24[0x88];
    tagLOOP *loop;
};
struct tagLOOP {
    tagLOOP *next;
    tagLOOP *inner;
    tagLOOP *outer;
    char field_c[8];
    tagBLOCK *head;
    tagBLOCK *tail;
    char field_1c[0x24];
    LURINFO *lur;
    tagTUPLIST *ivs;
    char field_48[4];
    int flags;
};

int LurInvariantLeaf(tagLOOP *, Tuple *, Tuple *, int);
// @ 0x100871f0 forced 0,1,2,15,3,4,5,6,7,8,9,10,12,13,17,18,14,16,11; conv ?LurInvariantLeaf@@YIHPAUtagLOOP@@PAVTuple@@1H@Z dead=3
int LurInvariantTree(tagLOOP *loop, Tuple *t, int strict)
{
    Tuple *def = t->sym->def;
    if (def->dst->next || Tuple::QuerySideEffectHelper(def, 1))
        return 0;
    for (Tuple *leaf = def->src; leaf; leaf = leaf->next) {
        unsigned char kind = leaf->kind;
        int bit = 1 << kind;
        if ((bit & 0x60 || kind == 2) && leaf->props & 0x2100)
            return 0;
        if (bit & 6 && leaf->sym->def) {
            if (!LurInvariantTree(loop, leaf, strict))
                return 0;
        } else if (!(bit & 0x180)) {
            if (strict && kind == 6)
                return 0;
            if (!LurInvariantLeaf(loop, leaf, 0, 0))
                return 0;
        }
    }
    return 1;
}
