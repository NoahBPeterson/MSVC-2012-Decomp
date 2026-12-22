#include "tuple.h"
struct tagSYMBOL {
    char field_0[0x36];
    unsigned char flags;
    char field_37[9];
    unsigned char field_40;
};
struct tagSYMLIST { tagSYMLIST *next; tagSYMBOL *symbol; };
struct LocalBlock {
    int field_0;
    tagSYMLIST *symbols;
    LocalBlock *parent, *next;
};
struct tagBLOCK { char field_0[0x1c]; Tuple *first; };
struct Graph { tagBLOCK *entry; };
struct tagFUNC {
    int field_0[2];
    Graph *graph;
    char field_c[0x1c];
    LocalBlock *locals;
};
int InDPStubProcessing();
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
static __forceinline unsigned char BlockFlag(Tuple *t)
{
    unsigned char flag = (unsigned char)t->field_24;
    _ReadWriteBarrier(); // Preserve the byte load and separate test.
    return flag;
}
void db_to_be_emitted(tagSYMLIST **, tagSYMBOL *);

// @ 0x10188320 open 95% layout: counts entry=1000 bi@1.0=0:0:0 fill and speed off restore the top-tested tuple walk, but the symbol loop shares the cursor reload with the empty case.
void RdrSetLocBlk(tagFUNC *func)
{
    LocalBlock *cursor = func->locals->next;
    Tuple *t = func->graph->entry->first;
    LocalBlock *current = 0;
    for (;; t = t->next) {
        if (!t)
            break;
        switch (t->opcode) {
        case 0x598:
            if (!BlockFlag(t)) {
                cursor = cursor->next;
                t->field_2c = (int)cursor;
                cursor->parent = current;
                current = cursor;
            }
            break;
        case 0x599:
            if (!BlockFlag(t)) {
                t->field_2c = (int)current;
                current = current->parent;
            } else if (InDPStubProcessing()) {
                tagSYMLIST *p = (tagSYMLIST *)t->field_28;
                if (!p)
                    break;
                _ReadWriteBarrier(); // Keep the empty-list check outside the loop.
                do {
                    tagSYMBOL *s = p->symbol;
                    if (!(s->flags & 8) && (s->field_40 & 1))
                        db_to_be_emitted(&current->symbols, s);
                    p = p->next;
                } while (p);
            }
        }
    }
}
