// build: ltcg
// The profile's record of one inlined call: PrepareInlinee asks for it before the callee's code is copied in.
#include "context.h"
struct tagBLOCK;
struct tagFUNC;
struct tagPOGOCALLSITE;
struct tagCALLGRAPHEDGE;

#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char pad_0[0xc7];
    unsigned path;                       // 0xc7
    char pad_cb[4];
    unsigned instrCount;                 // 0xcf
    char pad_d3[0x29];
    unsigned flags_fc;                   // 0xfc, 0x2000: the profile has counts for it
};
struct tagSYMBOL {
    char pad_0[0x58];
    tagCALLGRAPHNODE *node;              // 0x58
    unsigned flags_5c;                   // 0x5c, 0x2000: __forceinline
    char pad_60[0x4e];
    unsigned flags_ae;                   // 0xae, bits 5 and 6 == 1: the function has no branches
};
#pragma pack(pop)

struct tagCALLGRAPHCALLSITE {
    char pad_0[8];
    int path;                            // 8
};

// What a call tuple carries.
struct tagPROBEINFO {
    tagPOGOCALLSITE *callsite;           // 0, the inlined call this one came in with
    char pad_4[0xc];
    unsigned id;                         // 0x10, the call's number in its function
    char pad_14[0x36];
    unsigned char flags_4a;              // 0x4a, 2: virtual call made direct, 4: inlined without counts of its own
};

// What a branch tuple carries.
struct BranchCounts {
    char pad_0[0x16];
    unsigned short : 4;
    unsigned short hasCounts : 1;        // 0x16
    char pad_18[8];
    __int64 taken;                       // 0x20
    __int64 notTaken;                    // 0x28
};

struct tagPOGOCALLSITE {
    unsigned id;                         // 0
    tagFUNC *func;                       // 4
    __int64 count;                       // 8
    tagPOGOCALLSITE *parent;             // 0x10
    int path;                            // 0x14
    char pad_18[0x20];
    unsigned scaled : 1;                 // 0x38, its counts are scaled from its caller's
    unsigned field_38_1 : 1;
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                         // 4
    char pad_8[4];
    unsigned char kind;                  // 0xc
    char pad_d[0xb];
    Tuple *prev;                         // 0x18
    char pad_1c[0xc];
    tagPROBEINFO *probe;                 // 0x28

    static Tuple *__fastcall FindNext(Tuple *, unsigned char kind);
    static Tuple *__fastcall FindPrev(Tuple *, unsigned char kind);
    static tagSYMBOL *__fastcall GetCallFeSym(Tuple *);
};

struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *first;                        // 0x1c
    Tuple *last;                         // 0x20
    char pad_24[0xac];
    __int64 count;                       // 0xd0
};
struct tagFLOWGRAPH {
    tagBLOCK *head;
    tagBLOCK *tail;
};
struct tagFUNC {
    tagSYMBOL *sym;
    int field_4;
    tagFLOWGRAPH *blocks;                // 8
};

enum { KIND_CALL = 0xe, KIND_ENTRY = 0x17, KIND_EXIT = 0x18, KIND_BLOCK = 0x19 };
enum POGOBRANCHTYPE { PBT_INTRINSIC = 3 };
enum POGOCALLPROBETYPES { PCP_EXIT = 0, PCP_ENTRY = 1 };

static __forceinline CContext *State()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state;
}

char *__fastcall getmem(unsigned pool, unsigned size);
char *__fastcall und_name_aux(tagSYMBOL *, int, int);
int __cdecl PogoPrint(int, const char *, ...);
void __fastcall PogoEarlyBailout(tagFUNC *);
int __fastcall PogoInsertCallProbe(Tuple *, Tuple *, POGOCALLPROBETYPES);
void __fastcall PogoPlaceScaleProbes(Tuple *, Tuple *);
tagCALLGRAPHEDGE *__fastcall PogoCgFindCallGraphCallee(tagCALLGRAPHNODE *, tagSYMBOL *);
tagCALLGRAPHCALLSITE *__fastcall PogoCgFindCallGraphCallSite(tagCALLGRAPHEDGE *, unsigned);
void __fastcall PogoAnnotateTuples(tagFUNC *);
void __fastcall PogoProbeEntry(tagFUNC *);
void __fastcall PogoExpandValueProbes(tagFUNC *);
void __fastcall PogoRemoveIllegalTuples(tagFUNC *);
int __fastcall PogoGetProfileCount(unsigned, __int64 *);
int __fastcall PogoIsScaledInlinee(tagPROBEINFO *, tagSYMBOL *, int);
int __fastcall PogoReadCounts(tagFUNC *);

// The real bodies are in tuple/queries.cpp; here the link sees that they leave the kind in its register.
__declspec(noinline) Tuple *__fastcall Tuple::FindNext(Tuple *t, unsigned char kind)
{
    t = t->next;
    while (t && t->kind != kind)
        t = t->next;
    return t;
}
__declspec(noinline) Tuple *__fastcall Tuple::FindPrev(Tuple *t, unsigned char kind)
{
    t = t->prev;
    while (t && t->kind != kind)
        t = t->prev;
    return t;
}

