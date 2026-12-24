// build: ltcg
// misc.obj: merge the interprocedural interface summary of one function symbol into another.
#include "tuple.h"

struct tagBV {
    void *head;               // 0x00
    unsigned char pool;       // 0x04
};

struct tagSSRTREE;

class BottomUpInformation {
    tagSSRTREE *ipKilledGlobs;
    tagSSRTREE *ipRefdGlobs;
    tagSSRTREE *ipKilledSafeGlobs;
    tagSSRTREE *ipRefdSafeGlobs;
    tagBV *ipKilledRegsBv;         // 0x10
    tagBV *ipNotGlobalParamsBv;    // 0x14
    tagBV *ipReturnedParamsBv;     // 0x18
    tagBV *ipKillDerefParamsBv;    // 0x1c
    tagBV *ipRefDerefParamsBv;     // 0x20
    void *ipParamPtrGSInfo;        // 0x24
    unsigned ipSecureParamsBv;     // 0x28
    unsigned deadParamMap;        // 0x2c
    unsigned char field_30[9];
    unsigned char flags39;        // 0x39
    unsigned char flags3a;        // 0x3a
    unsigned char flags3b;        // 0x3b
    bool CanReadRealValue();
    bool CanWriteRealValue();
public:
    tagBV *get_ipRefDerefParamsBv();
    tagBV *get_ipKillDerefParamsBv();
    bool get_ipNoUnknownKills();
    bool get_ipNoUnknownRefs();
    bool get_ipSafeGlobalNotKilled();
    bool get_ipSafeGlobalNotRefd();
    bool get_ipNoGlobalStateMods();
    bool get_ipNoGlobalStateRefs();
    bool get_ipHasOnlyCanCseIntrinsics();
    tagSSRTREE *get_ipKilledGlobs();
    tagSSRTREE *get_ipRefdGlobs();
    tagSSRTREE *get_ipKilledSafeGlobs();
    tagSSRTREE *get_ipRefdSafeGlobs();
    void set_ipNoUnknownKills(bool);
    void set_ipNoUnknownRefs(bool);
    void set_ipSafeGlobalNotKilled(bool);
    void set_ipSafeGlobalNotRefd(bool);
    void set_ipNoGlobalStateMods(bool);
    void set_ipNoGlobalStateRefs(bool);
    void set_ipHasOnlyCanCseIntrinsics(bool);
    __forceinline void set_ipKilledGlobs(tagSSRTREE *p) { if (CanWriteRealValue()) ipKilledGlobs = p; }
    __forceinline void set_ipRefdGlobs(tagSSRTREE *p) { if (CanWriteRealValue()) ipRefdGlobs = p; }
    __forceinline void set_ipKilledSafeGlobs(tagSSRTREE *p) { if (CanWriteRealValue()) ipKilledSafeGlobs = p; }
    __forceinline void set_ipRefdSafeGlobs(tagSSRTREE *p) { if (CanWriteRealValue()) ipRefdSafeGlobs = p; }
    static void SetRefdSafeGlobs(tagSYMBOL *symbol, tagSSRTREE *p);
    __forceinline void set_ipRefDerefParamsBv(tagBV *p) { if (CanWriteRealValue()) ipRefDerefParamsBv = p; }
    __forceinline void set_ipKillDerefParamsBv(tagBV *p) { if (CanWriteRealValue()) ipKillDerefParamsBv = p; }
};

struct tagSYMBOL;

struct tagCALLGRAPHNODE {
    int field_0;
    tagSYMBOL *sym;           // 0x04
    char field_8[0x48];
    BottomUpInformation bui;  // 0x50
};

struct tagSYMBOL {
    char field_0[0x58];
    tagCALLGRAPHNODE *info;    // 0x58
};

void __fastcall SbvOr(tagBV *, tagBV *);
void __fastcall SbvFree(tagBV *);
enum tagMEMPOOL { POOL_8 = 8 };
tagBV *BvAllocPbv(tagMEMPOOL);
void SsrTreePopulateBvSyms(tagSSRTREE *, tagBV *);

char *getmem(unsigned, unsigned);
int SsrTreeFindTreeInTree(tagSSRTREE *, tagSSRTREE *);
int SsrTreeFindAddTreeInTreeBv(tagBV *, tagSSRTREE *);

// What an interface summary is made of: trees of symbol sets.
struct tagSSRTREE {
    tagSSRTREE *next;
    tagSSRTREE *child;
};

