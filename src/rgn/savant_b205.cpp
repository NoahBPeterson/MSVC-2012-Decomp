// Batch 205: WpaBUCollectTupUnaliasedGlobals (wpabu.obj) and CgBuildCallGraph (cg.obj). Every object file sees its own layout of the shared records, so what
// each function needs is declared here.
// build: ltcg
#include "tuple.h"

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

// The managed view of a symbol: the same record, with what WPA adds to it.
struct tagSYM : tagSYMBOL {
};

struct tagBV;
struct CgWeakRef;

struct CallGraphNodeInfo {
    tagBV *field_0;             // 0x00
    tagBV *field_4;             // 0x04
};

struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;     // 0x00
    tagSYMBOL *symbol;          // 0x04
    char field_8[0xc];          // 0x08
    CgWeakRef *weakRefs;        // 0x14
    char field_18[0x7e];        // 0x18
    CallGraphNodeInfo *field_96; // 0x96
    char field_9a[0x18];        // 0x9a
    unsigned char field_b2;     // 0xb2
    char field_b3[0x41];        // 0xb3
    unsigned short field_f4;    // 0xf4
    unsigned short field_f6;    // 0xf6
    char field_f8[4];           // 0xf8
    unsigned field_fc;          // 0xfc
};

struct CgWeakRef {
    CgWeakRef *next;            // 0x00
    tagSYMBOL *symbol;          // 0x04
    unsigned short count;       // 0x08
    unsigned char resolved;     // 0x0a
};

// ---- rgn.obj ----

struct tagREGIONLIST;
struct tagREGION {
    int id;                     // 0x00
    int kind;                   // 0x04
    Tuple *start;               // 0x08
    tagREGIONLIST *children;    // 0x0c
    tagREGION *parent;          // 0x10
    char field_14[0x18];        // 0x14
};

struct tagREGIONLIST {
    tagREGION *region;          // 0x00
    tagREGIONLIST *next;        // 0x04
};

struct Block {
    char field_0[0x1c];
    Tuple *first;               // 0x1c
    Tuple *last;                // 0x20
};
struct Graph {
    Block *entry;               // 0x00
    Block *exit;                // 0x04
};

struct tagFUNC {
    char field_0[8];
    Graph *graph;               // 0x08
    char field_c[0x20];
    tagREGION *root;            // 0x2c
    tagREGIONLIST *regions;     // 0x30
    char field_34[0x70];
    int field_a4;               // 0xa4
    char field_a8[0x10];
    int field_b8;               // 0xb8
    char field_bc[0x28];
    unsigned flags;             // 0xe4
};

// What a cleanup tuple's inline list points at: a target, whose reference counts
// the number of pending cleanups.
struct Reference {
    char field_0[0x2c];
    int *field_2c;              // 0x2c
};
struct Target {
    char field_0[0x34];
    Reference *reference;      // 0x34
};
struct CleanupInfo {
    int field_0;
    Target *target;            // 0x04
};

extern __declspec(thread) int tls_123f4;
extern __declspec(thread) int tls_dcf4;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

void __fastcall RgnPropagateRegionInfo(tagFUNC *func);
void __fastcall RgnTranslateTry(tagREGION *region);
void __fastcall RgnTranslateExcept(tagREGION *region);
void __fastcall RgnTranslateFinally(tagREGION *region);
void __fastcall RgnTranslateFilter(tagREGION *region);
void __fastcall RgnTranslateCatch(tagREGION *region);
void __fastcall RgnAllocateSEHSymbols(tagFUNC *func, int kind);
void __fastcall RgnSehOptConstraints(tagFUNC *func);
void __fastcall RgnCxxEhOptConstraints(tagFUNC *func);
void __fastcall RgnCleanupTransfer(tagFUNC *func, Tuple *t);
void __fastcall RgnCleanupNewStates(tagFUNC *func, Tuple *t);
void __fastcall RgnMdGenSehIntrin(Tuple *t, int kind);

// ---- wpabu.obj ----

struct tagSYMLIST {
    tagSYMLIST *next;           // 0x00
    tagSYMBOL *field_4;         // 0x04
};

struct tagBV;

struct tagSSRTREE {
    char field_0[4];
    tagBV *field_4;             // 0x04
};

extern AccessControlled<tagSYMLIST *, ValidateNoWorkerAccess> WpaEntryPointsBeingAddrTaken;
extern AccessControlled<tagBV *, ValidateNoWorkerAccess> WpaInitializedTrackableGlobals;
extern AccessControlled<tagBV *, ValidateNoWorkerAccess> WpaDynInitializerSideEffect;
extern AccessControlled<tagSSRTREE *, ValidateNoWorkerWrite> WpaModConservativeSummarySideEffect;
extern AccessControlled<tagSSRTREE *, ValidateNoWorkerWrite> WpaRefConservativeSummarySideEffect;

