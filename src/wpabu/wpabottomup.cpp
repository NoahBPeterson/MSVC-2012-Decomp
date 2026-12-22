// Runs the bottom-up whole-program pass over every entry point, leaving the marked ones for a second round.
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
template<class T, class V> class AccessControlled { public: T value; };
struct tagSYMLIST;
#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;
    char field_4[0xf8];
    unsigned flags;                 // 0xfc
};
#pragma pack(pop)
enum tagMEMPOOL { POOL_TYPES = 0x27 };
namespace TypeSystem {
class Builder { public: void __thiscall DestroyTypes(); };
int DoTypeOptimizations();
void ClearAggregateTypeExtensions();
extern AccessControlled<Builder *, ValidateNoWorkerWrite> builder;
}
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Eentry_list;
extern __declspec(thread) tagSYMBOL *tls_dd24;
void WpaBottomUpEnter();
void WpaBottomUpCore(tagSYMBOL *sym, tagSYMBOL *unused);
void WpaBottomUpExit(tagSYMLIST **list);
void ResetContext();
int ECGComplexityExceedsThreshold();
void ECGBuildExtendedCallGraph();
void freemem(tagMEMPOOL pool);

// @ 0x10136490 forced 0,1,2,3,4,5,7,8,9,14,15,16,17,19,6/10,11,12,13,18; conv ?WpaBottomUpCore@@YIXPAUtagSYMBOL@@0@Z dead=1; frame align pad
void WpaBottomUp(tagSYMLIST **list)
{
    int postponed = 0;
    WpaBottomUpEnter();
    for (tagCALLGRAPHNODE *node = CGnodes.value; node; node = node->next)
        node->flags &= ~0xc;
    tagSYMBOL *next;
    for (tagSYMBOL *sym = Eentry_list.value; sym; sym = next) {
        ResetContext();
        tls_dd24 = sym;
        next = sym->nextEntry;
        if (sym->bits & 0x20000)
            postponed = 1;
        else
            WpaBottomUpCore(sym, 0);
    }
    if (postponed) {
        for (tagSYMBOL *sym = Eentry_list.value; sym; sym = next) {
            ResetContext();
            tls_dd24 = sym;
            next = sym->nextEntry;
            if (sym->bits & 0x20000)
                WpaBottomUpCore(sym, 0);
        }
    }
    if (TypeSystem::DoTypeOptimizations()) {
        if (!ECGComplexityExceedsThreshold()) {
            TypeSystem::ClearAggregateTypeExtensions();
            ECGBuildExtendedCallGraph();
        } else {
            TypeSystem::builder.value->DestroyTypes();
            freemem(POOL_TYPES);
        }
    }
    ResetContext();
    WpaBottomUpExit(list);
}
