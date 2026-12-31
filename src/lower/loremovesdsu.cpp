// Drops the single definition links of the symbols among the sources of an instruction that is being lowered.
#include "tuple.h"
#include "accessors.h"
CHECKED_READ(def)
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
struct tagSYMLINK {
    int field_0;
    int field_4;
    int field_8;
    void *field_c;
    int field_10;
};
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    union { tagSYMLINK *owner; tagSYM *first; };
    tagSYM *next;
    int field_14;
    Tuple *def;
    int field_1c;
    int number;
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
    int field_38;
    Tuple *last;
};
// Whether the leaf's kind is one of the kinds in the mask.
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
extern TupleType g_103fa6fc;
struct Base {
    int field_0[4];
    int field_10;
};
int LoTrulySmallMB(Tuple *);
void SymSetSyDef(tagSYM *, Tuple *);
// @ 0x10152db0 forced 0,1,2,17,18,19,3,4,5,6,8,9,10,11,14~,12,16,13,15/7
void LoRemoveSDSU(Tuple *t)
{
    for (Tuple *leaf = t->src; leaf; leaf = leaf->next) {
        unsigned char kind = leaf->kind;
        if (!In(kind, 6))
            continue;
        tagSYM *sym = leaf->sym;
        if (!sym->def || leaf->type.bits == g_103fa6fc.bits)
            continue;
        unsigned base = leaf->type.bits >> 12 & 0x1f;
        if ((base == 6 || base == 7) && !LoTrulySmallMB(leaf))
            continue;
        Tuple *def = Read_def(sym);
        if (def->opcode == 0x50d || def->opcode == 0x524)
            continue;
        if (kind == 1 && leaf->reg && leaf->reg->kind != 1) {
            Tuple::FindDstSym(def, sym)->reg = 0;
            leaf->reg = 0;
        }
        if (((Base *)sym->owner)->field_10)
            SymSetSyDef(sym, 0);
        else
            sym->def = 0;
    }
}