// Two more callers of them, whose real bodies are in pogo.cpp and probe_info.cpp: with one call each, the link would
// make the kind a constant of the callee.
int __fastcall PogoAlwaysInline(tagSYMBOL *);
__declspec(noinline) int __fastcall PogoShouldAbortInline(tagFUNC *func)
{
    if (!PogoAlwaysInline(func->sym))
        return 0;
    return Tuple::FindNext(func->blocks->head->first, KIND_CALL) != 0;
}
tagPROBEINFO *__fastcall PogoSetBranchInfo(Tuple *, POGOBRANCHTYPE, int);
__declspec(noinline) void __fastcall PogoHandleLateIntrinsicBranch(Tuple *t, int taken)
{
    BranchCounts *probe = (BranchCounts *)PogoSetBranchInfo(t, PBT_INTRINSIC, 0);
    if (tlsContext.profileMode == 2) {
        tagBLOCK *block = (tagBLOCK *)Tuple::FindPrev(t, KIND_BLOCK)->probe;
        probe->taken = taken ? block->count : 0;
        probe->notTaken = taken ? 0 : block->count;
        probe->hasCounts = 1;
    }
}

// @ 0x102032d0 forced conv ?PogoIsScaledInlinee@@YIHPAUtagPROBEINFO@@PAUtagSYMBOL@@H@Z dead=2; conv ?PogoReadCounts@@YIHPAUtagFUNC@@@Z dead=0; reg _state$1#3 eax; reg _site$1#1 ebx; prio _site$1 first; reg _node$1#2 ecx; frame align pad; reg _path$1#2 ecx; reg t475 ecx; reg t476 ecx; reg t469 eax
int __fastcall PogoCreateCallSite(tagFUNC *func, Tuple *call, tagFUNC *inlinee)
{
    tagFLOWGRAPH *blocks = inlinee->blocks;
    Tuple *last = Tuple::FindPrev(blocks->tail->last, KIND_EXIT);
    Tuple *first = Tuple::FindNext(blocks->head->first, KIND_ENTRY);
    char *name;

    if ((inlinee->sym->flags_ae & 0x60) == 0x20) {
        State()->tls_107f0 = 0;
        tagCALLGRAPHNODE *node = inlinee->sym->node;
        name = und_name_aux(inlinee->sym, 0, 1);
        PogoPrint(0x7f, "INL:\tInlining %s (%d instrs) into ", name, node->instrCount);
        PogoPrint(0x7f, "%s (linear flow)\n", und_name_aux(func->sym, 0, 1));
    } else {
        tagPROBEINFO *probe = call->probe;
        tagCALLGRAPHNODE *node = inlinee->sym->node;
        int scaled, path;
        tagSYMBOL *sym;
        if (!(node->flags_fc & 0x2000)) {
            tlsContext.profileMode = 0;
            tlsContext.pogoEdited = 1;
            PogoEarlyBailout(inlinee);
            return 1;
        }
        if (!(probe->flags_4a & 4) && !PogoIsScaledInlinee(probe, Tuple::GetCallFeSym(call), 0) &&
            !probe->callsite->field_38_1) {
            scaled = 0;
            tagCALLGRAPHCALLSITE *cs = PogoCgFindCallGraphCallSite(PogoCgFindCallGraphCallee(func->sym->node, inlinee->sym), probe->id);
            path = probe->callsite->path + cs->path;
            sym = inlinee->sym;
        } else {
            scaled = 1;
            State()->dummyFlow = 1;
            sym = inlinee->sym;
            node = sym->node;
            path = node->path;
        }
        name = und_name_aux(sym, 0, 1);
        PogoPrint(0x7f, "INL:\tInlining %s (%d instrs) into ", name, node->instrCount);
        name = und_name_aux(func->sym, 0, 1);
        PogoPrint(0x7f, "%s at call site %d", name, probe->id);
        if (inlinee->sym->flags_5c & 0x2000)
            PogoPrint(0x7f, " [force inline]\n");
        else if ((probe->flags_4a & 4) || probe->callsite->scaled)
            PogoPrint(0x7f, " [normal inline]\n");
        else if (probe->flags_4a & 2)
            PogoPrint(0x7f, " [vcall inline]\n");
        else
            PogoPrint(0x7f, " (path %u)\n", path);

        tagPOGOCALLSITE *site = (tagPOGOCALLSITE *)getmem(0, sizeof(tagPOGOCALLSITE));
        site->id = probe->id;
        site->func = inlinee;
        site->parent = probe->callsite;
        site->field_38_1 = 0;
        site->path = path;
        scaled = scaled || probe->callsite->scaled;
        site->scaled = scaled;
        State()->callsite = site;
        PogoAnnotateTuples(inlinee);
        PogoProbeEntry(inlinee);
        PogoReadCounts(inlinee);
        PogoExpandValueProbes(inlinee);
        PogoRemoveIllegalTuples(inlinee);
        PogoGetProfileCount(0, &site->count);
        if (scaled)
            PogoPlaceScaleProbes(first, last->prev);
    }
    PogoInsertCallProbe(last, call, PCP_ENTRY);
    PogoInsertCallProbe(first->next, call, PCP_EXIT);
    return 1;
}
