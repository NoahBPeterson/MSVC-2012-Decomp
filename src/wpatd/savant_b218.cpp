// Whole-program analysis of tuple lists (wpatd.obj).
#include "tuple.h"

struct tagSYMBOL {
    char field_0[0x36];
    unsigned char flags36;                          // 0x36
};

struct tagSYM {
    TupleType type;                                 // 0x00
    tagSYMBOL *symbol;                              // 0x04
    unsigned char kind;                             // 0x08
    char field_9[3];
    tagSYM *base;                                   // 0x0c
    tagSYM *next;                                   // 0x10
    int field_14;                                   // 0x14
    int field_18;                                   // 0x18
    int field_1c;                                   // 0x1c
    unsigned field_20;                              // 0x20
    int field_24;                                   // 0x24
    int field_28;                                   // 0x28
    char field_2c[0x14];
    void *field_40;                                 // 0x40
};

struct tagBESYMLIST {
    tagBESYMLIST *next;
    tagSYM *sym;
};

struct tagFUNC {
    char field_0[0x3c];
    Tuple *field_3c;                                // 0x3c
    char field_40[0xe4 - 0x40];
    unsigned field_e4;                              // 0xe4
};

char *getmem(unsigned pool, unsigned size);
int WpaSymIsSafe(tagSYM *sym);
int WpaSymIsGlobal(tagSYM *sym);
int WpaSymIsUnaliasedScalar(tagSYM *sym);
void WpaSetSymNoRestrict(tagSYM *sym);
void WpaTDMakeAsmConserv(Tuple *p);
Tuple *EhFuncletTuples(Tuple *t);
int WpaSymIsListMember(tagBESYMLIST *list, tagSYM *sym);

static inline tagBESYMLIST *WpaAddSymToList(tagBESYMLIST *list, tagSYM *sym, int pool)
{
    tagBESYMLIST *item = (tagBESYMLIST *)getmem(pool, sizeof(tagBESYMLIST));
    item->next = list;
    item->sym = sym;
    return item;
}

static inline int WpaListContains(tagBESYMLIST *list, tagSYM *sym)
{
    for (; list; list = list->next)
        if (list->sym == sym)
            return 1;
    return 0;
}

// ---- ptinl.obj: PtInlProcessInlBlockForBenefit ----

struct tagBV;

struct InlFlagged {
    char field_0[0x18];
    unsigned field_18;                              // 0x18
};

struct InlBlockNode {
    char field_0[4];
    InlBlockNode *next;                             // 0x04
    InlFlagged *field_8;                            // 0x08
};

struct tagBLOCK {
    char field_0[8];
    InlBlockNode *field_8;                          // 0x08
    char field_c[0xc];
    unsigned field_18;                              // 0x18
    Tuple *marker;                                  // 0x1c
    Tuple *last;                                    // 0x20
};

int __fastcall InlParamBasedSrc(Tuple *leaf, Tuple *t, tagSYM **sym, int *out);
int __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
int __fastcall PtInlIsConstantExpr(Tuple *t);
int __fastcall GetParameterNumberFromSym(Tuple *t, tagSYM *sym);

// @ 0x10180fb0 open 89% frame: the original aligns the frame (and esp,-8) and addresses its locals from esp; layout: the block order differs
void __fastcall PtInlProcessInlBlockForBenefit(tagBLOCK *block, tagBV *bv1, tagBV *bv2, Tuple *tuple, int *const counts)
{
    block->field_18 |= 4;
    for (InlBlockNode *node = block->field_8; node; node = node->next) {
        InlFlagged *f = node->field_8;
        if ((f->field_18 & 1) && !(f->field_18 & 4))
            PtInlProcessInlBlockForBenefit((tagBLOCK *)f, bv1, bv2, tuple, counts);
    }
    for (Tuple *t = block->marker->next; t != block->last; t = t->next) {
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        int state = 0;
        for (Tuple *leaf = t->src; leaf; leaf = leaf->next) {
            unsigned char kind = leaf->kind;
            if (kind == 3) {
                tagSYM *sym = leaf->sym;
                if (sym->kind == 4 || sym->kind == 3 || sym->kind == 5 || sym->kind == 6)
                    SbvSetBit(bv2, sym->base->field_20);
                continue;
            }
            for (;;) {
                if (t->opcode == 0x53d)
                    break;
                if (t->get_opcode() == 0x50d)
                    break;
                if (t->get_opcode() == 0x524)
                    break;
                if (((1 << kind) & 0x180) || ((2 << kind) & 0x18) || ((3 << kind) & 6))
                    break;
                if (state != 0 && !(leaf->operandFlags & 0x80)) {
                    state = -1;
                    break;
                }
                tagSYM *sym;
                int out;
                if (!InlParamBasedSrc(leaf, t, &sym, &out)) {
                    state = -1;
                    break;
                }
                if (SbvTestBit((tagBV *)sym->field_40, sym->field_20)) {
                    state = -1;
                    break;
                }
                int param = GetParameterNumberFromSym(tuple, sym);
                if (state == 0)
                    state = param;
                else
                    counts[param - 1]++;
                break;
            }
        }
        if (state != 0 && state != -1)
            counts[state - 1]++;
        for (Tuple *dst = t->dst; dst; dst = dst->next) {
            if (dst->kind != 2)
                continue;
            tagSYM *sym = dst->sym;
            unsigned char kind = sym->kind;
            if (kind != 4 && kind != 3 && kind != 5 && kind != 6)
                continue;
            if (sym->field_18 || PtInlIsConstantExpr(t))
                continue;
            if (sym->type.BaseType() == 6 || sym->type.BaseType() == 7) {
                SbvSetBit(bv2, sym->base->field_20);
                continue;
            }
            for (tagSYM *b = sym->base; b; b = b->next) {
                if (sym->field_28 > b->field_28)
                    continue;
                if (sym->field_24 + sym->field_28 < b->field_24 + b->field_28)
                    continue;
                SbvSetBit(bv1, b->field_20);
            }
        }
    }
}
