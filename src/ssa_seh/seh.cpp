// build: ltcg
// The SEH/SSA passes: detecting try regions and write-through scalars.
#include "ssa_seh.h"
#include "fleet/warn_s075.h"

struct tagTRYINFO {     // what the start of a try block points at
    char pad[0xac];
    int field_ac;
};

// The whole-program link sees that this leaves edx alone, so callers keep their second argument in edx
// across the call. This is the real body (rgn.cpp).
__declspec(noinline) int __fastcall RgnIs1DominatedBy2(tagREGION *a, tagREGION *b)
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

// @ 0x101e4ea0 exact
int __fastcall SsaDefIsTryWithExcept(tagREGION *r, tagREGION **out)
{
    for (tagREGIONLIST *p = r->regions; p; p = p->next) {
        if (p->region->kind == 4) {
            *out = p->region;
            return 1;
        }
    }
    return 0;
}

// @ 0x101e4ec0 exact
int __fastcall SsaDefIsTryWithFinally(tagREGION *r, tagREGION **out)
{
    for (tagREGIONLIST *p = r->regions; p; p = p->next) {
        if (p->region->kind == 5) {
            *out = p->region;
            return 1;
        }
    }
    return 0;
}

// @ 0x101e55b0 exact
// noinline: SsaOptimizeWriteThru calls it whole, where the link would inline its first test.
__declspec(noinline) int __fastcall SsaTryRegionLCA(Tuple *t1, Tuple *unused, Tuple *t2)
{
    tagREGION *r1 = (tagREGION *)t1->prev->block;
    tagREGION *r2 = (tagREGION *)t2->block;
    if (!r1)
        return 0;
    if (r1 == r2)
        return 1;
    if (r2->kind == 3) {
        Tuple *p = Tuple::FindPrev(r2->field_8, 0x19);
        if (((tagTRYINFO *)p->field_28)->field_ac == 0) {
            r2 = r2->parent;
            while (r2) {
                if (r2->kind == 2)
                    break;
                if (r2->kind != 3)
                    break;
                if (r2 == r1)
                    return 1;
                r2 = r2->parent;
            }
        }
    }
    return 0;
}

// @ 0x101e53b0 exact
int __fastcall SsaReachesThroughHandler(tagREGION *a, tagREGION *b, tagREGION *c)
{
    if (RgnFindContainingHandler(b) == c) {
        if (!RgnIs1DominatedBy2(b, c) || RgnIs1DominatedBy2(a, c))
            return 0;
    }
    return 1;
}

// @ 0x101e4d40 exact
void __fastcall SsaAccumulate(Tuple *t, tagTUPLELIST **list, int *count)
{
    tagTUPLELIST *p = *list;
    while (p) {
        if (p->tup == t)
            return;
        p = p->next;
    }
    ++*count;
    tagTUPLELIST *node = (tagTUPLELIST *)getmem(0x19, 8);
    tagTUPLELIST *old = *list;
    node->next = 0;
    node->tup = t;
    *list = node;
    if (old)
        node->next = old;
}

// @ 0x101e4ee0 forced 0,1,2,3,4,5,6,20,21,12,7,8,9,10,11~,13,14,15,16,17,18,19; copyprop L6#1 off
int __fastcall SsaDefReachesAsynchronously(Tuple *def, Tuple *unused, Tuple *use)
{
    int result = 0;
    tagREGION *seenFinally = 0;
    tagREGION *except = 0;
    tagREGION *defRegion = (tagREGION *)def->prev->block;
    tagREGION *finally = seenFinally;
    tagREGION *useRegion = (tagREGION *)use->block;
    tagREGION *r = SsaFindContainingSehTry(def->prev);
    do {
        if (r->kind == 3) {
            if (SsaDefIsTryWithFinally(r, &finally)) {
                if (RgnIs1DominatedBy2(useRegion, r))
                    return SsaReachesThroughHandler(defRegion, useRegion, finally);
                seenFinally = finally;
                if (finally->field_14 & 1)
                    return 1;
            } else {
                if (SsaDefIsTryWithExcept(r, &except)) {
                    if (!RgnIs1DominatedBy2(useRegion, r) || SsaReachesThroughHandler(defRegion, useRegion, except))
                        result = 1;
                } else {
                    if (!RgnIs1DominatedBy2(useRegion, r))
                        return 1;
                    for (tagREGIONLIST *p = r->regions; p; p = p->next) {
                        if (p->region->kind == 8 && SsaReachesThroughHandler(defRegion, useRegion, p->region))
                            return 1;
                    }
                }
                return result;
            }
        }
        r = r->parent;
    } while (r);
    return seenFinally == 0;
}

// @ 0x101e5320 forced 0,1,2,3,4,5,8,6,7,9,10; frame align pad
int __fastcall SsaOptimizeWriteThru(Tuple *t, Tuple *unused, Tuple *arg, int flag)
{
    Tuple *prev = t->prev;
    if (flag == 0) {
        if (SsaTryRegionLCA(t, unused, arg))
            return 0;
        if (!SsaDefReachesAsynchronously(t, unused, arg))
            return 0;
    }
    *(int *)&t->block |= 0x2000;
    ((unsigned char *)t->sym24->classType)[0xa] |= 4;
    tagREGION *r = SsaFindContainingSehTry(prev);
    if (!r)
        r = (tagREGION *)prev->block;
    for (;;) {
        if (((tagTRYINFO *)Tuple::FindPrev(r->field_8, 0x19)->field_28)->field_ac == 0)
            break;
        if (r->parent->kind == 2)
            break;
        r = r->parent;
    }
    SsaSehMarkWriteThru((unsigned long)t->sym24->number_int, r);
    return 1;
}
