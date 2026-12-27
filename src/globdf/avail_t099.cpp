// Global data-flow: update the available-expression and kill sets of a block.
#include "context.h"
struct tagBV {
    tagBV *next;                 // +0, free-list link
    signed char poolId;          // +4
};
enum tagMEMPOOL;

struct AvailInfo {
    unsigned char field_0[0x60];
    tagBV *bv;                   // +0x60
    unsigned char field_64[0x48];
    unsigned key;                // +0xac
};

struct AvailNode {
    void *field_0;
    AvailNode *next;             // +4
    AvailInfo *info;             // +8
};

struct tagBLOCK {
    unsigned char field_0[8];
    AvailNode *nodes;            // +8
    unsigned char field_c[0xc];
    unsigned flags;              // +0x18
    unsigned char field_1c[0x2c];
    tagBV *before;               // +0x48
    unsigned char field_4c[0x10];
    tagBV *avail;                // +0x5c
    tagBV *kill;                 // +0x60
    unsigned char field_64[0x48];
    unsigned key;                // +0xac
};

tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall SbvCopy(tagBV *dst, tagBV *src);
void __fastcall SbvAnd(tagBV *dst, tagBV *src);
void __fastcall SbvMinus(tagBV *dst, tagBV *src);
void __fastcall SbvOr(tagBV *dst, tagBV *src);
unsigned char __fastcall SbvCmp(tagBV *a, tagBV *b);
void __fastcall SbvFreeList(tagBV *bv);

// @ 0x1015cf70 forced 0,1,2,3,4,5,6,16,17,19,18,7,8,9,10,11,12,15,13,14
void __fastcall GdfUpdateLoopAvail(tagBLOCK *b, unsigned char flag, unsigned char *out)
{
    AvailNode *node = b->nodes;
    if (!flag) {
        if (node && !(b->flags & 0x100000)) {
            SbvCopy(b->avail, node->info->bv);
            for (AvailNode *p = node->next; p; p = p->next)
                SbvAnd(b->avail, p->info->bv);
        }
    } else {
        if (node && !(b->flags & 0x100000)) {
            AvailNode *p = node;
            AvailInfo *info;
            while ((info = p->info)->key != b->key)
                p = p->next;
            SbvCopy(b->avail, info->bv);
            while ((p = p->next) != 0) {
                if (p->info->key == b->key)
                    SbvAnd(b->avail, p->info->bv);
            }
        }
    }

    tagBV *before = b->before;
    tagBV *kill = b->kill;
    tagBV *global = tlsContext.tls_dd50;
    tagBV *avail = b->avail;
    if (!*out) {
        int poolId = kill->poolId;
        tagBV *tmp = BvAllocPbv((tagMEMPOOL)poolId);
        tmp->poolId = (signed char)poolId;
        SbvCopy(tmp, kill);
        SbvCopy(kill, avail);
        SbvMinus(kill, before);
        SbvOr(kill, global);
        *out = !SbvCmp(kill, tmp);
        SbvFreeList(tmp);
        // The pool id is read back from the freed node, not kept from the allocation.
        int idx = *(volatile signed char *)&tmp->poolId;
        tagBV **head = (tagBV **)((char *)tlsContext.freeVectors + idx * 4);
        tmp->next = *head;
        *head = tmp;
    } else {
        SbvCopy(kill, avail);
        SbvMinus(kill, before);
        SbvOr(kill, global);
    }
}
