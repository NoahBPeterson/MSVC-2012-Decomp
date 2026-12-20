// Drops parameter symbols that are not needed from the dst chain of every 0x577 tuple; a tuple left with no
// src and no dst is removed.
#include "tuple.h"

struct tagFUNC;
struct tagSYM;

struct CpaBlock { char pad_00[0x1c]; Tuple *head; };            // head: the sentinel the list starts at
struct CpaLists { char pad_00[0x20]; Tuple *end; };
struct CpaGraph { CpaBlock *first; CpaLists *lists; };           // the object func->field_8 points at
struct CpaSymInfo { char pad_00[0x20]; unsigned flags; };       // 0x20: symbol flags, 0x100 keeps it
struct CpaSymType { char pad_00[4]; CpaSymInfo *info; unsigned char kind; };  // kind 5: has an info record
struct CpaSym { char pad_00[0xc]; CpaSymType *type; };

struct tagFUNC {
    char pad_00[8];
    CpaGraph *graph;
};

// @ 0x101975c0 layout
void __fastcall MscCleanupParameterAppearances(tagFUNC *func)
{
    Tuple *end = func->graph->lists->end;
    Tuple *t = func->graph->first->head->next;
    while (t != end) {
        Tuple *next = t->next;
        if (t->opcode == 0x577 && !t->src) {
            Tuple *leaf = t->dst;
            while (leaf) {
                Tuple *nextLeaf = leaf->next;
                CpaSym *s = (leaf->kind != 0 && leaf->kind <= 3) ? (CpaSym *)leaf->sym : 0;
                if (s && s->type->kind == 5 && !(s->type->info->flags & 0x100))
                    Tuple::RemoveDst(t, leaf);
                leaf = nextLeaf;
            }
            if (!t->dst && !t->src)
                Tuple::Remove(t, (int)leaf);  // leaf is null here; the original reuses it as the 0 (edx)
        }
        t = next;
    }
}
