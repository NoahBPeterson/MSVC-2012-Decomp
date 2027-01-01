// Warns about paths that end a function without a return value.
#include "fesymbol.h"
#include "func.h"
#include "block.h"
#include "tuple.h"
#include "bitvector.h"
#include "context.h"
struct tagSYM;
struct tagPROBEINFO;
struct tagMOD;
struct initil;
#pragma pack(push, 1)
#pragma pack(pop)
struct tagNATURALLOOP;
struct tagMOD { char field_0[0x388]; unsigned char flags_388; };
struct tagARC { int field_0; tagARC *next; tagBLOCK *block; char field_c[4]; unsigned flags; };
enum tagMEMPOOL;
tagBV *BvAllocPbv(tagMEMPOOL);
tagBV *FbvInit(tagBV *, tagMEMPOOL, unsigned long);
int WrnMarkReturnBlocks(tagFUNC *, tagBV *);
void WrnReturnEmitWarning(tagFUNC *, int);
void WrnInjectReturn0(tagFUNC *, tagBLOCK *, int, tagBV *);
tagSYM *EntryHasReturnUDT(Tuple *);
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Wrn4715;
// @ 0x10070cc0 forced 0,1,2,4,5,22,23,6,10,12,13,11,14,16,19,20,17,21,15,18/3,7,8,9
void WrnReturn(tagFUNC *func)
{
    if ((func->flags_e8 & 1) || !(func->graph->last->flags & 1))
        return;
    tagBV *visited = FbvInit(BvAllocPbv((tagMEMPOOL)9), (tagMEMPOOL)9, ((unsigned long &)tlsContext.blockCount));
    int returns = WrnMarkReturnBlocks(func, visited);
    tagBLOCK *last = func->graph->last;
    unsigned ends = last->flags & 0x11;
    __assume(ends <= 0x11);
    if ((unsigned char)ends == 0x11)
        WrnReturnEmitWarning(func, 0x2cd);
    if (returns && (last->flags & 0x1000))
        return;
    if (tlsContext.tls_dd34) {
        if ((last->flags & 1) && !tlsContext.managed)
            WrnInjectReturn0(func, last, returns, visited);
        return;
    }
    unsigned kind = func->symbol->bits & 0x1f;
    __assume(kind <= 0x1f);
    if ((unsigned char)kind == 7 || tlsContext.defaultInt) {
        if (!tlsContext.managed || !EntryHasReturnUDT(Tuple::FindNext(func->graph->first->marker, 0x17)))
            return;
    }
    if (!Wrn4715.value && returns)
        return;
    for (tagARC *pred = last->preds; pred; pred = pred->next) {
        if (!(pred->flags & 0x40)) {
            WrnReturnEmitWarning(func, returns ? 0x2cb : 0x2cc);
            return;
        }
    }
}
