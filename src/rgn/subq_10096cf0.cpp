// Builds the EH region tree from a function's try/except/finally/filter/catch tuples and stamps each tuple's region.
// build: ltcg /O2 /Ob1
#include "tuple.h"

// Keeps the root region from being forwarded over the store through it: the original loads it again.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

enum REGIONKIND { RK_FUNCTION = 2, RK_TRY, RK_EXCEPT, RK_FINALLY, RK_FILTER, RK_CATCH = 8 };
struct tagLOCBLK {
    short id;                                       // 0x00
    char field_2[6];
    tagLOCBLK *parent;                              // 0x08
    tagLOCBLK *next;                                // 0x0c
};
struct tagREGIONLIST;
struct HandlerInfo;
struct tagREGION {
    int id;                                         // 0x00
    REGIONKIND kind;                                // 0x04
    Tuple *start;                                   // 0x08
    tagREGIONLIST *children;                        // 0x0c
    tagREGION *parent;                              // 0x10
    unsigned attributes;                            // 0x14
    char field_18[8];
    union { HandlerInfo *info; tagFUNC *function; Tuple *infoTuple; };  // 0x20
    int tryKind;                                    // 0x24
    char field_28[0x1c];
    unsigned flags;                                 // 0x44
};
struct Block {
    char field_0[0x1c];
    Tuple *first, *last;
};
struct Graph {
    Block *entry, *exit;
};
struct tagFUNC {
    char field_0[8];
    Graph *graph;                                   // 0x08
    char field_c[0x1c];
    tagLOCBLK *locBlks;                             // 0x28
    tagREGION *root;                                // 0x2c
    tagREGIONLIST *regions;                         // 0x30
};
struct ThreadState {
    char pad_0[0xdcf4];
    int wvm;                                        // 0xdcf4
    char pad_dcf8[0x113f8 - 0xdcf8];
    tagREGION *root;                                // 0x113f8
    tagREGION *current;                             // 0x113fc
    tagFUNC *function;                              // 0x11400
    char pad_11404[0x123f4 - 0x11404];
    int managed;                                    // 0x123f4
};
// Defined here, so that the link puts it at the start of the thread block.
__declspec(thread) ThreadState tls_0;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

tagREGION *RgnMakeRegion(REGIONKIND, Tuple *, int, tagREGION *);
void RgnCreateAndPushTry(int id, Tuple *start);
void RgnCreateAndPushExcept(int id, Tuple *start);
void RgnCreateAndPushFinally(int id, Tuple *start);
void RgnCreateAndPushFilter(int id, Tuple *start);
void RgnCreateAndPushCatch(int id, Tuple *start);
void RgnSetParentLocBlkSet(tagFUNC *func, tagLOCBLK *locBlk, short parent);

// The callees below are kept as calls; their bodies tell the link which arguments they read and which registers
// they leave alone.
__declspec(noinline) void Tuple::set_region(tagREGION *r)
{
    region = tls_0.managed ? 0 : r;
}

__declspec(noinline) void RgnPopCatch(int, Tuple *)
{
    tls_0.current = tls_0.current->parent;
}

__declspec(noinline) void RgnPopTry(int, Tuple *end)
{
    if (end->opcode == 0x57f)
        tls_0.current = tls_0.current->parent;
}

__declspec(noinline) void RgnPopExcept(Tuple *)
{
    tls_0.current = tls_0.current->parent;
    if (tls_0.current->flags & 2)
        tls_0.current = tls_0.current->parent;
}

__declspec(noinline) void RgnPopFilter(int)
{
    tls_0.current = tls_0.current->parent;
    if (tls_0.current->flags & 1)
        tls_0.current = tls_0.current->parent;
}

__declspec(noinline) void RgnPopFinally(Tuple *)
{
    tls_0.current = tls_0.current->parent;
    tls_0.current = tls_0.current->parent;
}

static __forceinline void RgnCreateAndPushRoot(tagFUNC *f)
{
    tls_0.function = f;
    tls_0.root = RgnMakeRegion(RK_FUNCTION, 0, 0, 0);
    tls_0.root->function = f;
    _ReadWriteBarrier();
    tls_0.current = tls_0.root;
}

static __forceinline unsigned OpcodeOf(Tuple *t)
{
    __assume(t != 0);
    return t->opcode;
}

static __forceinline unsigned short IntrinOf(Tuple *t)
{
    __assume(t != 0);
    return t->intrinNum;
}

static __forceinline void SetRegion(Tuple *t, tagREGION *r)
{
    t->region = tls_0.managed ? 0 : r;
}

static __forceinline int LocBlksValid()
{
    return !tls_0.wvm || FWvmSafe.value;
}

