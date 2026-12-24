// RgnCleanupInitialEh (rgn.obj): lowers the exception regions of a function and lists the ones that are left.
#include "tuple.h"

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };

struct tagREGIONLIST;
struct tagREGION {
    int id;                     // 0x00
    int kind;                   // 0x04
    Tuple *start;               // 0x08
    tagREGIONLIST *children;    // 0x0c
    tagREGION *parent;          // 0x10
    char field_14[0x18];        // 0x14
};

struct tagREGIONLIST {
    tagREGION *region;          // 0x00
    tagREGIONLIST *next;        // 0x04
};

struct Block {
    char field_0[0x1c];
    Tuple *first;               // 0x1c
    Tuple *last;                // 0x20
};
struct Graph {
    Block *entry;               // 0x00
    Block *exit;                // 0x04
};

struct tagFUNC {
    char field_0[8];
    Graph *graph;               // 0x08
    char field_c[0x20];
    tagREGION *root;            // 0x2c
    tagREGIONLIST *regions;     // 0x30
    char field_34[0x70];
    int field_a4;               // 0xa4
    char field_a8[0x10];
    int field_b8;               // 0xb8
    char field_bc[0x28];
    unsigned flags;             // 0xe4
};

// What a cleanup tuple's inline list points at: a target, whose reference counts
// the number of pending cleanups.
struct Reference {
    char field_0[0x2c];
    int *field_2c;              // 0x2c
};
struct Target {
    char field_0[0x34];
    Reference *reference;      // 0x34
};
struct CleanupInfo {
    int field_0;
    Target *target;            // 0x04
};

extern __declspec(thread) int tls_123f4;
extern __declspec(thread) int tls_dcf4;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

void __fastcall RgnPropagateRegionInfo(tagFUNC *func);
void __fastcall RgnTranslateTry(tagREGION *region);
void __fastcall RgnTranslateExcept(tagREGION *region);
void __fastcall RgnTranslateFinally(tagREGION *region);
void __fastcall RgnTranslateFilter(tagREGION *region);
void __fastcall RgnTranslateCatch(tagREGION *region);
void __fastcall RgnAllocateSEHSymbols(tagFUNC *func, int kind);
void __fastcall RgnSehOptConstraints(tagFUNC *func);
void __fastcall RgnCxxEhOptConstraints(tagFUNC *func);
void __fastcall RgnCleanupTransfer(tagFUNC *func, Tuple *t);
void __fastcall RgnCleanupNewStates(tagFUNC *func, Tuple *t);
Tuple *__fastcall RgnMdGenSehIntrin(Tuple *t, Tuple **funclet);

// The mask is kept in a local and handed on, as in the original: its test is an `and`, and it has a word in the frame.
static __forceinline int IsRegionTransfer(Tuple *t)
{
    int mask = (1 << t->kind) & 0xa0000;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline Target *TargetOf(CleanupInfo *info)
{
    __assume(info != 0);
    return info->target;
}
static __forceinline Reference *ReferenceOf(CleanupInfo *info)
{
    Target *target = TargetOf(info);
    __assume(target != 0);
    return target->reference;
}

// @ 0x101051e0 forced 0,1,15,2,3,4,5,6,9,14,7,8,16,18,22,23,24,25,26,27,29,42,43,28,30,41,38,39,40,36,37,35,13,31,32,33,34,10,12,17,19,11/20,21; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; conv ?RgnAllocateSEHSymbols@@YIXPAUtagFUNC@@H@Z dead=1; shrinkwrap off; reg _info$1 ecx
void __fastcall RgnCleanupInitialEh(tagFUNC *func)
{
    if (tls_123f4)
        return;
    func->field_a4 = 0;
    func->field_b8 = 0;
    RgnPropagateRegionInfo(func);
    tagREGIONLIST *rp = func->regions;
    while (rp) {
        tagREGION *region = rp->region;
        switch (region->kind) {
        case 3: RgnTranslateTry(region); break;
        case 4: RgnTranslateExcept(region); break;
        case 5: RgnTranslateFinally(region); break;
        case 6: RgnTranslateFilter(region); break;
        case 7: region->id = -1; break;
        case 8: RgnTranslateCatch(region); break;
        }
        rp = rp->next;
    }
    if (func->flags & 0x4000000)
        RgnAllocateSEHSymbols(func, 0);
    int safe = FWvmSafe.value;
    if ((func->flags & 0x4000000) && tls_dcf4 && !safe)
        RgnSehOptConstraints(func);
    else if ((func->flags & 0xa00000) && tls_dcf4 && !safe)
        RgnCxxEhOptConstraints(func);
    tagREGIONLIST *list = func->regions;
    list->region = func->root;
    Block *exitBlock = func->graph->exit;
    Tuple *end = exitBlock->last;
    Tuple *t = func->graph->entry->first->next;
    while (t != end) {
        Tuple *next = t->next;
        if (IsRegionTransfer(t)) {
            RgnCleanupTransfer(func, t);
        } else {
            switch (t->opcode) {
            case 0x553:
                if (t->intrinNum == 0xd7 || t->intrinNum == 0xd9 || t->intrinNum == 0xda) {
                    RgnMdGenSehIntrin(t, 0);
                    Tuple::Remove(t, 0);
                }
                break;
            case 0x56d: case 0x56f: case 0x571: case 0x573: case 0x57d: case 0x57e:
                list = list->next;
                list->region = (tagREGION *)t->region;
                break;
            case 0x56e: case 0x570: case 0x572: case 0x575:
                RgnCleanupTransfer(func, t);
                Tuple::Remove(t, 0);
                break;
            case 0x579: {
                CleanupInfo *info = (CleanupInfo *)t->inlineList;
                if (ReferenceOf(info)) {
                    int *pending = ReferenceOf(info)->field_2c;
                    if (*pending == -1) {
                        list = list->next;
                        list->region = (tagREGION *)pending;
                        *pending = 0;
                    }
                }
                break;
            }
            case 0x57f:
                Tuple::Remove(t, 0);
                break;
            case 0x581:
                RgnCleanupNewStates(func, t);
                break;
            }
        }
        t = next;
    }
}
