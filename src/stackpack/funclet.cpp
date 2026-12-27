// Allocate stack locals for handler funclets represented by either
// the exception list or the flow graph.
#include "context.h"
struct tagFUNC;
struct Handler {
    char pad_0[4];
    int kind;
    char pad_8[0x40];
    tagFUNC *func;
};
struct HandlerList {
    Handler *handler;
    HandlerList *next;
};
struct FuncletInfo {
    char pad_0[0x34];
    tagFUNC *func;
};
struct Funclet {
    char pad_0[4];
    FuncletInfo *info;
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    char pad_c[0x30];
    Funclet *funclet;
};
struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *first;
};
struct tagFLOWGRAPH {
    tagBLOCK *first;
};
struct tagFUNC {
    char pad_0[8];
    tagFLOWGRAPH *graph;
    char pad_c[0x24];
    HandlerList *handlers;
};
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

class StackPack {
    void EhFuncletStackAlloc(tagFUNC *);
    void StkAllocateLocals(tagFUNC *, int);
};

// @ 0x1017c750 forced 0,12,20,13,14,17,18,19,21,15,16,1/2,3,4,5,6,7,8,9,10,11; conv ?StkAllocateLocals@StackPack@@AAEXPAUtagFUNC@@H@Z dead=0
void StackPack::EhFuncletStackAlloc(tagFUNC *func)
{
    if (tlsContext.managed) {
        for (Tuple *t = func->graph->first->first; t; t = t->next) {
            if (t->opcode == 0x579) {
                tagFUNC *handler = t->funclet->info->func;
                if (handler)
                    StkAllocateLocals(handler, tlsContext.optimizing && !FWvmSafe.value);
            }
        }
    } else {
        for (HandlerList *p = func->handlers; p; p = p->next)
            if (p->handler->kind == 7)
                StkAllocateLocals(p->handler->func, tlsContext.optimizing && !FWvmSafe.value);
    }
}