char *__fastcall getmem(unsigned pool, unsigned size);
tagCALLGRAPHNODE *__fastcall WpaChkCallCG(Tuple *t);
void __fastcall SbvOr(tagBV *dst, tagBV *src);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
int __fastcall WpaSymIsSafe(tagSYM *sym);
int __fastcall WpaSymIsGlobal(tagSYM *sym);
int __fastcall WpaSymCanBeGlobConst(tagSYM *sym);
void __fastcall WpaSetSymIsNotGlobConst(tagSYM *sym);
void __fastcall WpaSbvOrDestructive(tagBV **dst, tagBV *src);
int __fastcall is_entrypoint_helper(tagSYMBOL *sym, int flag);
Tuple *__fastcall EhFuncletTuples(Tuple *t);

// Records an entry point whose address is taken.
static __forceinline void WpaAddEntryPoint(tagSYMBOL *symbol)
{
    tagSYMLIST *node = (tagSYMLIST *)getmem(0x12, sizeof(tagSYMLIST));
    node->field_4 = symbol;
    node->next = WpaEntryPointsBeingAddrTaken.value;
    WpaEntryPointsBeingAddrTaken.value = node;
}

// Collects the unaliased globals a tuple may touch into the two bit vectors, and
// notes in *flag when it cannot tell.
// @ 0x100cfc70 open 92% regalloc: the operand symbol lands in esi where the original uses ebx, and i stays in a register where the original reloads it from the argument slot; the profile also orders the case blocks differently
void __fastcall WpaBUCollectTupUnaliasedGlobals(tagSYMBOL *func, Tuple *t, tagBV *bv1, tagBV *bv2,
                                                int *flag)
{
    switch (t->opcode) {
    case 0x545: {
        if (Tuple::GetCallFeSym(t) == func)
            return;
        tagCALLGRAPHNODE *cg = WpaChkCallCG(t);
        int special = cg ? (cg->field_b2 >> 2) & 1 : 1;
        if (special)
            *flag = 1;
        cg = WpaChkCallCG(t);
        tagBV *set = cg ? cg->field_96->field_4 : 0;
        cg = WpaChkCallCG(t);
        tagBV *ref = cg ? cg->field_96->field_0 : 0;
        if (set && ref) {
            if (bv1)
                SbvOr(bv1, set);
            if (bv2)
                SbvOr(bv2, ref);
        } else {
            *flag = 1;
        }
        if (func->field_20 & 0x400000)
            WpaSbvOrDestructive(&WpaDynInitializerSideEffect.value, set);
        Tuple *src = t->src;
        if (src->kind == 2) {
            tagSYM *sym = src->sym;
            if (WpaSymIsSafe(sym) && WpaSymIsGlobal(sym) && bv2)
                SbvSetBit(bv2, sym->field_c->field_4->id);
        }
        return;
    }
    case 0x555:
        *flag = 1;
        return;
    case 0x579:
        for (Tuple *eh = EhFuncletTuples(t); eh; eh = eh->next)
            if (eh->flags & 1)
                WpaBUCollectTupUnaliasedGlobals(func, eh, bv1, bv2, flag);
        return;
    }
    for (int i = 0; i < 2; i++) {
        for (Tuple *op = i ? t->src : t->dst; op; op = op->next) {
            switch (op->kind) {
            case 2: {
                tagSYM *sym = op->sym;
                tagSYMBOL *base = sym->field_c->field_4;
                if (!base || base->kind != 1 || (base->attributes & 0x1e0) == 0x40
                    || (base->field_20 & 0x2000) || !(base->field_36 & 0x20))
                    break;
                if (op->operandFlags & 0x100)
                    WpaSetSymIsNotGlobConst(sym);
                tagBV *bv = i ? bv2 : bv1;
                if (bv)
                    SbvSetBit(bv, base->id);
                if (i == 0) {
                    if (WpaSymCanBeGlobConst(sym)) {
                        if (WpaInitializedTrackableGlobals.value)
                            SbvSetBit(WpaInitializedTrackableGlobals.value, base->id);
                        if ((func->field_20 & 0x400000) && WpaDynInitializerSideEffect.value)
                            SbvSetBit(WpaDynInitializerSideEffect.value, base->id);
                    }
                    WpaSetSymIsNotGlobConst(sym);
                }
                break;
            }
            case 3: {
                tagSYM *sym = op->sym;
                if (WpaSymIsSafe(sym) && WpaSymIsGlobal(sym)) {
                    tagSYMBOL *base = sym->field_c->field_4;
                    unsigned id = base->id;
                    if (op->operandFlags & 0x100)
                        WpaSetSymIsNotGlobConst(sym);
                    if (bv1)
                        SbvSetBit(bv1, id);
                    if (bv2)
                        SbvSetBit(bv2, id);
                    if (WpaModConservativeSummarySideEffect.value->field_4)
                        SbvSetBit(WpaModConservativeSummarySideEffect.value->field_4, id);
                    if (WpaRefConservativeSummarySideEffect.value->field_4)
                        SbvSetBit(WpaRefConservativeSummarySideEffect.value->field_4, id);
                    if (i == 0) {
                        if (WpaSymCanBeGlobConst(sym)) {
                            if (WpaInitializedTrackableGlobals.value)
                                SbvSetBit(WpaInitializedTrackableGlobals.value, id);
                            if ((func->field_20 & 0x400000) && WpaDynInitializerSideEffect.value)
                                SbvSetBit(WpaDynInitializerSideEffect.value, id);
                        } else {
                            WpaSetSymIsNotGlobConst(sym);
                        }
                    }
                }
                if (op->opcode == 0x4fd) {
                    tagSYMBOL *base = op->sym->field_c->field_4;
                    if (is_entrypoint_helper(base, 1))
                        WpaAddEntryPoint(base);
                }
                break;
            }
            case 4: {
                tagSYMBOL *base = op->sym;
                if (is_entrypoint_helper(base, 1))
                    WpaAddEntryPoint(base);
                break;
            }
            }
        }
    }
}

