// Whether a call to the symbol may have side effects that the SSA pass must respect.
#include "accessors.h"
#include "context.h"
static __forceinline int Bit(unsigned flags, int at)
{
    int found = flags >> at & 1;
    if (found)
        found = 1;
    return found;
}
class BottomUpInformation {
    bool CanReadRealValue();
public:
    static __forceinline int *Calls(struct tagFUNCINFO *info);
    char field_0[0x1c];
    int *calls;
    char field_20[0x19];
    unsigned char flags_39;
    char field_3a;
    unsigned char field_3b_0 : 1;
    bool writesMemory : 1;
    bool get_hasNoIEEE();
    __forceinline bool get_inlined();
    __forceinline int *get_calls() { return CanReadRealValue() ? calls : 0; }
    __forceinline bool get_writesMemory() { return CanReadRealValue() ? writesMemory : false; }
};
struct tagCALLGRAPHNODE { char field_0[0x28]; unsigned id; };
struct tagFUNCINFO {
    int field_0;
    tagCALLGRAPHNODE *node;
    char field_8[0x48];
    BottomUpInformation bu;
};
struct tagSYMBOL;
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x34];
    unsigned char storage;
    char field_35[6];
    unsigned bits;
    char field_3f[0x19];
    tagFUNCINFO *info;
    unsigned field_5c;
};
#pragma pack(pop)
struct NodeEntry {
    NodeEntry *next;
    tagCALLGRAPHNODE *node;
    int field_8;
    unsigned char flags;
};
struct tagFUNC { char field_0[0x20]; unsigned flags; };
static __forceinline bool IsKind(unsigned char kind, int wanted) { return kind == wanted; }
class MTDependencyGraph { public: char field_0[8]; bool active; __forceinline bool IsActive() const { bool copy = active; __assume(copy != 2); return copy; } };
class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
extern AccessControlled<MTDependencyGraph *, ValidateNoWorkerWrite> g_MTDependencyGraph;
enum FPMOperation { FPM_0 };
unsigned char FPMOperationIsAllowed(FPMOperation);
CHECKED_READ(field_dcf8)
static __forceinline CContext *State()
{
    CContext *state = &tlsContext;
    __assume(state != (CContext *)4);
    return state;
}
static __forceinline NodeEntry *FindNode(CContext *state, tagCALLGRAPHNODE *node)
{
    NodeEntry *entry = ((NodeEntry **)state->symbolMap)[node->id & 0x3ff];
    while (entry && entry->node != node)
        entry = entry->next;
    return entry;
}
// Whether the call graph node may be looked at from this thread, and then its flag.
static __forceinline int NodeIsReady(CContext *state, tagCALLGRAPHNODE *node)
{
    NodeEntry *entry = FindNode(state, node);
    return entry ? entry->flags >> 1 & 1 : 0;
}
static __forceinline bool Inlined(tagFUNCINFO *info)
{
    if (!State()->tls_dd00) {
        tagCALLGRAPHNODE *node = info->node;
        CContext *state = &tlsContext;
        if (!state || !state->tls_6ec || (g_MTDependencyGraph.value->IsActive() && (((tagFUNC *)state->funcSymbol)->flags & 0x400000)) || NodeIsReady(state, node))
            return (unsigned char)(info->bu.flags_39 >> 7);
    }
    return false;
}
__forceinline int *BottomUpInformation::Calls(tagFUNCINFO *info) { return info->bu.CanReadRealValue() ? info->bu.calls : 0; }
static __forceinline BottomUpInformation *Bu(tagFUNCINFO *info)
{
    BottomUpInformation *bu = &info->bu;
    __assume(bu != (BottomUpInformation *)4);
    return bu;
}
class Tuple { public: static int QueryCallSsrSideEffect(tagSYMBOL *); };
CHECKED_READ(info)
// @ 0x1010ad40 forced 0,1,2,3,4,5,6,7,8,9,10,12,13,15,16,18,31,32,19,20,22,23,24,25,26,27,28,30,11,17,14,21/29
int Tuple::QueryCallSsrSideEffect(tagSYMBOL *sym)
{
    if (!CGnodes.value || State()->tls_dd00 || sym->storage != 4 || !Bit(sym->bits, 15))
        return 1;
    tagFUNCINFO *info = sym->info;
    if (!Inlined(info))
        return 1;
    if (*BottomUpInformation::Calls(info) != 0)
        return 1;
    if ((sym->bits & 0x8000) && sym->info && sym->info->bu.get_writesMemory())
        return 1;
    if (FPMOperationIsAllowed((FPMOperation)0x1d) && !Read_info(sym)->bu.get_hasNoIEEE())
        return 1;
    return sym->field_5c >> 17 & 1;
}
