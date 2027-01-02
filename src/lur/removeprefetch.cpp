// Remove redundant prefetch instructions from a loop's instruction chain.
#include "tuple.h"
#include "accessors.h"
#include "sym.h"

CHECKED_READ(src)

struct tagLOOP;
struct IntConstant {
    char pad_0[0x28];
    __int64 value;
};
enum { KIND_INTRINSIC = 0x12, INTRIN_PREFETCH = 0x20b };

void __fastcall SduRemoveTree(Tuple *t);

static __forceinline bool IsPrefetchCandidate(Tuple *p)
{
    if (!(p->flags & TUPLE_IS_INSTR) || p->kind != KIND_INTRINSIC)
        return false;
    unsigned short intrinsic = p->field_48;
    unsigned short prefetch = INTRIN_PREFETCH;
    return prefetch == intrinsic;
}

// Copy `a` of an unrolled loop body: drops the prefetches whose cache line (64 bytes) copy `a - 1` fetched already;
// -1 drops all of them.
// @ 0x101730e0 forced 0,1,2,3,15,16,4/5,6,7,8,9,10,11,12,13,14; speed off; counts entry=0 fill; shrinkwrap off
void __fastcall LurRemoveExtraPrefetches(tagLOOP *loop, Tuple *t, int a, int b)
{
    (void)loop;
    (void)b;
    if (!a || !t)
        return;
    for (Tuple *p = t; p; ) {
        Tuple *next = p->next;
        if (IsPrefetchCandidate(p)) {
            if (a == -1) {
                SduRemoveTree(p);
            } else {
                Tuple *leaf = Read_src(p)->next->next->next;
                if (leaf) {
                    __int64 offset = ((IntConstant *)leaf->sym->definition->src)->value;
                    __int64 distance;
                    if (offset >= 0)
                        distance = offset;
                    else
                        distance = -offset;
                    int stride = (int)distance;
                    if (a * stride / 64 == (a - 1) * stride / 64)
                        SduRemoveTree(p);
                }
            }
        }
        p = next;
    }
}
