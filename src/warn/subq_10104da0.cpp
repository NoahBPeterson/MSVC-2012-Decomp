// @ 0x10104da0 forced 0,1,4,16,17,18,28,32,33,20,21,22,35,23,25,26,27,2,3,30,34~,24,36,19,29,31,5/7,8,9,10,11,12,13,14,15,6~; counts entry=1000 fill; speed off; reg t esi
// WrnUninitGenKillSrcDataAddr from warn.obj (also in the 2005 compiler, warn.c): the address of a sym
// is taken, so every member of its chain becomes defined (into defs, out of uses) and the tuple is
// flagged. When the call only succeeds on some paths, the blocks of those paths get the sets instead.
#include "tuple.h"

struct tagSYM {
    char field_0[0xc];
    tagSYM *base;                              // 0xc
    tagSYM *equivNext;                         // 0x10
    char field_14[4];
    Tuple *definition;                         // 0x18
    char field_1c[0x1c];
    unsigned long key;                         // 0x38
};
#pragma pack(push, 4)
struct tagSBV {
    unsigned long base;                        // 0
    unsigned __int64 bits;                     // 4
    tagSBV *next;                              // 0xc
};
#pragma pack(pop)
struct tagBV {
    tagSBV *head;                              // 0
    unsigned char pool;                        // 4
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *marker;                             // 0x1c
    char field_20[0xc];
    tagBV *defs;                               // 0x2c
    tagBV *uses;                               // 0x30
};
struct tagBLOCKLIST {
    tagBLOCK *block;                           // 0
    tagBLOCKLIST *next;                        // 4
};
enum tagMEMPOOL { POOL_FLOW = 9 };
extern const unsigned __int64 BIT_masks[];
extern const unsigned __int64 BIT_clear_masks[];
tagBV *BvAllocPbv(tagMEMPOOL);
tagSBV *SbvAlloc(tagBV *);
void SbvFreeNode(tagBV *, tagSBV *);
void SbvSetBit(tagBV *, unsigned long);
void SbvClrBit(tagBV *, unsigned long);
struct tagTUPLELIST {
    Tuple *key;                                // 0
    tagTUPLELIST *next;                        // 4
    int field_8;                               // 8
};
int WarnIsUninitArgument(Tuple *, Tuple **);
Tuple *FindUse(Tuple *, Tuple **);
int WarnFindMultipleUse(Tuple *, tagSYM *, tagTUPLELIST **);
tagBLOCK *WarnFindNextHresultConstraint(Tuple *, Tuple *);
int CmpLeafs(Tuple *, Tuple *);
void *getmem(int, unsigned);

// A copy of the attempt at 0x10104ea0 (subq_10104ea0.cpp has its marker): with the body in sight c2 knows
// that paths is written there, and gives it the stack slot of link.
__declspec(noinline) int __fastcall WrnLookforCrossPtrSuccessPath(Tuple *t, tagBLOCKLIST **out)
{
    Tuple *arg;
    *out = 0;
    if (!WarnIsUninitArgument(t, &arg))
        return *out != 0;
    Tuple *cur = arg;
    if (!cur->dst)
        return 1;
    if (!((1 << cur->dst->kind) & 0x1e))
        return 0;
    Tuple *use = 0;
    if (!FindUse(cur, &use))
        return 1;
    tagTUPLELIST *list = 0;
    cur = use;
    if (use->opcode == 0x510) {
        cur = use->dst;
        if (!((1 << cur->kind) & 0x1e))
            return 0;
        if (!WarnFindMultipleUse(use, cur->sym, &list))
            return 0;
    }
    __declspec(align(8)) tagTUPLELIST node;
    node.key = use;
    node.next = list;
    for (tagTUPLELIST *p = &node; p; p = p->next) {
        Tuple *w = p->key;
        if (!(w->flags & TUPLE_IS_INSTR))
            return 0;
        if (w->opcode != 0x53d)
            return 0;
        Tuple *s = w->src;
        Tuple *u = 0;
        while (s) {
            if (!((1 << s->kind) & 0x1e))
                return 0;
            if (!CmpLeafs(s, cur))
                return 0;
            if (!((1 << s->kind) & 6))
                return 0;
            if (!s->sym->definition)
                return 0;
            u = s->sym->definition;
            if (u->opcode != 0x510)
                return 0;
            if (!CmpLeafs(u->dst, cur))
                return 0;
            s = s->next;
        }
        tagBLOCK *success = WarnFindNextHresultConstraint(w, u);
        if (!success)
            return 0;
        tagBLOCKLIST *n = (tagBLOCKLIST *)getmem(8, 0xc);
        n->block = success;
        n->next = *out;
        *out = n;
    }
    return *out != 0;
}

// The compiler's own set and clear, inlined here; the slow path below calls them.
static __forceinline tagSBV *FindOrAddNode(tagBV *set, unsigned long base)
{
    tagSBV **link = &set->head;
    tagSBV *node;
    while ((node = *link) != 0) {
        if (node->base < base) {
            link = &node->next;
            continue;
        }
        if (node->base == base)
            return node;
        break;
    }
    node = SbvAlloc(set);
    node->base = base;
    node->next = *link;
    *link = node;
    return node;
}

static __forceinline void SetBit(tagBV *set, unsigned long bit)
{
    FindOrAddNode(set, bit & ~63u)->bits |= BIT_masks[bit & 63];
}

static __forceinline tagSBV *FindNode(tagBV *set, unsigned long base)
{
    tagSBV *node = set->head;
    while (node) {
        if (node->base < base) {
            node = node->next;
            continue;
        }
        if (node->base == base)
            return node;
        return 0;
    }
    return 0;
}

static __forceinline void ClrBit(tagBV *set, unsigned long bit)
{
    tagSBV *node = FindNode(set, bit & ~63u);
    if (node) {
        node->bits &= BIT_clear_masks[bit & 63];
        if (node->bits == 0)
            SbvFreeNode(set, node);
    }
}

static __forceinline tagBV *NewSet()
{
    tagBV *set = BvAllocPbv(POOL_FLOW);
    set->pool = POOL_FLOW;
    return set;
}

// The blocks that the call's success leads to get the sets; false when it always succeeds.
static __forceinline bool SetOnSuccessPaths(Tuple *t, tagSYM *sym)
{
    tagBLOCKLIST *paths;
    if (!WrnLookforCrossPtrSuccessPath(t, &paths))
        return false;
    for (tagBLOCKLIST *path = paths; path; path = path->next) {
        tagBLOCK *block = path->block;
        tagBV *blockDefs = block->defs;
        if (!blockDefs) {
            blockDefs = NewSet();
            block->defs = blockDefs;
        }
        tagBV *blockUses = block->uses;
        if (!blockUses) {
            blockUses = NewSet();
            block->uses = blockUses;
        }
        Tuple *first = block->marker->next;
        for (tagSYM *member = sym->base; member; member = member->equivNext) {
            unsigned long key = member->key;
            SbvSetBit(blockDefs, key);
            SbvClrBit(blockUses, key);
        }
        ((unsigned char *)&first->field_24)[1] |= 2;
    }
    return true;
}

void WrnUninitGenKillSrcDataAddr(Tuple *t, Tuple *leaf, tagBV *defs, tagBV *uses)
{
    tagSYM *sym = leaf->sym;

    if (sym->key == 0 || SetOnSuccessPaths(t, sym))
        return;
    for (tagSYM *member = sym->base; member; member = member->equivNext) {
        unsigned long key = member->key;
        SetBit(defs, key);
        ClrBit(uses, key);
    }
    ((unsigned char *)&t->field_24)[1] |= 2;
}
