// build: ltcg
#include "callgraph.h"
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
class rwlock;
template<class T, rwlock *&Lock> class LockedAccess { public: T value; };
class CLinkData { public: void *AllocBuffer(int); };
struct tagMOD {
    char field_0[0x2d8];
    unsigned __int64 id;
};
#pragma pack(push, 1)
struct SymbolBase {
    char field_0[0x4e];
    unsigned key;
};
struct LinkEntry {
    unsigned __int64 module;
    unsigned key;
};
#pragma pack(pop)
struct tagSYMBOL {
    char field_0[8];
    tagMOD *module;
    SymbolBase *base;
    char field_10[0x26];
    unsigned char flags_36;
    char field_37[0x25];
    unsigned char flags_5c;
};
struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *symbol;
};
struct _tag_NSYMLIST {
    unsigned count;
    tagSYMLIST *head, *tail;
    unsigned pool;
};
extern rwlock *LtcgNonICFCandidateLock;
extern LockedAccess<tagSYMLIST *, LtcgNonICFCandidateLock> LtcgNonICFCandidateList;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> EntryOrderList;
// The linked caller reuses ECX and EDX across the membership test.
__declspec(noinline) int Contains(_tag_NSYMLIST *list, tagSYMBOL *symbol)
{
    for (tagSYMLIST *p = list->head; p; p = p->next)
        if (p->symbol == symbol)
            return 1;
    return 0;
}
void InsertSymbol(_tag_NSYMLIST *, tagSYMBOL *);
unsigned PogoCgGenerateLTCGOrderList();
void CgReverseOrderList();

static __forceinline bool Include(tagSYMBOL *sym)
{
    unsigned char flag = (sym->flags_36 >> 1) & 1;
    __assume(flag <= 1);
    return flag && (sym->flags_5c & 2);
}

static __forceinline void Emit(LinkEntry *&out, tagSYMBOL *sym)
{
    out->module = sym->module->id;
    out->key = sym->base->key;
    ++out;
}

// @ 0x10199350 forced 0,2,7,3,4,5,6,8,13,9,10,11,12,14,1
void LtcgGetOrderList(void *data)
{
    unsigned count = 0;
    if (PogoMasterFlag.value == 2)
        count = PogoCgGenerateLTCGOrderList();
    else {
        CgReverseOrderList();
        for (tagCALLGRAPHNODE *n = EntryOrderList.value; n; n = n->next_18)
            if (Include(n->symbol))
                ++count;
    }
    LinkEntry *out = (LinkEntry *)((CLinkData *)data)->AllocBuffer(count * sizeof(LinkEntry));
    for (tagCALLGRAPHNODE *n = EntryOrderList.value; n; n = n->next_18)
        if (Include(n->symbol))
            Emit(out, n->symbol);
}

// @ 0x100f7750 forced 0,5,10,11/1,2,3,4,6,7,8,9; frame align on; reg data ebx
void LtcgGetNonICFCandidateList(void *data)
{
    _tag_NSYMLIST list = { 0, 0, 0, 8 };
    for (tagSYMLIST *n = LtcgNonICFCandidateList.value; n; n = n->next)
        if (!Contains(&list, n->symbol))
            InsertSymbol(&list, n->symbol);
    tagSYMLIST *head = list.head;
    LinkEntry *out = (LinkEntry *)((CLinkData *)data)->AllocBuffer(list.count * sizeof(LinkEntry));
    for (tagSYMLIST *n = head; n; n = n->next)
        if (Include(n->symbol))
            Emit(out, n->symbol);
}

// Model CodeGenCore's list handoff and pool cleanup in this single-file link.
enum tagMEMPOOL { CandidatePool = 30 };
void freemem(tagMEMPOOL);
void FinishCandidateList(CLinkData *data)
{
    LtcgGetNonICFCandidateList(data);
    freemem(CandidatePool);
}
