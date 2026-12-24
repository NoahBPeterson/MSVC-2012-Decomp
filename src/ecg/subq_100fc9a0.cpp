// build: ltcg /Ob1 /EHs-c-
// @ 0x100fc9a0 forced 0,1,2,10,3,4,11,12,13,14,15,20,21,22,23,28,25,26,27,29,24,5,6,7,9,8,16,17,18,19; counts entry=1000 bi@29.0=0:0:0 bi@133.0=0:0:0 fill; speed off; reg _callee$1#1 ecx; reg t390 eax
// ECGBuildExtendedCallGraph (ecg.obj): starts from a list of entry points and adds the functions they can reach, over
// direct calls, virtual calls and the virtual functions of the classes whose constructors are reached.
#include "pool.h"

struct tagBV {
    void *head;
    signed char pool;
};
struct tagCALLGRAPHNODE;
struct tagSYMBOL {
    char field_0[0x50];
    unsigned char functionKind;     // +0x50
    char field_51[7];
    tagCALLGRAPHNODE *node;         // +0x58
};
struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *sym;
};

// A virtual call whose target waits for the constructor of its class to be reached.
struct VirtualCall {
    tagCALLGRAPHNODE *caller;
    tagSYMBOL *target;
    unsigned short site;
    VirtualCall *next;
};
struct tagRICHTYPE {
    unsigned long id;
    char field_4[0x20];
    VirtualCall *pending;           // +0x24
};

#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;
    tagSYMBOL *symbol;
    char field_8[0x88];
    unsigned mark : 31;             // +0x90
    unsigned markFlag : 1;
    char field_94[0x1f];
    unsigned char flags;            // +0xb3
    char field_b4[0x48];
    unsigned state;                 // +0xfc: 4, reached; 8, reached only as a constructor
};
#pragma pack(pop)

struct WorkItem {
    tagSYMBOL *sym;
    int notConstructed;
};

// The library's list, with the members this function uses. The short ones are inlined in the original, although it was
// built with a profile; the library's own text does not ask for that.
namespace std {
struct _Iterator_base0 {};
template <class T> struct _List_simple_types;
template <class Types> class _List_val;
template <class T> struct ListNode {
    ListNode *next, *prev;
    T value;
};
template <class Val, class Base = _Iterator_base0> class _List_unchecked_const_iterator {
public:
    void *node;
    __forceinline _List_unchecked_const_iterator(void *n) : node(n) {}
};
template <class Val> class _List_const_iterator : public _List_unchecked_const_iterator<Val> {
public:
    __forceinline _List_const_iterator(void *n) : _List_unchecked_const_iterator<Val>(n) {}
};
template <class Val> class _List_iterator : public _List_const_iterator<Val> {
public:
    __forceinline _List_iterator(void *n) : _List_const_iterator<Val>(n) {}
};
template <class T, class Alloc> class list {
public:
    typedef _List_val<_List_simple_types<T> > Val;
    typedef _List_iterator<Val> iterator;
    typedef _List_const_iterator<Val> const_iterator;
    typedef _List_unchecked_const_iterator<Val> _Unchecked_const_iterator;

    ListNode<T> *head;
    unsigned size;

    __declspec(noinline) bool empty() const { return size == 0; }
    // With this body the link knows that the call does not keep the address of its result.
    __declspec(noinline) iterator erase(const_iterator where)
    {
        ListNode<T> *n = (ListNode<T> *)where.node;
        ListNode<T> *next = n->next;
        n->prev->next = next;
        next->prev = n->prev;
        --size;
        return iterator(next);
    }
    template <class V> void _Insert(_Unchecked_const_iterator, V &&);
    __forceinline iterator begin() { return iterator(head->next); }
    __forceinline T &front() { return head->next->value; }
    __forceinline void pop_front() { erase(begin()); }
    __forceinline void push_back(T &&value) { _Insert(_Unchecked_const_iterator(head), static_cast<T &&>(value)); }
};
}
typedef std::list<WorkItem, UTCPoolAllocator<41, WorkItem> > WorkList;

enum tagMEMPOOL { GraphPool = 8, WorkPool = 41, CalleePool = 42 };

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled {
public:
    T value;
    __forceinline operator T() const { return value; }
};
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;