// The body of src/misc/tree_insert.cpp, which never reads its last argument: the original pushes any register for it.
__declspec(noinline) tagSSRTREE *SsrTreeAddTreeToTree(tagSSRTREE *tree, tagBV *all, tagSSRTREE *child, tagMEMPOOL)
{
    if (!child)
        return tree;
    if (!tree) {
        tree = (tagSSRTREE *)getmem(5, sizeof(tagSSRTREE));
        if (all)
            SsrTreePopulateBvSyms(child, all);
    } else if (all ? SsrTreeFindAddTreeInTreeBv(all, child) : SsrTreeFindTreeInTree(tree, child)) {
        return tree;
    }
    tagSSRTREE *link = (tagSSRTREE *)getmem(5, sizeof(tagSSRTREE));
    link->next = tree->next;
    tree->next = link;
    link->child = child;
    return tree;
}

class ValidateNoWorkerWrite;
template <class T, class Validate> struct AccessControlled { T value; };
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
__declspec(thread) struct { char field_0[0xdd00]; int field_dd00; } tls_0;

// The body of src/gs/realvalue.cpp, which never reads this: the original passes nothing.
__declspec(noinline) bool BottomUpInformation::CanWriteRealValue()
{
    return CGnodes.value != 0 && tls_0.field_dd00 == 0;
}

// The same with a read of its own, which keeps the constant 0x50 of the setters' this out of the stores around it.
static __forceinline BottomUpInformation *ReloadedInterfOf(tagSYMBOL *symbol)
{
    tagCALLGRAPHNODE *node = *(tagCALLGRAPHNODE *volatile *)&symbol->info;
    return &node->bui;
}

// Holding the node in a local before the member call keeps `lea ecx, [ecx + 0x50]` where the original has it.
static __forceinline BottomUpInformation *InterfOf(tagSYMBOL *symbol)
{
    tagCALLGRAPHNODE *node = symbol->info;
    __assume(node != 0);
    return &node->bui;
}

// Unlike the other setters it reads the symbol's node again for the store.
__forceinline void BottomUpInformation::SetRefdSafeGlobs(tagSYMBOL *symbol, tagSSRTREE *p)
{
    if (symbol->info->bui.CanWriteRealValue())
        symbol->info->bui.ipRefdSafeGlobs = p;
}

