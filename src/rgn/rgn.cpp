// Region-tree helpers (rgn.obj).
#include "tuple.h"
#include "context.h"

enum REGIONKIND { RK_2 = 2, RK_TRY, RK_FINALLY = 5, RK_7 = 7, RK_CATCH };

struct tagREGIONLIST {
    tagREGION *region;
    tagREGIONLIST *next;
};

struct tagREGION {
    int field_0;
    int kind;
    Tuple *start;
    tagREGIONLIST *children;
    tagREGION *parent;
    char field_14[0xc];
    union { tagREGION *catchParent; void *finallyInfo; };
    int field_24;
    int field_28, field_2c, field_30;
    char field_34[0x10];
    unsigned flags;
    char field_48[0x14];
    unsigned state;
    tagREGION *replacement;
};

tagREGION *RgnMakeRegion(REGIONKIND, Tuple *, int, tagREGION *);
char *getmem(unsigned, unsigned);
void RgnDeadCatch(tagREGION *);
typedef void (__fastcall *RegionVisitor)(tagREGION *);

// @ 0x10187890 exact
void RgnPreOrderTraversal(tagREGION *region, RegionVisitor visit)
{
    visit(region);
    for (tagREGIONLIST *p = region->children; p; p = p->next)
        RgnPreOrderTraversal(p->region, visit);
}

// @ 0x10177ee0 exact
void RgnPostOrderTraversal(tagREGION *region, RegionVisitor visit)
{
    for (tagREGIONLIST *p = region->children; p; p = p->next)
        RgnPostOrderTraversal(p->region, visit);
    visit(region);
}

// @ 0x101a4d00 forced 0,5,6,1,3,4,2
void RgnPushRegionChild(tagREGION *parent, tagREGION *child)
{
    // getmem supplies a zeroed next link.
    tagREGIONLIST *entry = (tagREGIONLIST *)getmem(0, sizeof(tagREGIONLIST));
    entry->region = child;
    tagREGIONLIST *tail = parent->children;
    while (tail && tail->next)
        tail = tail->next;
    if (tail)
        tail->next = entry;
    else
        parent->children = entry;
}

// @ 0x10187990 exact
void RgnSetAsKilled(tagREGION *region)
{
    region->state |= 2;
    region->replacement = tlsContext.tls_11408;
}

// @ 0x101879b0 exact
void RgnDeadTry(tagREGION *region)
{
    tlsContext.tls_11408 = region->parent;
    RgnPreOrderTraversal(region, RgnSetAsKilled);
}

// @ 0x101878e0 forced 0,1,2,3,5,6,4
void RgnKillDeadRegionsInList(tagREGIONLIST **link)
{
    while (link && *link) {
        tagREGIONLIST *entry = *link;
        if (entry->region->state & 1)
            link = &entry->next;
        else
            *link = entry->next;
    }
}

// @ 0x101878d0 exact
void RgnDeleteDeadRegions(tagREGION *region)
{
    RgnKillDeadRegionsInList(&region->children);
}

// @ 0x10104ff0 forced 0,7,1,2,6,8,3,4,5
tagREGION *RgnFindContainingKind(tagREGION *region, REGIONKIND kind)
{
    while (region && region->kind != kind) {
        if (region->kind == RK_7 || region->kind == RK_TRY || region->kind == RK_2)
            region = region->parent;
        else
            region = region->parent->parent;
    }
    return region;
}

// @ 0x101a2ee0 exact
void RgnAddOpOnErrorBefore(Tuple *where, tagREGION *region)
{
    Tuple *target = Tuple::FindPrevLabelOrInstrBB(region->start);
    Tuple *branch = Tuple::MakeBranch(0x54d, 0, target, 0, 0, Tuple::InsertBefore, where);
    branch->set_region((tagREGION *)where->block);
}

// @ 0x101a9160 exact
void RgnCreateAndPushCatch(int id, Tuple *start)
{
    tlsContext.region = RgnMakeRegion(RK_CATCH, start, id, tlsContext.region);
}

struct CatchInfo {
    int field_0, field_4, field_8, field_c, field_10, field_14;
};

