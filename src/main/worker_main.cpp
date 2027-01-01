// What a worker thread does: takes functions off the queue and compiles them until there are none left.
// build: /GS
#include "workers.h"
#include "context.h"
#include "fesymbol.h"

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
struct tagFUNC;
#pragma pack(push, 1)
// What the symbol's owner pointer leads to: the module is at offset 4.
struct Owner { int field_0; void *module; };
struct Attributes { char field_0[0xe8]; unsigned flags; };
struct FunctionInfo { Attributes *attributes; };
#pragma pack(pop)
template<class T> class WorkQueueBase {
public:
    T Dequeue();
    void MarkWorkCompleted(T);
};
class WorkQueue : public WorkQueueBase<tagSYMBOL *> {};
class MTDependencyGraph { public: void MarkCompleted(tagSYMBOL *); };
extern AccessControlled<WorkQueue *, ValidateNoWorkerWrite> g_WorkQueue;
extern AccessControlled<MTDependencyGraph *, ValidateNoWorkerWrite> g_MTDependencyGraph;
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;

struct MEMALLO {
    char field_0[0x6e4];
    int isWorker;
    char field_6e8[0xdcbc - 0x6e8];
    void *module;
    char field_dcc0[0xdd1c - 0xdcc0];
    tagSYMBOL *function;
    static void RegisterAllocator(MEMALLO *, unsigned long);
};

void AllocateContext();
void ResetContext();
void FreeContext();
void LiThreadEnd();
int InDPStubProcessing();
void SkipCodeGenForNonCPUFunc(tagSYMBOL *);
tagFUNC *ReadFunction(tagSYMBOL *);
void ProcessFunction(tagFUNC *);
void EmitFunction(tagFUNC *);
tagFUNC *ReadDPCInvocation(tagSYMBOL *);
void ProcessDPCInvocation(tagFUNC *);
void EmitDPCInvocation(tagFUNC *);
void LtcgUpdateStatus();
void endproc();

// @ 0x10093d80 forced 0,1,3,6,8,9,10,12,14,15,11,2,19,17,18,7/4,5,13,16
void WorkerThreadMain(ThreadPool::Thread *thread)
{
    unsigned index = thread->index;
    AllocateContext();
    __try {
        CContext *base = &tlsContext;
        __assume(base != 0);            // keeps the address a value of its own
        MEMALLO *state = (MEMALLO *)base;
        state->isWorker = 1;
        MEMALLO::RegisterAllocator(&((MEMALLO &)*tlsContext.pools), index);
        for (;;) {
            ResetContext();
            tagSYMBOL *sym = g_WorkQueue.value->Dequeue();
            if (!sym)
                break;
            state->function = sym;
            state->module = ((Owner *)sym->mod)->module;
            if (InDPStubProcessing()) {
                if (tagFUNC *func = ReadDPCInvocation(sym)) {
                    ProcessDPCInvocation(func);
                    EmitDPCInvocation(func);
                    if (Ltcg.value)
                        LtcgUpdateStatus();
                }
            } else if (sym->flags_5c & 0x10000000) {
                SkipCodeGenForNonCPUFunc(sym);
            } else if (tagFUNC *func = ReadFunction(sym)) {
                ProcessFunction(func);
                EmitFunction(func);
                if (Ltcg.value)
                    LtcgUpdateStatus();
            }
            endproc();
            if (!sym->info_b2 || !(((FunctionInfo *)sym->info_b2)->attributes->flags & 0x400000))
                sym->flags_5c |= 2;
            g_MTDependencyGraph.value->MarkCompleted(sym);
            g_WorkQueue.value->MarkWorkCompleted(sym);
        }
    } __finally {
        LiThreadEnd();
        FreeContext();
    }
}
