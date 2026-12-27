// Batch 205: CgBuildCallGraph (cg.obj). Every object file sees its own layout of the shared records, so what
// each function needs is declared here.
// build: ltcg
#include "tuple.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

class ValidateNoWorkerWrite;
class ValidateNoWorkerAccess;
template <class T, class V> class AccessControlled { public: T value; };

struct tagMOD {
    tagMOD *next;               // 0x00
    int field_4;                // 0x04
};
struct tagCALLGRAPHNODE;

// The front-end symbol, as the call-graph and WPA code sees it.
struct tagSYMENTRY {
    char field_0[4];
    tagSYMBOL *field_4;                             // 0x04
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[4];
    tagSYMBOL *field_4;                             // 0x04
    tagMOD *module;                                 // 0x08
    tagSYMENTRY *field_c;                          // 0x0c
    char field_10[0x10];
    unsigned field_20;                              // 0x20
    char field_24[4];
    unsigned id;                                    // 0x28
    char field_2c[8];
    unsigned char kind;                             // 0x34
    char field_35[1];
    unsigned char field_36;                         // 0x36
    char field_37[4];
    union {
        unsigned attributes;                        // 0x3b
        struct {
            unsigned field_3b_0 : 15;
            unsigned isManaged : 1;
            unsigned field_3b_16 : 16;
        };
    };
    char field_3f[0x19];
    void *entry;                                    // 0x58
    char field_5c[1];
    unsigned short field_5d;                        // 0x5d
    char field_5f[0x21];
    tagSYMBOL *field_80;                            // 0x80
    char field_84[0xa];
    int field_8e;                                   // 0x8e
};
#pragma pack(pop)

struct CgWeakRef;

#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;     // 0x00
    tagSYMBOL *symbol;          // 0x04
    char field_8[0xc];          // 0x08
    CgWeakRef *weakRefs;        // 0x14
    char field_18[0x7e];        // 0x18
    void *field_96; // 0x96
    char field_9a[0x18];        // 0x9a
    unsigned char field_b2;     // 0xb2
    char field_b3[0x41];        // 0xb3
    unsigned short field_f4;    // 0xf4
    unsigned short field_f6;    // 0xf6
    char field_f8[4];           // 0xf8
    unsigned field_fc;          // 0xfc
};
#pragma pack(pop)

struct CgWeakRef {
    CgWeakRef *next;            // 0x00
    tagSYMBOL *symbol;          // 0x04
    unsigned short count;       // 0x08
    unsigned char resolved;     // 0x0a
};

char *__fastcall getmem(unsigned pool, unsigned size);

struct tagCALLGRAPHEDGE;
struct tagCALLGRAPHCALLSITE;

struct tagCALLGRAPHEDGE {
    tagCALLGRAPHEDGE *next;     // 0x00
    tagCALLGRAPHEDGE *callerNext; // 0x04
    tagCALLGRAPHNODE *caller;   // 0x08
    void *callee;              // 0x0c
    tagCALLGRAPHCALLSITE *callSites; // 0x10
    unsigned char field_14;    // 0x14
};

struct tagCALLGRAPHCALLSITE {
    tagCALLGRAPHCALLSITE *next; // 0x00
    char field_4[8];           // 0x04
    unsigned short position;   // 0x0c
};

class CallGraph;

extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Eentry_list;
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern AccessControlled<int, ValidateNoWorkerWrite> OptRef;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
extern AccessControlled<CallGraph *, ValidateNoWorkerWrite> CallGraphInstance;
extern AccessControlled<tagCALLGRAPHCALLSITE *, ValidateNoWorkerWrite> g_103e5f4c;


// The thread's state from the offset where this file's own variables start in a whole-program link.
struct ThreadState {
    char field_0[0x850 - 0x130];
    tagMOD *module;                                 // 0x850
    int field_854;                                  // 0x854
    char field_858[0xdd24 - 0x858];
    tagSYMBOL *walked;                              // 0xdd24
};
extern __declspec(thread) ThreadState tls_130;

tagSYMBOL *__fastcall symlook(unsigned long key, tagMOD *mod);
tagCALLGRAPHEDGE *__fastcall CgAddCallEdgeInteral(tagCALLGRAPHNODE *caller, tagSYMBOL *callee, int flag);
unsigned short __fastcall InterlockedSaturatedAdd16(volatile unsigned short *p, unsigned short amount);
void __fastcall CgRemoveUnreachable();
void __fastcall CgIdentifyRecursion();
void __fastcall CgBottomUpOrder(int flag);
void __fastcall CgPropagateInstantiate();
void __fastcall PogoCgInitCallGraph();

