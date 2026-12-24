// @ 0x101139a0 forced 0,1,2,4,5,6,7,8,9,10,11,12,13,3,14,15,16,18,19,20,21,22,23,24,25,27,28,29,30,31,32,33,34,35,36,26,37,38,39,40,41,43,44,45,46,47,48,49,50,51,52,42,53,54,55,17; conv ?UWBuildEpilogUnwindCodes@@YIHPAUtagFUNC@@PAUtagWRAPRGN@@@Z dead=0; conv ?FgBuildFlowGraphMinimal@@YIXPAUtagFUNC@@_N@Z dead=1; frame align on; spill t439; spill k1; slot tv442 -8; slot _p$1 -12; prio _p$1 last; prio _entry$2 last; prio _root$1 last; reg t442 ebx; reg _entry$2 ecx; reg t438 edx

struct tagFUNC;
struct tagWRAPRGN;
struct tagWRAPLST;
struct tagFLOWGRAPH;
struct tagSYMBOL;
struct Handler {
    unsigned field_0;
    int kind;                // 0x04
    char field_8[0x40];
    tagFUNC *func;           // 0x48
};
struct HandlerList {
    Handler *handler;
    HandlerList *next;
};
struct RegionList {
    RegionList *next;
    tagWRAPRGN *region;
};
struct tagWRAPRGN {
    char field_0[0x14];
    tagWRAPLST *children;    // 0x14
};
struct tagWRAPLST {
    tagWRAPLST *next;
    tagWRAPRGN *region;
};
struct tagFUNC {
    tagSYMBOL *sym;          // 0x00
    int field_4;
    tagFLOWGRAPH *graph;     // 0x08
    char field_c[0x24];
    HandlerList *handlers;   // 0x30
    char field_34[0x78];
    unsigned field_ac;       // 0xac
    char field_b0[0xc];
    RegionList *regions;     // 0xbc
};

// The thread state; only the fields this function touches.
struct ThreadState {
    char field_0[0xdccc];
    tagFUNC *func;                          // 0xdccc
    char field_dcd0[0x1074c - 0xdcd0];
    int field_1074c;                        // 0x1074c
    char field_10750[0x123f4 - 0x10750];
    int singleFunction;                     // 0x123f4
};
extern __declspec(thread) ThreadState tls_0;

void UWExtendProlog(tagFUNC *);
void UWSetRunningCodeSize(tagFUNC *);
void UWBuildUnwindInfo(tagFUNC *);
void UWAttachPogoSeparatedCodeChain(tagFUNC *);
int UWBuildEpilogUnwindCodes(tagFUNC *, tagWRAPRGN *);
void UWBuildEpilogUnwindInfo(tagFUNC *, tagWRAPLST *);
void UWVerifyUnwindInfo(tagFUNC *);
void UWCleanup(tagFUNC *);
void FgBuildFlowGraphMinimal(tagFUNC *, bool);
int FgNumberBlocksHelper(tagFLOWGRAPH *, tagSYMBOL *, int);
void UWHandleShrinkWrapping(tagFUNC *);

// Steps from the root function to its funclets, in the order of its handler list.
static __forceinline tagFUNC *NextUnwindFunc(tagFUNC *func, tagFUNC *root, HandlerList *&entry)
{
    do {
        if (func == root)
            func = 0;
        else
            entry = entry->next;
        if (tls_0.singleFunction || !entry)
            break;
    } while (entry->handler->kind != 7 && entry->handler->kind != 8 && entry->handler->kind != 6 &&
             entry->handler->kind != 5);
    return entry && !tls_0.singleFunction ? entry->handler->func : 0;
}

void __fastcall UWCreateUnwindInfo(tagFUNC *root)
{
    UWExtendProlog(root);
    UWSetRunningCodeSize(root);

    HandlerList *entry = root->handlers;
    tagFUNC *saved = tls_0.func;
    tagFUNC *func = root;
    do {
        tls_0.func = func;
        UWBuildUnwindInfo(func);
        func = NextUnwindFunc(func, root, entry);
    } while (func);
    tls_0.func = saved;

    if (root->field_ac) {
        int old = tls_0.field_1074c;
        tls_0.field_1074c = 1;
        FgBuildFlowGraphMinimal(root, false);
        FgNumberBlocksHelper(root->graph, root->sym, 1);
        UWHandleShrinkWrapping(root);
        tls_0.field_1074c = old;
    } else {
        UWAttachPogoSeparatedCodeChain(root);
    }

    entry = root->handlers;
    saved = tls_0.func;
    func = root;
    do {
        tls_0.func = func;
        for (RegionList *p = func->regions; p; p = p->next) {
            tagWRAPRGN *region = p->region;
            UWBuildEpilogUnwindCodes(func, region);
            UWBuildEpilogUnwindInfo(func, region->children);
        }
        func = NextUnwindFunc(func, root, entry);
    } while (func);
    tls_0.func = saved;

    UWVerifyUnwindInfo(root);
    entry = root->handlers;
    saved = tls_0.func;
    func = root;
    do {
        tls_0.func = func;
        UWCleanup(func);
        func = NextUnwindFunc(func, root, entry);
    } while (func);
    tls_0.func = saved;
}
