// Order-list initialization (pogocg.obj).
#include "module.h"
#include "callgraph.h"
#include "fesymbol.h"
#include "context.h"
extern "C" long __cdecl _InterlockedExchangeAdd(volatile long *, long);
#pragma intrinsic(_InterlockedExchangeAdd)

class ValidateNoWorkerWrite {};
template <class T, class Validator> class AccessControlled { public: T value; };
template <class T> class InterlockedCounter {
public:
    void operator=(T count) { value = count; }
    void operator+=(T count) { _InterlockedExchangeAdd((volatile long *)&value, count); }
    T value;
};

struct tagPGDFUNCRECORD {
    char field_0[0x18];
    unsigned short order; // place in the list; 0: none
    char field_1a[0x2a];
    unsigned liveCount;
};
#pragma pack(push, 1)
#pragma pack(pop)

extern InterlockedCounter<int> PogoStaInstLiveCount;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoPagePacker;
extern AccessControlled<int, ValidateNoWorkerWrite> FPogoSkipPGOPT;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
struct ProfileSummary;
extern AccessControlled<ProfileSummary *, ValidateNoWorkerWrite> g_103fa244;
extern AccessControlled<tagCALLGRAPHNODE **, ValidateNoWorkerWrite> g_103fa204; // the nodes by their place in the order list
extern AccessControlled<unsigned, ValidateNoWorkerWrite> g_103fa208;           // its length
extern AccessControlled<unsigned, ValidateNoWorkerWrite> g_103fa20c;           // the highest place in use
extern AccessControlled<__int64, ValidateNoWorkerWrite> g_103fa210;

char *getmem(unsigned pool, unsigned size);
tagPGDFUNCRECORD *PogoLocateFunction(tagSYMBOL *, int, tagMOD *);
void PogoCgAddToOrderList(tagSYMBOL *, unsigned);
extern "C" __declspec(dllimport) void __stdcall PogoDbCloseFunction();

// @ 0x10209330 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,18,17,19,20; frame align pad; prio t263 last; copyprop L32#4 off
void PogoCgInitOrderList()
{
    PogoStaInstLiveCount = 0;
    if (PogoPagePacker.value)
        return;
    unsigned length = ((tagMOD *)g_103fa244.value)->functions + 1;
    g_103fa208.value = length;
    g_103fa204.value = (tagCALLGRAPHNODE **)getmem(5, length * sizeof(tagCALLGRAPHNODE *));
    g_103fa20c.value = 0;
    for (tagCALLGRAPHNODE *node = CGnodes.value; node; node = node->next) {
        if (node->field_fc_16)
            continue;
        if (!PogoLocateFunction(node->symbol, 0, node->symbol->module)) {
            node->order = 0;
            continue;
        }
        unsigned order;
        if (FPogoSkipPGOPT.value) {
            order = tlsContext.tls_10814->order;
            node->order = order;
            node->liveInstructions = tlsContext.tls_10814->liveCount;
        } else {
            order = node->order;
        }
        if (order) {
            PogoStaInstLiveCount += node->liveInstructions;
            if (order > g_103fa20c.value)
                g_103fa20c.value = order;
            PogoCgAddToOrderList(node->symbol, order);
        }
        PogoDbCloseFunction();
    }
    for (unsigned i = 1; i <= g_103fa20c.value; ++i)
        g_103fa204.value[i]->field_df = 0;
    (volatile __int64 &)g_103fa210.value = 0;           // decides the registers of the table above
}
