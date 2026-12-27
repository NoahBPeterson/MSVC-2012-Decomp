// The old allocator's pass over a function's tuples.
#include "regasg.h"
#include "tuple.h"
#include "context.h"

extern "C" void *__cdecl memset(void *, int, unsigned);
void __fastcall RegBuildConflict(tagFUNC *);
void __fastcall RegBuildGlobalConflict(tagFUNC *);
void __fastcall RegAssignSrcs(Tuple *);
void __fastcall RegAssignDsts(Tuple *);
void __fastcall RegResetRegMap(Tuple *);
struct tagBV;
enum tagMEMPOOL { MEMPOOL_DEFAULT = 9 };
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall freemem(tagMEMPOOL pool);

// ?FWvmSafe@@3V?$AccessControlled@HVValidateNoWorkerWrite@@@@A at 0x103f99a4.
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

// @ 0x101e3d40 exact
void __fastcall RegSimpleAssignBody(tagFUNC *func)
{
    memset(tlsContext.regmap, 0, 0x580);
    void **sbv = ((void **)&tlsContext.conflicts[1]);
    for (int i = 0x15f; i; --i) {
        tagBV *bv = BvAllocPbv(MEMPOOL_DEFAULT);
        *((unsigned char *)bv + 4) = 9;
        *sbv = bv;
        ++sbv;
    }
    if (tlsContext.optimizing != 0 && !FWvmSafe.value && !tlsContext.tls_f6d8) {
        if (!tlsContext.nothingToColor)
            RegBuildGlobalConflict(func);
        else
            RegBuildConflict(func);
    } else
        RegBuildConflict(func);
    Tuple *t = *(Tuple **)(*(void ***)((char *)func + 8));
    t = *(Tuple **)((char *)t + 0x1c);
    for (; t; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR) {
            unsigned short line = *(unsigned short *)((char *)t + 0x20);
            tlsContext.line = line;
            line = *(unsigned short *)((char *)t + 0x20);
            if (line)
                tlsContext.sourceLine = line + *(int *)((char *)func + 0x48);
            RegAssignSrcs(t);
            RegAssignDsts(t);
        } else if (t->kind == KIND_BLOCK && tlsContext.optimizing && !FWvmSafe.value &&
                   !tlsContext.nothingToColor) {
            RegResetRegMap(t);
        }
    }
    freemem(MEMPOOL_DEFAULT);
}
