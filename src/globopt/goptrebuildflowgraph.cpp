// Builds the flow graph and loops again and enters the assignments in the hash table when asked to.
#include "tuple.h"
#include "context.h"
enum tagMEMPOOL { POOL_NONE };
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
struct tagBLOCK { tagBLOCK *next; char field_4[0x14]; unsigned flags; Tuple *first; Tuple *last; };
struct BlockList { tagBLOCK *head; tagBLOCK *tail; };
struct tagFUNC { char field_0[8]; BlockList *blocks; char field_c[0x3c]; int firstLine; };

void freemem(tagMEMPOOL);
void FgBuildFlowGraph(tagFUNC *, int);
void FgLoopRecog(tagFUNC *, int);
int PogoFgAnnotateFlowGraph(tagFUNC *);
tagSYM *HshEnterAssign(Tuple *, unsigned char);
void HshCompareAssertion(Tuple *);
// @ 0x10164e90 forced 0,2,4,12,5,11,6,8,10,7,9/1,3; conv ?FgBuildFlowGraph@@YIXPAUtagFUNC@@H@Z dead=1
void GoptRebuildFlowGraph(tagFUNC *func, unsigned char rehash)
{
    freemem((tagMEMPOOL)9);
    if (tlsContext.profileMode == 2)
        tlsContext.rebuilding = 1;
    FgBuildFlowGraph(func, 0);
    FgLoopRecog(func, 0);
    if (tlsContext.profileMode == 2) {
        tlsContext.rebuilding = 0;
        PogoFgAnnotateFlowGraph(func);
    }
    if (rehash)
        for (Tuple *t = func->blocks->head->first; t; t = t->next) {
            if (t->opcode == 0x510)
                HshEnterAssign(t, 0);
            else if (t->opcode == 0x53d)
                HshCompareAssertion(t);
        }
    tlsContext.rebuildGraph = 0;
}