template<class T> T *__fastcall MscListNew(int pool, T **freeList);
template<int Pool, class T, class A> T *Allocate(A &&a);

static __forceinline int IsManaged(tagSYMBOL *sym)
{
    int managed = (sym->attributes >> 15) & 1;
    if (!managed)
        return 0;
    return managed;
}

// The symbol a weak reference means, looked up the first time; 0 when there is none.
static __forceinline tagSYMBOL *ResolveWeak(CgWeakRef *ref, tagSYMBOL *sym, tagMOD *mod)
{
    if (!(ref->resolved & 1)) {
        sym = symlook((unsigned long)sym, mod);
        ref->symbol = sym;
        if (!sym)
            return 0;
        ref->resolved |= 1;
    }
    return sym;
}

// Not in the original: it takes the address of the symbol being walked, so that a store through a pointer may change it.
// The original reads the symbol again after such a store; what makes it do so there is not known.
void __fastcall Seen(tagSYMBOL **symbol);
void __fastcall NoteWalk()
{
    Seen(&tls_130.walked);
}

// Builds the call graph: one node per entry, its weak references resolved, the
// call edges and call sites made, then the graph ordered.
// @ 0x10115bb0 forced 0,1,2,3,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,21,22,28,29,30,31,32,34,36,37,38,43,23,26,27,24,25,4,33,20,35/39,40,41,42; frame align pad; conv ??$MscListNew@UtagCALLGRAPHCALLSITE@@@@YIPAUtagCALLGRAPHCALLSITE@@HPAPAU0@@Z dead=0; copyprop L4#1 off; copyprop L14#5 off
void __fastcall CgBuildCallGraph()
{
    unsigned int count;
    unsigned int n = 0;                             // read back at the end of each round, before the test
    count = n;
    tagCALLGRAPHNODE *node = CGnodes.value;
    while (node) {
        n++;
        count = n;
        if (Ltcg.value)
            node->field_96 = getmem(0x12, 0x20);
        else
            node->field_96 = 0;
        tls_130.module = node->symbol->module;
        tagMOD *mod = tls_130.module;
        tls_130.field_854 = tls_130.module->field_4;
        int index = 0;
        for (CgWeakRef *wl = node->weakRefs; wl; wl = wl->next) {
            tagSYMBOL *sym = wl->symbol;
            if (!sym || (unsigned)sym < 0x20) {
                node->field_fc |= 0x40;
                continue;
            }
            sym = ResolveWeak(wl, sym, mod);
            if (!sym) {
                node->field_fc |= 0x40;
                continue;
            }
            if (sym->kind == 4 && IsManaged(sym)) {
                int n = wl->count;
                while (n--) {
                    index++;
                    tagCALLGRAPHEDGE *edge = CgAddCallEdgeInteral(node, sym, 0);
                    if (edge) {
                        tagCALLGRAPHCALLSITE *site =
                            MscListNew<tagCALLGRAPHCALLSITE>(0x1e, &g_103e5f4c.value);
                        site->next = edge->callSites;
                        edge->callSites = site;
                        site->position = (unsigned short)index;
                        if ((sym->attributes & 0x8000) && sym->field_8e + 1 != 0)
                            sym->field_8e++;
                    }
                }
            } else {
                wl->symbol = sym;
                _ReadWriteBarrier();                // the original stores before it reads Ltcg
                if (!Ltcg.value && sym->kind == 1)
                    InterlockedSaturatedAdd16(&sym->field_5d, wl->count);
                if (!(sym->attributes & 0x400))
                    node->field_fc |= 0x40;
            }
        }
        node->field_f4 = (unsigned short)(index + 1);
        node->field_f6 = (unsigned short)(index + 1);
        node = node->next;
        n = count;
    }
    if (OptRef.value)
        CgRemoveUnreachable();
    else
        CgPropagateInstantiate();
    if (PogoMasterFlag.value)
        PogoCgInitCallGraph();
    CgIdentifyRecursion();
    if (Ltcg.value)
        CallGraphInstance.value = Allocate<0x12, CallGraph>(count);
    CgBottomUpOrder(PogoMasterFlag.value == 0);
    if (PogoMasterFlag.value) {
        CGnodes.value = 0;
        tagCALLGRAPHNODE **link = &CGnodes.value;
        for (tls_130.walked = Eentry_list.value; tls_130.walked; tls_130.walked = tls_130.walked->field_80) {
            tagCALLGRAPHNODE *n = (tagCALLGRAPHNODE *)tls_130.walked->entry;
            tls_130.walked->field_8e = 0;
            *link = n;
            link = &n->next;
        }
        *link = 0;
    }
}
