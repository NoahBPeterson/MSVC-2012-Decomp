// Checking the references and definitions recorded for a symbol.
#include "context.h"
struct tagSYM;
struct tagDAGNODE;

struct tagDAGSYMLIST {
    tagSYM *sym;                         // 0
    tagDAGNODE *node;                    // 4
    tagDAGSYMLIST *next;                 // 8
};

class Tuple;

int __fastcall ItfSymsPartialInterf(tagSYM *a, tagSYM *b);
struct tagDAGEDGE;
tagDAGEDGE *__fastcall DagMakeOrUpdateDep(tagDAGNODE *on, tagDAGNODE *node, unsigned mode);

void __fastcall DagChkSymRefs(tagSYM *sym, tagDAGNODE *node, unsigned mode, Tuple *tuple);

// Interfere every node that references `sym` with `node`.
// @ 0x100e4e80 forced 0,4,1,3,5,2; frame align pad
void __fastcall DagChkSymRefs(tagSYM *sym, tagDAGNODE *node, unsigned mode, Tuple *tuple)
{
    tagDAGSYMLIST *e = tlsContext.references;
    while (e) {
        if (ItfSymsPartialInterf(e->sym, sym))
            DagMakeOrUpdateDep(e->node, node, mode);
        e = e->next;
    }
}
