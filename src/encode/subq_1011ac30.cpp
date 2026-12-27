// EncEmitFuncDelayedEmit: emits the delayed debug sections of a function and of
// its funclets, promotes the symbols whose emission was deferred, and rebuilds
// the EH tables (encode.obj).
#include "context.h"
struct tagFUNC;
struct tagSYMBOL;
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };

struct tagEHSTATE {
    int field_0;
    int kind;              // 0x04
    char field_8[0x40];
    tagFUNC *funclet;      // 0x48
};
struct tagEHLIST {
    tagEHSTATE *state;
    tagEHLIST *next;
};
struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *sym;
};

// A buffer that starts out in the object itself; a larger one comes from a pool.
template<int Bytes> struct PooledBuffer {
    unsigned char *data;       // 0x00
    unsigned length;           // 0x04
    unsigned size;             // 0x08
    bool ownsBuffer;           // 0x0c
    char storage[Bytes];

    void Release()
    {
        if (ownsBuffer && data)
            data[-8] = 0;      // the pool block's "in use" byte
    }
};
void __fastcall EncEmitFuncDelayedEmit(tagFUNC *func);

namespace DebugInfoClasses {
class DebugSSectionWriter {
public:
    tagSYMBOL *section;                        // 0x0000
    PooledBuffer<0x1018 - 4 - 0x10> data;      // 0x0004
    PooledBuffer<0x400> relocations;           // 0x1018
    unsigned relocationCount;                  // 0x1428

    unsigned long EmitSection();
};
class V7DebugSSectionWriter : public DebugSSectionWriter {
    unsigned lastSubsection;                   // 0x142c
    V7DebugSSectionWriter *next;               // 0x1430
    void PadLastSubsection();
    friend void __fastcall ::EncEmitFuncDelayedEmit(tagFUNC *func);
};
}
using DebugInfoClasses::V7DebugSSectionWriter;

struct tagFUNC {
    char field_0[0x30];
    tagEHLIST *states;                 // 0x30
    char field_34[0x104 - 0x34];
    V7DebugSSectionWriter *debugSections; // 0x104
};

class SymbolEmission {
public:
    static AccessControlled<bool, ValidateNoWorkerWrite> DeferSymbolEmission;
    static void SaveEmittedSymbols(tagFUNC *);
    static void CreateEHTables(tagFUNC *);
};

tagSYMBOL *__fastcall SsrPromote(tagSYMBOL *, tagFUNC *);
void __fastcall CoffAttachDataBuffersToSegments();

// The next funclet of the function after f, walking the function's list of exception states.
static __forceinline tagFUNC *NextFunclet(tagFUNC *root, tagFUNC *f, tagEHLIST *&list)
{
    for (;;) {
        if (f == root)
            f = 0;
        else
            list = list->next;
        if (tlsContext.managed || !list)
            break;
        int kind = list->state->kind;
        if (kind == 7 || kind == 8 || kind == 6 || kind == 5)
            break;
    }
    return list && !tlsContext.managed ? list->state->funclet : 0;
}

// list is set before saved: the other order swaps their two stores in the prologue.
// @ 0x1011ac30 forced 0,1,10,11,13,14,15,16,17,18,19,20,21,22,12,23,24,25,26,27,28,29,30,31,33,34,35,36,37,38,39,40,41,42,43,44,45,46,32,2,5,8,9,3,4,6,7; spill t443; reg _func$1#1 esi
void __fastcall EncEmitFuncDelayedEmit(tagFUNC *func)
{
    tagEHLIST *list = func->states;
    tagFUNC *saved = tlsContext.func;
    tagFUNC *f = func;
    do {
        tlsContext.func = f;
        for (V7DebugSSectionWriter *writer = f->debugSections; writer; writer = writer->next) {
            writer->PadLastSubsection();
            writer->EmitSection();
            writer->relocations.Release();
            writer->data.Release();
        }
        f->debugSections = 0;
        f = NextFunclet(func, f, list);
    } while (f);
    tlsContext.func = saved;
    if (SymbolEmission::DeferSymbolEmission.value) {
        for (tagSYMLIST *p = tlsContext.firstDeferred; p; p = p->next)
            SsrPromote(p->sym, func);
        tlsContext.firstDeferred = 0;
        tlsContext.lastDeferred = 0;
        SymbolEmission::CreateEHTables(func);
        saved = tlsContext.func;
        list = func->states;
        f = func;
        do {
            tlsContext.func = f;
            SymbolEmission::SaveEmittedSymbols(f);
            f = NextFunclet(func, f, list);
        } while (f);
        tlsContext.func = saved;
    }
    CoffAttachDataBuffersToSegments();
}