// Walks the tuples and opens and closes a region at each try, handler and filter tuple (0x56d..0x57f). 0x598 and 0x599
// open and close a lexical block; the handlers remember the block they stand in. Every instruction and label gets the
// region that is current there, but for the closing tuples, which got the region they close.
// @ 0x10096cf0 forced 0,2,3,4,5,6,7,8,9,10,11,15,16,22,23,24,25,50,12,13,14,53,20,21,42,43,44,45,46,18,19,1,54,55,26,27,28,29,35,49,37,38,39,40,17,30,31,41,32,33,36,34,47,48,51,52/58,59,56,57,60; frame align on; counts entry=1000 fill L4=900/100 L13=1/100 vflags@1=2 v@1=1:90000,2:300,4:300,6:1,8:1,10:100,12:100,14:150,16:150,18:300,20:300,22:300,24:500,26:500 vflags@2=2 v@2=1:90000,2:300,4:300,6:200,8:200,10:200 L87#1=1000/5 L87#2=0/1 L87#3=0/1 L87#4=1/0 L89=1/3 L65#1=1/1 L65#2=1/0 L99=1000/1 L105=1000/1 L103=1/3 bi@105.0=0:0:0 bi@121.0=0:0:0; reg _f$1 ebx; prio t675 first; reg t675 edi; reg _p$1 ebx; reg _p$1#2 ebx; reg t640 eax; reg t639 edx; order 1 1 < 12 < 2 < 10 < 3 < 11 < 13 < 4; slot _filterNum$1$3689 -24; slot _finallyNum$1$3691 -16
void RgnCreateRegionTree(tagFUNC *f)
{
    int scope = 1;
    tagLOCBLK *locBlk = f->locBlks;
    if (LocBlksValid()) {
        for (; locBlk; locBlk = locBlk->next)
            locBlk->parent = 0;
    }
    tls_0.root = 0;
    tls_0.current = 0;
    f->regions = 0;
    int tryNum = 0, filterNum = 0, exceptNum = 0, finallyNum = 0, catchNum = 0;
    RgnCreateAndPushRoot(f);
    for (Tuple *t = f->graph->entry->first; t; t = t->next) {
        switch (OpcodeOf(t)) {
        case 0x56d:
        case 0x57d:
            RgnCreateAndPushTry(++tryNum, t);
            break;
        case 0x56e:
            t->set_region(tls_0.current);
            RgnPopTry(tryNum--, t);
            break;
        case 0x56f:
            RgnCreateAndPushFinally(++finallyNum, t);
            RgnSetParentLocBlkSet(f, locBlk, scope);
            break;
        case 0x570:
            finallyNum--;
            t->set_region(tls_0.current);
            RgnPopFinally(t);
            break;
        case 0x571:
            RgnCreateAndPushExcept(++exceptNum, t);
            break;
        case 0x572:
            exceptNum--;
            t->set_region(tls_0.current);
            RgnPopExcept(t);
            break;
        case 0x573:
            RgnCreateAndPushFilter(++filterNum, t);
            RgnSetParentLocBlkSet(f, locBlk, scope);
            break;
        case 0x575:
            filterNum--;
            t->set_region(tls_0.current);
            RgnPopFilter(filterNum);
            break;
        case 0x57e: {
            if (tls_0.current->kind == RK_CATCH)
                RgnPopCatch(catchNum--, t);
            RgnCreateAndPushCatch(++catchNum, t);
            RgnSetParentLocBlkSet(f, locBlk, scope);
            tagREGION *region = tls_0.current;
            Tuple *p = Tuple::FindPrevLabelOrInstr(t);
            while (p->kind == KIND_LABEL) {
                p->set_region(region);
                p = Tuple::FindPrevLabelOrInstr(p);
            }
            break;
        }
        case 0x57f: {
            tagREGION *region = tls_0.current->parent->parent;
            Tuple *p = Tuple::FindPrevLabelOrInstr(t);
            while (p->kind == KIND_LABEL || p->kind == 0x14 && p->opcode == 0x58f) {
                p->set_region(region);
                p = Tuple::FindPrevLabelOrInstr(p);
            }
            t->set_region(tls_0.current);
            RgnPopCatch(catchNum--, t);
            RgnPopTry(tryNum--, t);
            break;
        }
        case 0x598:
            if (LocBlksValid() && t->field_2c) {
                if (!((tagLOCBLK *)t->field_2c)->parent)
                    ((tagLOCBLK *)t->field_2c)->parent = locBlk;
                locBlk = (tagLOCBLK *)t->field_2c;
                scope++;
            }
            break;
        case 0x599:
            if (LocBlksValid() && t->field_2c)
                scope--;
            break;
        }
        if (t->kind == 0x12 && (IntrinOf(t) == 0xb94 || IntrinOf(t) == 0xb97 || IntrinOf(t) == 0xb95))
            tls_0.current->attributes |= 1;
        if (t->flags & TUPLE_IS_INSTR) {
            switch (OpcodeOf(t)) {
            case 0x56e:
            case 0x570:
            case 0x572:
            case 0x575:
            case 0x57f:
                break;
            default:
                tagREGION *region = tls_0.current;
                if (tls_0.managed)
                    region = 0;
                t->region = region;
            }
        } else if (t->kind == KIND_LABEL) {
            tagREGION *region = tls_0.current;
            if (tls_0.managed)
                region = 0;
            t->region = region;
        }
    }
    f->root = tls_0.root;
}