template <int Pool, class T> T *Allocate();
tagBV *BvAllocPbv(tagMEMPOOL pool);
unsigned char SbvTestAndSetBit(tagBV *, unsigned long);
void SbvFree(tagBV *);
void freemem(tagMEMPOOL pool);
void ECGAddToWorkList(WorkList &, tagSYMBOL *, int);
void ECGProcessDirectCalls(tagCALLGRAPHNODE *, WorkList &);
void ECGBuildVirtualCalleeMap(tagCALLGRAPHNODE *, WorkList &, tagBV *, VirtualCall *&);
tagRICHTYPE *ClassOf(tagSYMBOL *);
tagCALLGRAPHNODE *ECGGetFunctionSymbolNode(tagSYMBOL *);
void ECGAddTemporaryVirtualCallee(tagCALLGRAPHNODE *, tagCALLGRAPHNODE *, tagSYMBOL *, unsigned short);
void ECGAddUnknownVirtualCallee(tagCALLGRAPHNODE *, unsigned short);
tagRICHTYPE *ECGIsBaseClassConstructorVftableCandidate(tagSYMBOL *, tagBV *);
void ECGUpdateConstructorVftableCallTargets(tagCALLGRAPHNODE *, tagRICHTYPE *);
void ECGUniqueizeVirtualCallees(tagCALLGRAPHNODE *);
void ECGInvasionAnalysisPartOne();

// Defined here so that the link knows that the call keeps edx.
__declspec(noinline) int IsConstructor(tagSYMBOL *function)
{
    return (function->functionKind & 0x7f) == 1;
}

void ECGBuildExtendedCallGraph(tagSYMLIST *entryPoints)
{
    tagBV *constructed = BvAllocPbv(WorkPool);
    constructed->pool = WorkPool;
    WorkList *worklist = Allocate<41, WorkList>();
    VirtualCall *freeCalls = 0;

    for (tagCALLGRAPHNODE *node = CGnodes; node; node = node->next) {
        node->state &= ~0xc;
        node->mark = 0;
    }
    for (; entryPoints; entryPoints = entryPoints->next)
        ECGAddToWorkList(*worklist, entryPoints->sym, 0);

    while (!worklist->empty()) {
        WorkItem item = worklist->front();
        worklist->pop_front();
        tagCALLGRAPHNODE *node = item.sym->node;
        if (!item.notConstructed && IsConstructor(item.sym)) {
            tagRICHTYPE *type = ClassOf(item.sym);
            if (!SbvTestAndSetBit(constructed, ClassOf(item.sym)->id)) {
                VirtualCall *last = 0;
                for (VirtualCall *call = type->pending; call; call = call->next) {
                    last = call;
                    tagCALLGRAPHNODE *callee = ECGGetFunctionSymbolNode(call->target);
                    if (callee) {
                        ECGAddTemporaryVirtualCallee(call->caller, callee, call->target, call->site);
                        if (!(callee->state & 0xc)) {
                            WorkItem next;
                            next.sym = callee->symbol;
                            next.notConstructed = 0;
                            worklist->push_back(static_cast<WorkItem &&>(next));
                        }
                    } else {
                        ECGAddUnknownVirtualCallee(call->caller, call->site);
                    }
                }
                if (last) {
                    last->next = freeCalls;
                    VirtualCall *first = type->pending;
                    type->pending = 0;
                    freeCalls = first;
                }
            }
        }
        if (node->state & 0xc)
            continue;
        node->state = (node->state & ~8) | 4;
        if (node->flags & 8)
            continue;
        ECGProcessDirectCalls(node, *worklist);
        ECGBuildVirtualCalleeMap(node, *worklist, constructed, freeCalls);
        freemem(GraphPool);
    }

    freemem(GraphPool);
    freemem(CalleePool);
    for (tagCALLGRAPHNODE *node = CGnodes; node; node = node->next) {
        tagRICHTYPE *type = ECGIsBaseClassConstructorVftableCandidate(node->symbol, constructed);
        if (type) {
            ECGUpdateConstructorVftableCallTargets(node, type);
            freemem(GraphPool);
        }
    }
    SbvFree(constructed);
    for (tagCALLGRAPHNODE *node = CGnodes; node; node = node->next) {
        ECGUniqueizeVirtualCallees(node);
        freemem(GraphPool);
    }
    freemem(WorkPool);
    ECGInvasionAnalysisPartOne();
    freemem(GraphPool);
}
