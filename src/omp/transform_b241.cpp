// OpenMP lowering (omp.obj): the driver. Outlines the parallel regions of a function, then lowers its other constructs.
#include "lowering_b241.h"

void OtlPrepareOutlinePass(tagFUNC *);
int OtlEnqueueOutlinedFuncs(tagFUNC *, unsigned char);
void OtlFinish();
Tuple *OmpDoLoop(Tuple *);
Tuple *OmpDoSections(Tuple *);
Tuple *OmpDoCritical(Tuple *);
Tuple *OmpDoAtomic(Tuple *);
Tuple *OmpDoReduction(Tuple *);
Tuple *OmpDoSingle(Tuple *);
Tuple *OmpDoBarrier(Tuple *);
Tuple *OmpDoMaster(Tuple *);
Tuple *OmpDoOrdered(Tuple *);
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
struct tagCALLGRAPHNODE;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes; // CGnodes: there is a call graph
extern __declspec(thread) void *tls_11568; // the outlined functions
extern __declspec(thread) int tls_dd00;
extern __declspec(thread) int tls_dd30;

// @ 0x101da850 forced frame align pad
int OmpTransform(tagFUNC *func)
{
    tls_11568 = 0;
    OtlPrepareOutlinePass(func);
    int lower = 0;
    int result = 0;
    if (func->hasParallel) {
        Tuple *end = func->blocks->last->last;
        Tuple *next;
        for (Tuple *t = func->blocks->first->first->next; t != end; t = next) {
            next = t->next;
            if (t->kind == KindIntrinsic) {
                switch (IntrinsicOf(t)) {
                case 0x5fd:
                    next = OmpDoParallel(func, t);
                    break;
                case 0x5fe: case 0x5ff: case 0x600: case 0x601: case 0x602:
                case 0x604: case 0x605: case 0x606: case 0x607:
                    lower = 1;
                    break;
                }
            } else if (t->kind == KindPragma) {
                switch (t->opcode) {
                case 0x5a9: case 0x5aa: case 0x5ab: case 0x5ac: case 0x5ad: case 0x5af:
                    lower = 1;
                    break;
                }
            }
        }
        result = OtlEnqueueOutlinedFuncs(func, CGnodes.value && !tls_dd00);
    } else {
        lower = 1;
    }
    if (lower) {
        Tuple *end = func->blocks->last->last;
        Tuple *next;
        for (Tuple *t = func->blocks->first->first->next; t != end; t = next) {
            next = t->next;
            if (t->kind == KindIntrinsic) {
                switch (IntrinsicOf(t)) {
                case 0x5fe: next = OmpDoLoop(t); break;
                case 0x5ff: next = OmpDoSections(t); break;
                case 0x600: next = OmpDoCritical(t); break;
                case 0x601: next = OmpDoAtomic(t); break;
                case 0x602: next = OmpDoFlush(t); break;
                case 0x604: next = OmpDoReduction(t); break;
                }
            } else if (t->kind == KindPragma) {
                switch (t->opcode) {
                case 0x5aa: next = OmpDoSingle(t); break;
                case 0x5ab: next = OmpDoBarrier(t); break;
                case 0x5ac: next = OmpDoMaster(t); break;
                case 0x5ad: next = OmpDoOrdered(t); break;
                }
            }
        }
    }
    OtlFinish();
    if (!tls_dd30)
        freemem(PoolOutline);
    return result;
}