// @ 0x100f54c0 forced 0,1,2,3,8,13,18,23,28,33,38,43,46,49,50,64,4,5,14,15,24,25,34,35,47,48,44,45,29,30,31,32,39,9,19,51/6,7,10,11,12,16,17,20,21,22,26,27,36,37,40,41,42,52,53,54,55,56,57,58,59,60,61,62,63; frame align pad; reg _b$1#5 eax
void __fastcall MscMergeFuncInterf(tagSYMBOL *a, tagSYMBOL *b)
{
    if (!InterfOf(a)->get_ipRefDerefParamsBv())
        return;
    if (!b->info || !b->info->bui.get_ipRefDerefParamsBv()) {
        a->info->bui.set_ipNoUnknownKills(false);
        a->info->bui.set_ipNoUnknownRefs(false);
        a->info->bui.set_ipSafeGlobalNotKilled(false);
        a->info->bui.set_ipSafeGlobalNotRefd(false);
        a->info->bui.set_ipNoGlobalStateMods(false);
        a->info->bui.set_ipNoGlobalStateRefs(false);
        a->info->bui.set_ipHasOnlyCanCseIntrinsics(false);
        a->info->bui.set_ipKilledGlobs(0);
        a->info->bui.set_ipRefdGlobs(0);
        a->info->bui.set_ipKilledSafeGlobs(0);
        a->info->bui.set_ipRefdSafeGlobs(0);
        SbvFree(ReloadedInterfOf(a)->get_ipRefDerefParamsBv());
        a->info->bui.set_ipRefDerefParamsBv(0);
        SbvFree(ReloadedInterfOf(a)->get_ipKillDerefParamsBv());
        a->info->bui.set_ipKillDerefParamsBv(0);
        return;
    }
    SbvOr(InterfOf(a)->get_ipRefDerefParamsBv(), b->info->bui.get_ipRefDerefParamsBv());
    SbvOr(InterfOf(a)->get_ipKillDerefParamsBv(), b->info->bui.get_ipKillDerefParamsBv());

    if (InterfOf(a)->get_ipNoUnknownKills() && !InterfOf(b)->get_ipNoUnknownKills()) {
        a->info->bui.set_ipNoUnknownKills(false);
        if (InterfOf(a)->get_ipKilledGlobs())
            a->info->bui.set_ipKilledGlobs(0);
    } else if (InterfOf(a)->get_ipNoUnknownKills() && InterfOf(b)->get_ipKilledGlobs()) {
        tagSSRTREE *tree = InterfOf(a)->get_ipKilledGlobs();
        tagBV *symbols = BvAllocPbv(POOL_8);
        symbols->pool = POOL_8;
        SsrTreePopulateBvSyms(tree, symbols);
        tagCALLGRAPHNODE *from = b->info;
        tree = SsrTreeAddTreeToTree(tree, symbols, from->bui.get_ipKilledGlobs(), POOL_8);
        InterfOf(a)->set_ipKilledGlobs(tree);
        SbvFree(symbols);
    }

    if (InterfOf(a)->get_ipNoUnknownRefs() && !InterfOf(b)->get_ipNoUnknownRefs()) {
        a->info->bui.set_ipNoUnknownRefs(false);
        if (InterfOf(a)->get_ipRefdGlobs())
            a->info->bui.set_ipRefdGlobs(0);
    } else if (InterfOf(a)->get_ipNoUnknownRefs() && InterfOf(b)->get_ipRefdGlobs()) {
        tagSSRTREE *tree = InterfOf(a)->get_ipRefdGlobs();
        tagBV *symbols = BvAllocPbv(POOL_8);
        symbols->pool = POOL_8;
        SsrTreePopulateBvSyms(tree, symbols);
        tagCALLGRAPHNODE *from = b->info;
        tree = SsrTreeAddTreeToTree(tree, symbols, from->bui.get_ipRefdGlobs(), POOL_8);
        InterfOf(a)->set_ipRefdGlobs(tree);
        SbvFree(symbols);
    }

    if (InterfOf(a)->get_ipSafeGlobalNotKilled() && !InterfOf(b)->get_ipSafeGlobalNotKilled()) {
        a->info->bui.set_ipSafeGlobalNotKilled(false);
        if (InterfOf(a)->get_ipKilledSafeGlobs())
            a->info->bui.set_ipKilledSafeGlobs(0);
    } else if (InterfOf(a)->get_ipSafeGlobalNotKilled() && InterfOf(b)->get_ipKilledSafeGlobs()) {
        tagSSRTREE *tree = InterfOf(a)->get_ipKilledSafeGlobs();
        tagBV *symbols = BvAllocPbv(POOL_8);
        symbols->pool = POOL_8;
        SsrTreePopulateBvSyms(tree, symbols);
        tagCALLGRAPHNODE *from = b->info;
        tree = SsrTreeAddTreeToTree(tree, symbols, from->bui.get_ipKilledSafeGlobs(), POOL_8);
        InterfOf(a)->set_ipKilledSafeGlobs(tree);
        SbvFree(symbols);
    }

    if (InterfOf(a)->get_ipSafeGlobalNotRefd() && !InterfOf(b)->get_ipSafeGlobalNotRefd()) {
        a->info->bui.set_ipSafeGlobalNotRefd(false);
        if (InterfOf(a)->get_ipRefdSafeGlobs())
            BottomUpInformation::SetRefdSafeGlobs(a, 0);
    } else if (InterfOf(a)->get_ipSafeGlobalNotRefd() && InterfOf(b)->get_ipRefdSafeGlobs()) {
        tagSSRTREE *tree = InterfOf(a)->get_ipRefdSafeGlobs();
        tagBV *symbols = BvAllocPbv(POOL_8);
        symbols->pool = POOL_8;
        SsrTreePopulateBvSyms(tree, symbols);
        tagCALLGRAPHNODE *from = b->info;
        tree = SsrTreeAddTreeToTree(tree, symbols, from->bui.get_ipRefdSafeGlobs(), POOL_8);
        BottomUpInformation::SetRefdSafeGlobs(a, tree);
        SbvFree(symbols);
    }

    if (InterfOf(a)->get_ipNoGlobalStateMods() && !InterfOf(b)->get_ipNoGlobalStateMods())
        a->info->bui.set_ipNoGlobalStateMods(false);
    if (InterfOf(a)->get_ipNoGlobalStateRefs() && !InterfOf(b)->get_ipNoGlobalStateRefs())
        a->info->bui.set_ipNoGlobalStateRefs(false);
    if (InterfOf(a)->get_ipHasOnlyCanCseIntrinsics() && !InterfOf(b)->get_ipHasOnlyCanCseIntrinsics())
        a->info->bui.set_ipHasOnlyCanCseIntrinsics(false);
}
