// GdfCalcLoopAvail (globdf.obj): the available expressions of a loop's blocks. The sets are computed again from
// the first block when told to (`n`) or when a nested loop allows code motion; the nodes of the last block that
// belong to this loop start from the set at +0x54 of their info; then the blocks are walked from the last one to
// the end, a node of a block that is its loop's last block first taking in the kill set of the block at +4,
// until a pass changes nothing.
#include "loop.h"
#include "gdf.h"

struct AvailInfo {
    unsigned char field_0[0x54];
    tagBV *field_54;               // 0x54
    unsigned char field_58[8];
    tagBV *bv;                     // 0x60
    unsigned char field_64[0xac - 0x64];
    struct tagLOOP *key;           // 0xac: the loop the node belongs to
};

struct AvailNode {
    void *field_0;
    AvailNode *next;               // 0x04
    AvailInfo *info;               // 0x08
};

struct tagBLOCK {
    tagBLOCK *next;                // 0x00
    tagBLOCK *field_4;             // 0x04             // 0x04
    AvailNode *nodes;              // 0x08
    unsigned char field_c[0x60 - 0xc];
    tagBV *kill;                   // 0x60
    unsigned char field_64[0xac - 0x64];
    tagLOOP *loop;                 // 0xac: the loop the block is in
};


void __fastcall GdfAvailableExpressions(tagBLOCK *a, tagBLOCK *b);
unsigned char __fastcall GdfQueryCodeMotionInNestedLoops(tagLOOP *loop);
void __fastcall GdfUpdateLoopAvail(tagBLOCK *b, unsigned char flag, unsigned char *out);

// The block that computes the sets again stays in line, last: its jumps are long by their distance. The walk of the
// blocks starts from the field read again, not from the copy in `last`; the copy is what `isLast` compares with.
// @ 0x1015ce80 forced 0,1,3,5,6,7,4~,8,9,10,19,20,21,22,11,12,13,14,16,17,18,15,2; reg _loop$1 edi; reg _b$1 esi
void __fastcall GdfCalcLoopAvail(tagLOOP *loop, int n)
{
    tagBLOCK *last = loop->head;
    if (n || GdfQueryCodeMotionInNestedLoops(loop->inner))
        GdfAvailableExpressions(loop->landingPad, loop->end);
    for (AvailNode *node = last->nodes; node; node = node->next)
        if (node->info->key == loop)
            SbvCopy(node->info->bv, node->info->field_54);
    bool again = true;
    unsigned char changed;
    do {
        changed = 0;
        for (tagBLOCK *b = loop->head; b != loop->end->next; b = b->next) {
            bool isLast = b == last;
            if (again && !isLast) {
                tagLOOP *owner = b->loop;
                if (b == owner->head) {
                    for (AvailNode *node = b->nodes; node; node = node->next)
                        if (node->info->key == owner)
                            SbvOr(node->info->bv, b->field_4->kill);
                }
            }
            GdfUpdateLoopAvail(b, isLast, &changed);
        }
        again = false;
    } while (changed);
}