// ---- cg.obj ----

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
extern tagCALLGRAPHCALLSITE *g_103e5f4c;

extern __declspec(thread) tagMOD *tls_850;
extern __declspec(thread) int tls_854;
extern __declspec(thread) tagSYMBOL *tls_dd24;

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

// Builds the call graph: one node per entry, its weak references resolved, the
// call edges and call sites made, then the graph ordered.
// @ 0x10115bb0 open 80% frame: the link pads 4 bytes (sub esp,0x1c against 0x18); the TLS base stays in ebx across the node loop in the original, and LTCG drops the unused pool argument of MscListNew at the call
void __fastcall CgBuildCallGraph()
{
    unsigned int count = 0;
    tagCALLGRAPHNODE *node = CGnodes.value;
    while (node) {
        count++;
        if (Ltcg.value)
            node->field_96 = (CallGraphNodeInfo *)getmem(0x12, 0x20);
        else
            node->field_96 = 0;
        tagMOD *mod = node->symbol->module;
        tls_850 = mod;
        tls_854 = mod->field_4;
        int index = 0;
        for (CgWeakRef *wl = node->weakRefs; wl; wl = wl->next) {
            tagSYMBOL *sym = wl->symbol;
            if (!sym || (unsigned)sym < 0x20) {
                node->field_fc |= 0x40;
                continue;
            }
            if (!(wl->resolved & 1)) {
                sym = symlook((unsigned long)sym, mod);
                wl->symbol = sym;
                if (!sym) {
                    node->field_fc |= 0x40;
                    continue;
                }
                wl->resolved |= 1;
            }
            if (!sym) {
                node->field_fc |= 0x40;
                continue;
            }
            if (sym->kind == 4 && sym->isManaged) {
                int n = wl->count;
                if (n) {
                    do {
                        index++;
                        tagCALLGRAPHEDGE *edge = CgAddCallEdgeInteral(node, sym, 0);
                        if (edge) {
                            tagCALLGRAPHCALLSITE *site =
                                MscListNew<tagCALLGRAPHCALLSITE>(0, &g_103e5f4c);
                            site->next = edge->callSites;
                            edge->callSites = site;
                            site->position = (unsigned short)index;
                            if ((sym->attributes & 0x8000) && sym->field_8e + 1 != 0)
                                sym->field_8e++;
                        }
                    } while (--n);
                }
            } else {
                wl->symbol = sym;
                if (!Ltcg.value && sym->kind == 1)
                    InterlockedSaturatedAdd16(&sym->field_5d, wl->count);
                if (!(sym->attributes & 0x400))
                    node->field_fc |= 0x40;
            }
        }
        node->field_f4 = (unsigned short)(index + 1);
        node->field_f6 = (unsigned short)(index + 1);
        node = node->next;
    }
    if (OptRef.value)
        CgRemoveUnreachable();
    else
        CgPropagateInstantiate();
    if (PogoMasterFlag.value)
        PogoCgInitCallGraph();
    CgIdentifyRecursion();
    if (Ltcg.value)
        CallGraphInstance.value = Allocate<0xBC, CallGraph>(count);
    CgBottomUpOrder(PogoMasterFlag.value == 0);
    if (PogoMasterFlag.value) {
        CGnodes.value = 0;
        tagCALLGRAPHNODE **link = &CGnodes.value;
        for (tls_dd24 = Eentry_list.value; tls_dd24; tls_dd24 = tls_dd24->field_80) {
            tagCALLGRAPHNODE *n = (tagCALLGRAPHNODE *)tls_dd24->entry;
            tls_dd24->field_8e = 0;
            *link = n;
            link = &n->next;
        }
        *link = 0;
    }
}
