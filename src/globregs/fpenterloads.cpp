// Two directional intersections for the floating-point entry-load pass.
#include "context.h"
enum tagMEMPOOL { MP_9 = 9 };
struct tagBV {
    void *head;
    unsigned char pool;
};

tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
tagBV *__fastcall SbvCreateFrom(tagBV *bv);
void __fastcall SbvFree(tagBV *bv);
void __fastcall SbvFreeList(tagBV *bv);
void __fastcall SbvCopy(tagBV *dst, tagBV *src);
void __fastcall SbvAnd(tagBV *dst, tagBV *src);
void __fastcall SbvOr(tagBV *dst, tagBV *src);
void __fastcall SbvMinus(tagBV *dst, tagBV *src);
void __fastcall SbvUnionMinus(tagBV *dst, tagBV *a, tagBV *b, tagBV *c);

struct tagBLOCK;
struct tagARC {
    tagARC *nextOut;
    tagARC *nextIn;
    tagBLOCK *from;
    tagBLOCK *to;
};
struct tagBLOCK {
    tagBLOCK *prev;
    tagBLOCK *next;
    tagARC *incoming;
    tagARC *outgoing;
    char pad_10[0x1c];
    tagBV *field_2c;
    tagBV *field_30;
    tagBV *field_34;
    tagBV *field_38;
    tagBV *field_3c;
    char pad_40[8];
    tagBV *liveIn;
    tagBV *liveOut;
    char pad_50[8];
    tagBV *field_58;
    char pad_5c[0x5c];
    int number;
};
struct tagFUNC {
    char pad_0[8];
    tagBLOCK *blocks;
};

static __forceinline tagBV *NewSet()
{
    tagBV *bv = BvAllocPbv(MP_9);
    bv->pool = 9;
    return bv;
}

// @ 0x101c37f0 exact
void __fastcall GrgAvoidFpEnterloads(tagFUNC *fn)
{
    if (!tlsContext.tls_df2c->head)
        return;
    tagBLOCK *block;
    for (block = fn->blocks->prev; block; block = block->prev) {
        block->field_38 = NewSet();
        block->field_3c = SbvCreateFrom(block->field_2c);
    }

    tagBV *acc = NewSet();
    for (block = fn->blocks->prev->prev; block; block = block->prev) {
        SbvFreeList(acc);
        int first = 1;
        for (tagARC *arc = block->incoming; arc; arc = arc->nextIn) {
            tagBLOCK *pred = arc->from;
            if (block->number == -1 || pred->number == -1 || block->number > pred->number) {
                if (first) {
                    SbvCopy(acc, pred->field_3c);
                    first = 0;
                } else {
                    SbvAnd(acc, pred->field_3c);
                }
                SbvAnd(acc, tlsContext.tls_df2c);
            }
        }
        SbvCopy(block->field_38, acc);
        tagBV *local = block->field_2c;
        tagBV *result = block->field_3c;
        SbvCopy(result, acc);
        SbvOr(result, local);
    }

    for (block = fn->blocks->next; block; block = block->next) {
        block->liveIn = SbvCreateFrom(block->field_30);
        block->liveOut = NewSet();
    }
    for (tagBLOCK *current = fn->blocks->next->next; current; current = current->next) {
        SbvFreeList(acc);
        int first = 1;
        for (tagARC *arc = current->outgoing; arc; arc = arc->nextOut) {
            tagBLOCK *succ = arc->to;
            if (current->number == -1 || succ->number == -1 || current->number < succ->number) {
                if (first) {
                    SbvCopy(acc, succ->liveIn);
                    first = 0;
                } else {
                    SbvAnd(acc, succ->liveIn);
                }
                SbvAnd(acc, tlsContext.tls_df2c);
            }
        }
        SbvCopy(current->liveOut, acc);
        SbvUnionMinus(current->liveIn, acc, current->field_34, current->field_30);
        SbvCopy(acc, tlsContext.tls_df2c);
        tagBV *entry = current->field_38;
        __assume(entry != 0);   // Invented: with it, the loop's variables get the original's registers.
        SbvMinus(acc, entry);
        SbvMinus(acc, current->liveIn);
        SbvOr(current->field_34, acc);
        current->field_58 = NewSet();
        SbvCopy(current->field_58, acc);
    }
    SbvFree(acc);
}
