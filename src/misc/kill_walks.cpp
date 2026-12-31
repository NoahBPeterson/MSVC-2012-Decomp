#include "symbol.h"
#include "tuple.h"
struct tagSYMBOL { char field_0[0x20]; unsigned flags; };
struct tagBLOCK {
    tagBLOCK *next;
    char field_4[0x18];
    Tuple *first, *last;
    char field_24[0x88];
    void *loop;
};
struct Graph { tagBLOCK *first, *last; };
struct tagFUNC {
    char field_0[8];
    Graph *graph;
    char field_c[0xd8];
    unsigned flags;
};

// @ 0x100822e0 forced 0,20,1,2,3,4,5,8,9,17,18,19,10,11,14,15,12,13,16,6,7; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1
void MscRemoveAcyclicScopeEntryKills(tagFUNC *func)
{
    if (!(func->flags & 0x80000000))
        return;
    func->flags &= 0x7fffffff;
    for (tagBLOCK *block = func->graph->first; block; block = block->next) {
        if (!block->loop) {
            Tuple *end = block->last;
            for (Tuple *t = block->first->next; t != end; ) {
                Tuple *next = t->next;
                if (t->opcode == 0x577 && (t->field_3c & 1))
                    Tuple::Remove(t, 0);
                t = next;
            }
        } else if (!(func->flags & 0x80000000)) {
            for (Tuple *t = block->first->next; t != block->last; t = t->next) {
                if (t->opcode == 0x577 && (t->field_3c & 1)) {
                    func->flags |= 0x80000000;
                    break;
                }
            }
        }
    }
}

// @ 0x101975c0 forced 0,1,2,18,19,20,3,4,5,6,7,9,10,11,13,14,15,16,17,12,8; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1
void MscCleanupParameterAppearances(tagFUNC *func)
{
    Tuple *end = func->graph->last->last;
    for (Tuple *t = func->graph->first->first->next; t != end; ) {
        Tuple *next = t->next;
        if (t->opcode == 0x577 && !t->src) {
            for (Tuple *dst = t->dst; dst; ) {
                Tuple *following = dst->next;
                tagSYM *sym = dst->kind && dst->kind <= 3 ? dst->sym : 0;
                if (sym && sym->base->kind == 5 && !(sym->base->symbol->flags & 0x100))
                    Tuple::RemoveDst(t, dst);
                dst = following;
            }
            if (!t->dst && !t->src)
                Tuple::Remove(t, 0);
        }
        t = next;
    }
}