// @ 0x101a6380 exact
void RgnTranslateCatch(tagREGION *region)
{
    Tuple *start = region->start;
    region->catchParent = region->parent;
    region->field_28 = (*(CatchInfo **)start->field_3c)->field_c;
    region->field_2c = (*(CatchInfo **)start->field_3c)->field_14;
    region->field_30 = (*(CatchInfo **)start->field_3c)->field_4;
}

// @ 0x101aa320 exact
void RgnPopCatch(int, Tuple *)
{
    tlsContext.region = tlsContext.region->parent;
}

// @ 0x101a9790 exact
void RgnPopTry(int, Tuple *end)
{
    if (end->opcode == 0x57f)
        tlsContext.region = tlsContext.region->parent;
}

// @ 0x101b4440 exact
void RgnPopExcept(Tuple *)
{
    tlsContext.region = tlsContext.region->parent;
    if (tlsContext.region->flags & 2)
        tlsContext.region = tlsContext.region->parent;
}

// @ 0x101b44f0 forced 0,2,1
void RgnPopFilter(int)
{
    tlsContext.region = tlsContext.region->parent;
    if (tlsContext.region->flags & 1)
        tlsContext.region = tlsContext.region->parent;
}

// @ 0x101e42a0 exact
tagREGION* __fastcall RgnFindContainingHandler(tagREGION* r)
{
    for (;;) {
        if (!r)
            break;
        if (r->kind != 3)
            break;
        r = r->parent;
    }
    return r;
}

// @ 0x101e4270 exact
tagREGION* __fastcall RgnFindContainingFunclet(tagREGION* r)
{
    for (;;) {
        if (!r)
            break;
        int k = r->kind;
        if (k == 5 || k == 6 || k == 7 || k == 8 || k == 2)
            break;
        r = r->parent;
    }
    return r;
}

// @ 0x101e42c0 exact
tagREGION* __fastcall RgnFindParentKind(tagREGION* r, REGIONKIND)
{
    for (;;) {
        if (!r)
            break;
        if (r->kind == 3)
            break;
        r = r->parent;
    }
    return r;
}

// @ 0x101e42e0 exact
int __fastcall RgnIs1DominatedBy2(tagREGION* a, tagREGION* b)
{
    if (!a || !b)
        return 0;
    do {
        if (a == b)
            return 1;
        a = a->parent;
        if (a == b)
            return 1;
    } while (a);
    return 0;
}

// @ 0x101e4500 exact
void __fastcall RgnMovTupsToParentRegion(tagREGION* r)
{
    r->state &= ~2u;
    r->replacement = tlsContext.tls_11408;
}

// @ 0x101e4520 exact
void __fastcall RgnPopFinally(Tuple*)
{
    tlsContext.region = tlsContext.region->parent;
    tlsContext.region = tlsContext.region->parent;
}

// RgnSetRegionBlock (0x101e45b0) is in rgn/setregionblock_ltcg.cpp: it needs the whole-program link.

// @ 0x101e45e0 exact
void __fastcall RgnTranslateFinally(tagREGION* r)
{
    tagREGION* p = r->parent;
    *(void**)((char*)r + 0x24) = p;
    *(void**)((char*)p + 0x28) = r;
    tagREGION* s = *(tagREGION**)((char*)r + 0x20);
    // The flags word is re-read after each toggle in the original.
    volatile unsigned* flags = (volatile unsigned*)((char*)r + 0x30);
    unsigned d = (*(unsigned char*)((char*)s + 0x50) >> 3) & 1;
    *flags ^= ((*flags ^ d) & 1);
    unsigned v = *(unsigned*)((char*)s + 0x48);
    *flags ^= ((v << 1) ^ *flags) & 2;
}

// @ 0x101e41b0 forced frame align pad
void __fastcall RgnCreateAndPushFinally(int id, Tuple* t)
{
    tlsContext.region = RgnMakeRegion(RK_FINALLY, t, id, tlsContext.region);
    tlsContext.region->finallyInfo = (void *)t->field_3c;
}
