// build: ltcg /Ob1
// Ends the bottom-up pass: adds the effects of address-taken functions to the conservative summary and clears entries that cannot be tracked.
struct tagCALLGRAPHNODE;
struct tagMOD {
    int field_0;
    int field_4;
    char field_8[0x10];
    int field_18;
    int field_1c;
    char field_20[0x368];
    unsigned char field_388;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    int field_0;
    const char *name;               // 0x04
    tagMOD *mod;                    // 0x08
    tagSYMBOL *segment;             // 0x0c
    char field_10[0x10];
    unsigned flags;                 // 0x20
    char field_24[0x10];
    unsigned char storage;          // 0x34
    char field_35[6];
    unsigned bits;                  // 0x3b
    char field_3f[0x19];
    tagCALLGRAPHNODE *entry;        // 0x58
    unsigned field_5c;              // 0x5c
    char field_60[0x20];
    tagSYMBOL *nextEntry;           // 0x80
    char field_84[0x2a];
    unsigned field_ae;              // 0xae
};
#pragma pack(pop)
class ValidateNoWorkerWrite;
class ValidateNoWorkerAccess;
template<class T, class V> class AccessControlled { public: T value; };
struct tagBV;
struct tagSSRTREE {
    tagBV *reads;
    tagBV *writes;
};
struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *symbol;
};
#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char field_0[0x96];
    tagSSRTREE *unaliased;          // 0x96
};
#pragma pack(pop)
enum tagMEMPOOL { POOL_WPA = 0x13 };
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag, NoCodeGenPass, WpaBUPass;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Eentry_list;
extern AccessControlled<tagSYMLIST *, ValidateNoWorkerAccess> WpaEntryPointsBeingAddrTaken;
extern AccessControlled<tagSSRTREE *, ValidateNoWorkerWrite> WpaRefConservativeSummarySideEffect, WpaModConservativeSummarySideEffect;
void PogoBottomUpExit(tagSYMLIST **list);
void WpaSbvOrDestructive(tagBV **to, tagBV *from);
int WpaEntryHasUnknownUnaliasedSideEffect(tagSYMBOL *sym);
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
__declspec(noinline) int WpaEntryIsInWPAScope(tagSYMBOL *sym)
{
    if (!Ltcg.value || !sym || sym->storage != 4 || !(sym->bits & 0x8000))
        return 0;
    unsigned storage = (sym->bits >> 5) & 15;
    if (storage != 5 && storage != 3)
        return 0;
    return 1;
}
__declspec(noinline) tagCALLGRAPHNODE *WpaChkEntryCG(tagSYMBOL *sym)
{
    if (Ltcg.value && WpaEntryIsInWPAScope(sym))
        return sym->entry;
    return 0;
}
__declspec(noinline) tagBV *WpaGetEntryUnaliasedGlobalsAccessed(tagSYMBOL *sym, int writes)
{
    tagCALLGRAPHNODE *node = WpaChkEntryCG(sym);
    if (node) {
        tagSSRTREE *effects = node->unaliased;
        if (writes)
            return effects->writes;
        return effects->reads;
    }
    return 0;
}
int WpaEntryIsTrackable(tagSYMBOL *sym);
void WpaClearEntryConstGlobInfo(tagSYMBOL *sym);
void freemem(tagMEMPOOL pool);

static __forceinline tagBV *Accessed(tagSYMBOL *sym, int writes) { __assume(sym != 0); return WpaGetEntryUnaliasedGlobalsAccessed(sym, writes); }
static __forceinline int HasEffects(tagCALLGRAPHNODE *node) { return node->unaliased->writes && node->unaliased->reads; }
// @ 0x101376c0 forced 0,2,4,5,18,6,7,8,9,11,13,16,17,14,15,19,1,10,12/3; shrinkwrap off; reg node$1 ecx
void WpaBottomUpExit(tagSYMLIST **list)
{
    if (PogoMasterFlag.value)
        PogoBottomUpExit(list);
    for (tagSYMLIST *taken = WpaEntryPointsBeingAddrTaken.value;; taken = taken->next) {
        if (!taken)
            break;
        tagBV *writes = Accessed(taken->symbol, 1);
        tagBV *reads = Accessed(taken->symbol, 0);
        WpaSbvOrDestructive(&WpaModConservativeSummarySideEffect.value->writes, writes);
        WpaSbvOrDestructive(&WpaRefConservativeSummarySideEffect.value->writes, reads);
    }
    for (tagSYMBOL *sym = Eentry_list.value;; sym = sym->nextEntry) {
        if (!sym)
            break;
        if ((sym->field_5c & 0x20) && !(sym->mod->field_388 & 4)) {
            if (WpaEntryHasUnknownUnaliasedSideEffect(sym)) {
                if (!WpaModConservativeSummarySideEffect.value->writes)
                    sym->entry->unaliased->writes = 0;
                if (!WpaRefConservativeSummarySideEffect.value->writes)
                    sym->entry->unaliased->reads = 0;
            }
            tagCALLGRAPHNODE *node;
            if (!WpaEntryIsTrackable(sym) || (node = sym->entry, !node->unaliased->writes) || !node->unaliased->reads)
                WpaClearEntryConstGlobInfo(sym);
        }
    }
    WpaBUPass.value = 0;
    freemem(POOL_WPA);
    NoCodeGenPass.value = 0;
}
