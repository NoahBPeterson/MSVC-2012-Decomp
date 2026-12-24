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
    void set_ipKilledGlobs(tagSSRTREE *p) { if (CanWriteRealValue()) ipKilledGlobs = p; }
    void set_ipRefdGlobs(tagSSRTREE *p) { if (CanWriteRealValue()) ipRefdGlobs = p; }
    void set_ipKilledSafeGlobs(tagSSRTREE *p) { if (CanWriteRealValue()) ipKilledSafeGlobs = p; }
    void set_ipRefdSafeGlobs(tagSSRTREE *p) { if (CanWriteRealValue()) ipRefdSafeGlobs = p; }
    void set_ipRefDerefParamsBv(tagBV *p) { if (CanWriteRealValue()) ipRefDerefParamsBv = p; }
    void set_ipKillDerefParamsBv(tagBV *p) { if (CanWriteRealValue()) ipKillDerefParamsBv = p; }
};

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
tagSSRTREE *SsrTreeAddTreeToTree(tagSSRTREE *, tagBV *, tagSSRTREE *, tagMEMPOOL);

// @ 0x100f54c0 open 90% layout: the summary invalidation and the four tree updates are split between hot and cold blocks
void __fastcall MscMergeFuncInterf(tagSYMBOL *a, tagSYMBOL *b)
{
    if (!a->info->bui.get_ipRefDerefParamsBv())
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
        SbvFree(a->info->bui.get_ipRefDerefParamsBv());
        a->info->bui.set_ipRefDerefParamsBv(0);
        SbvFree(a->info->bui.get_ipKillDerefParamsBv());
        a->info->bui.set_ipKillDerefParamsBv(0);
        return;
    }
    SbvOr(a->info->bui.get_ipRefDerefParamsBv(), b->info->bui.get_ipRefDerefParamsBv());
    SbvOr(a->info->bui.get_ipKillDerefParamsBv(), b->info->bui.get_ipKillDerefParamsBv());

    if (a->info->bui.get_ipNoUnknownKills() && !b->info->bui.get_ipNoUnknownKills()) {
        a->info->bui.set_ipNoUnknownKills(false);
        if (a->info->bui.get_ipKilledGlobs())
            a->info->bui.set_ipKilledGlobs(0);
    } else if (a->info->bui.get_ipNoUnknownKills() && b->info->bui.get_ipKilledGlobs()) {
        tagSSRTREE *tree = a->info->bui.get_ipKilledGlobs();
        tagBV *symbols = BvAllocPbv(POOL_8);
        symbols->pool = POOL_8;
        SsrTreePopulateBvSyms(tree, symbols);
        tree = SsrTreeAddTreeToTree(tree, symbols, b->info->bui.get_ipKilledGlobs(), POOL_8);
        a->info->bui.set_ipKilledGlobs(tree);
        SbvFree(symbols);
    }

    if (a->info->bui.get_ipNoUnknownRefs() && !b->info->bui.get_ipNoUnknownRefs()) {
        a->info->bui.set_ipNoUnknownRefs(false);
        if (a->info->bui.get_ipRefdGlobs())
            a->info->bui.set_ipRefdGlobs(0);
    } else if (a->info->bui.get_ipNoUnknownRefs() && b->info->bui.get_ipRefdGlobs()) {
        tagSSRTREE *tree = a->info->bui.get_ipRefdGlobs();
        tagBV *symbols = BvAllocPbv(POOL_8);
        symbols->pool = POOL_8;
        SsrTreePopulateBvSyms(tree, symbols);
        tree = SsrTreeAddTreeToTree(tree, symbols, b->info->bui.get_ipRefdGlobs(), POOL_8);
        a->info->bui.set_ipRefdGlobs(tree);
        SbvFree(symbols);
    }

    if (a->info->bui.get_ipSafeGlobalNotKilled() && !b->info->bui.get_ipSafeGlobalNotKilled()) {
        a->info->bui.set_ipSafeGlobalNotKilled(false);
        if (a->info->bui.get_ipKilledSafeGlobs())
            a->info->bui.set_ipKilledSafeGlobs(0);
    } else if (a->info->bui.get_ipSafeGlobalNotKilled() && b->info->bui.get_ipKilledSafeGlobs()) {
        tagSSRTREE *tree = a->info->bui.get_ipKilledSafeGlobs();
        tagBV *symbols = BvAllocPbv(POOL_8);
        symbols->pool = POOL_8;
        SsrTreePopulateBvSyms(tree, symbols);
        tree = SsrTreeAddTreeToTree(tree, symbols, b->info->bui.get_ipKilledSafeGlobs(), POOL_8);
        a->info->bui.set_ipKilledSafeGlobs(tree);
        SbvFree(symbols);
    }

    if (a->info->bui.get_ipSafeGlobalNotRefd() && !b->info->bui.get_ipSafeGlobalNotRefd()) {
        a->info->bui.set_ipSafeGlobalNotRefd(false);
        if (a->info->bui.get_ipRefdSafeGlobs())
            a->info->bui.set_ipRefdSafeGlobs(0);
    } else if (a->info->bui.get_ipSafeGlobalNotRefd() && b->info->bui.get_ipRefdSafeGlobs()) {
        tagSSRTREE *tree = a->info->bui.get_ipRefdSafeGlobs();
        tagBV *symbols = BvAllocPbv(POOL_8);
        symbols->pool = POOL_8;
        SsrTreePopulateBvSyms(tree, symbols);
        tree = SsrTreeAddTreeToTree(tree, symbols, b->info->bui.get_ipRefdSafeGlobs(), POOL_8);
        a->info->bui.set_ipRefdSafeGlobs(tree);
        SbvFree(symbols);
    }

    if (a->info->bui.get_ipNoGlobalStateMods() && !b->info->bui.get_ipNoGlobalStateMods())
        a->info->bui.set_ipNoGlobalStateMods(false);
    if (a->info->bui.get_ipNoGlobalStateRefs() && !b->info->bui.get_ipNoGlobalStateRefs())
        a->info->bui.set_ipNoGlobalStateRefs(false);
    if (a->info->bui.get_ipHasOnlyCanCseIntrinsics() && !b->info->bui.get_ipHasOnlyCanCseIntrinsics())
        a->info->bui.set_ipHasOnlyCanCseIntrinsics(false);
}
