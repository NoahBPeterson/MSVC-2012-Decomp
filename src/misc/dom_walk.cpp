#include "block.h"
struct tagBV;
struct tagARC {
    tagARC *next;
    char field_4[8];
    tagBLOCK *target;
};
enum SWLOC_ENUM { SWLOC_UNKNOWN };
struct tagSHRINKLOC {
    tagSHRINKLOC *next;
    tagBLOCK *block;
    int field_8;
    tagARC *arc;
    SWLOC_ENUM kind;
};
unsigned char FbvTestBit(tagBV *, unsigned long);
char *getmem(unsigned, unsigned);

// @ 0x10072260 forced 0,1,2,5,7,11,8,9,10,12,3,4,6
void MscDeriveDomTree(tagBLOCK *block, tagBLOCK **parent, tagBLOCK **path, int depth)
{
    block->flags |= 1;
    if (depth) {
        for (int i = depth - 1; i >= 0; --i) {
            if (FbvTestBit(block->dominators, path[i]->number_u)) {
                parent[block->number_u] = path[i];
                break;
            }
        }
    }
    for (tagARC *arc = block->successors; arc; arc = arc->next) {
        tagBLOCK *child = arc->target;
        if (!(child->flags & 1)) {
            path[depth] = block;
            MscDeriveDomTree(child, parent, path, depth + 1);
        }
    }
}

// @ 0x100b6150 forced 0,4,5/1,2,3
void MscAddSWLocToList(tagSHRINKLOC **list, int, tagBLOCK *block, tagARC *arc,
                       SWLOC_ENUM, tagBV *excluded)
{
    tagSHRINKLOC *head = *list;
    if (excluded && FbvTestBit(excluded, (block ? block : arc->target)->number_u))
        return;
    tagSHRINKLOC *loc = (tagSHRINKLOC *)getmem(8, sizeof(tagSHRINKLOC));
    loc->next = head;
    loc->block = block;
    loc->arc = arc;
    *list = loc;
}
