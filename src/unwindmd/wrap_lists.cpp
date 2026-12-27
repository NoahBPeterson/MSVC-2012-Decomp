// build: /Ob1 /Zc:wchar_t-
#include "unwind.h"

extern __declspec(thread) int tls_11bfc;
void UWSetParent(tagWRAPRGN *, tagWRAPRGN *);
tagWRAPRGN *UWFindWrapParentRegion(tagWRAPRGN *, long);
tagWRAPRGN *UWCreateWrapRegionDelta(tagWRAPRGN *, long, tagFUNCLOC *, long);
tagFUNCLOC *UWGetTerminatingFuncLoc(Tuple *);

// @ 0x10198820 forced 0,3,4,1,2; frame align pad
tagWRAPRGN *UWCreateNewWrapRegion(tagWRAPRGN *parent, tagFUNCLOC *start, long mask, int reuse)
{
    tagWRAPRGN *region;
    if (!parent->start && reuse) {
        region = parent;
        region->flags |= 0x11;
        region->start = start;
        region->mask = mask;
    } else {
        region = (tagWRAPRGN *)getmem(0, sizeof(tagWRAPRGN));
        region->mask = mask;
        region->start = start;
        UWSetParent(region, parent);
        auto inherited = parent->field_8;
        region->flags |= 0x11;
        region->field_8 = inherited;
        int id = tls_11bfc;
        tls_11bfc = id + 1;
        region->id = id;
    }
    return region;
}

struct tagGRAPHEDGE {
    tagGRAPHEDGE *field_0, *next;
    tagBLOCK *from;
};
struct tagBLOCK {
    tagBLOCK *next;
    int field_4;
    tagGRAPHEDGE *incoming, *outgoing;
    char field_10[12];
    Tuple *first, *last;
    long generated, killed, liveIn, liveOut;
};
struct tagGRAPH { tagBLOCK *first; };
struct tagFUNC {
    char field_0[8];
    tagGRAPH *graph;
    char field_c[0xb0];
    tagWRAPLST *regions;
};
void GrDeleteEdge(tagGRAPH *, tagGRAPHEDGE *);

// @ 0x101983f0 forced 0,1,2,3,5,4
tagWRAPRGN *UWShrinkWrapLiveDiff(tagFUNC *, tagBLOCK *block, tagWRAPRGN *region, long live)
{
    tagFUNCLOC *end = UWGetTerminatingFuncLoc(Tuple::FindPrevInstr(block->first));
    region->end = end;
    if (region->parent)
        region = UWFindWrapParentRegion(region->parent, live);
    if (region->mask != live) {
        long added = ~region->mask & live;
        return UWCreateWrapRegionDelta(region, added, end + 1, live);
    }
    return UWCreateNewWrapRegion(region, end + 1, live, 1);
}

// @ 0x101908a0 forced 0,4,1,3,5,6,7,8,9,10,12,13,14,11,2
void UWPropagateLiveRegs(tagFUNC *func)
{
    for (tagBLOCK *b = func->graph->first; b; b = b->next)
        if (b->last->prev->opcode == 0x54e)
            GrDeleteEdge(func->graph, b->outgoing);

    int changed;
    do {
        changed = 0;
        for (tagBLOCK *b = func->graph->first; b; b = b->next) {
            long in = 0;
            for (tagGRAPHEDGE *e = b->incoming; e; e = e->next)
                in |= e->from->liveOut;
            long out = (b->generated | in) & ~b->killed;
            if (out != b->liveOut || in != b->liveIn) {
                changed = 1;
                b->liveOut = out;
                b->liveIn = in;
            }
        }
    } while (changed);
}

__declspec(noreturn) void assert(const unsigned short *, int);

// @ 0x101148f0 forced 0,1,7,8,11,4,5,6,9,10/2,3
void UWVerifyUnwindInfo(tagFUNC *func)
{
    tagWRAPLST *list = func->regions;
    if (!list)
        return;
    tagWRAPRGN *region = list->region;
    if (list->next)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\unwindmd.c", 0x9f);
    while (region->flags & 8) {
        list = region->children;
        if (!list)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\unwindmd.c", 0xa4);
        if (list->next)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\unwindmd.c", 0xa5);
        region = list->region;
    }
}

struct UnwindState {
    char field_0[0x107f4];
    int separated;
};
extern __declspec(thread) UnwindState tls_8;

// @ 0x10114da0 forced 0,7/1,2,3,4,5,6
void UWAttachPogoSeparatedCodeChain(tagFUNC *func)
{
    // The assumption keeps the pointer in a register of its own (docs/codegen.md, "Thread-local state").
    decltype(tls_8) *state = &tls_8;
    __assume(state != 0);
    if (!state->separated)
        return;
    tagWRAPLST *root = func->regions;
    if (!root || !root->next)
        return;
    tagWRAPLST *chain = root->next;
    root->next = 0;
    tagWRAPLST **tail;
    tagWRAPLST *p = chain;
    do {
        p->region->parent = root->region;
        tail = &p->next;
        p = p->next;
    } while (p);
    *tail = root->region->children;
    root->region->children = chain;
}

// @ 0x10192be0 forced 0,5,1,2,3,4,8,9,10,11,6,7; frame align pad; reg right edi; reg tail esi
template<class T>
T *merge(T *left, T *right, int (__fastcall *compare)(T *, T *), T **last)
{
    T head;
    T *tail = &head;
    while (left) {
        if (!right)
            break;
        if (compare(left, right) <= 0) {
            tail->next = left;
            tail = left;
            left = left->next;
        } else {
            tail->next = right;
            tail = right;
            right = right->next;
        }
    }
    if (right)
        tail->next = right;
    else
        tail->next = left;
    while (tail->next)
        tail = tail->next;
    *last = tail;
    return head.next;
}
template tagWRAPLST *merge(tagWRAPLST *, tagWRAPLST *, int (__fastcall *)(tagWRAPLST *, tagWRAPLST *), tagWRAPLST **);
