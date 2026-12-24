// Avoiding lousy loads in loops, for the global-register pass.

enum tagMEMPOOL { tagMEMPOOL_9 = 9 };
struct tagBV {
    void *head;
    signed char pool;
};
struct tagLOOP;
struct tagFUNC;

tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall SbvFree(tagBV *bv);
void __fastcall SbvFreeList(tagBV *bv);
void __fastcall SbvOr(tagBV *dst, tagBV *src);
void __fastcall SbvMinus(tagBV *dst, tagBV *src);
void __fastcall SbvAnd(tagBV *dst, tagBV *src);

extern __declspec(thread) tagBV *tls_df28;

struct LoopBlock {
    char pad_0[4];
    LoopBlock *next;
    char pad_8[0x24];
    tagBV *field_2c;
    tagBV *field_30;
    tagBV *field_34;
};
struct tagLOOP {
    tagLOOP *next;
    tagLOOP *child;
    char pad_8[0xc];
    LoopBlock *last;
    LoopBlock *first;
    char pad_1c[0x30];
    unsigned char flags;
};

static __forceinline tagBV *NewLoopSet()
{
    tagBV *set = BvAllocPbv(tagMEMPOOL_9);
    set->pool = tagMEMPOOL_9;
    return set;
}

// @ 0x1016b740 forced 0,11,12,1,3,4,5,6,7,8,9,10,2; frame align on
void __fastcall GrgAvoidLousyLoadsInLoops(tagFUNC *func, tagLOOP *loop)
{
    tagBV *seen = NewLoopSet();
    tagBV *loads = NewLoopSet();
    for (; loop; loop = loop->next) {
        if (loop->child)
            GrgAvoidLousyLoadsInLoops(func, loop->child);
        if (loop->flags & 1)
            continue;
        SbvFreeList(seen);
        SbvFreeList(loads);
        LoopBlock *stop = loop->last->next;
        for (LoopBlock *b = loop->first; b != stop; b = b->next) {
            SbvOr(seen, b->field_2c);
            SbvOr(seen, b->field_30);
            SbvOr(loads, b->field_34);
        }
        SbvMinus(loads, seen);
        SbvAnd(loads, tls_df28);
        if (loads->head)
            SbvOr(loop->last->field_34, loads);
    }
    SbvFree(seen);
    SbvFree(loads);
}
