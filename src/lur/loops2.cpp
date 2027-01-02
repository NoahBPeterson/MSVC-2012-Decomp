#include "lur.h"

// @ 0x101d1f20 exact
int __fastcall LurBlockDominatesAllExits(tagBLOCK *block, tagLOOP *loop)
{
    tagBLOCKLIST *e = loop->exits;
    if (e) {
        unsigned long bit = block->number;
        while (e) {
            tagBLOCK *b = e->block;
            if (!FbvTestBit((tagBV *)*(char **)((char *)b + 0x9c), bit))
                return 0;
            e = e->next;
        }
    }
    return 1;
}

// @ 0x101d2530 forced frame align pad
Tuple *__fastcall LurExitLabel(tagBLOCK *block)
{
    Tuple *next = *(Tuple **)((char *)block->first + 4);
    if (next->kind == KIND_LABEL)
        return next;
    tagSYMBOL *sym = newlabel();
    Tuple *label = Tuple::MakeLabel(sym);
    label->field_28 = (int)block;
    Tuple::InsertAfter(block->first, label);
    return label;
}

// @ 0x101d2570 exact
Tuple *__fastcall LurFindInsertionPoint(tagLOOP *loop)
{
    tagBLOCK *header = loop->header;
    int n = 0;
    Tuple *b = *(Tuple **)((char *)header + 8);
    while (b) {
        b = b->next;
        ++n;
    }
    if (n > 2)
        return 0;
    Tuple *p = Tuple::FindNextInstrBB((Tuple *)*(char **)((char *)header + 0x1c));
    while (p) {
        if (p->opcode != 0x529 || p->kind == KIND_BLOCK)
            return p;
        p = p->next;
    }
    return p;
}
