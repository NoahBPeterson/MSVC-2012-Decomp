// Construction of parameter comparison tables and maximum loop size analysis.
#include "fleet/tuple_s012.h"

struct tagFUNC;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;
extern char *__fastcall getmem(unsigned flags, unsigned bytes);

#pragma pack(push, 1)
struct tagPARAMCMP {
    char field_0[0x13];
    unsigned short child2n;             // 0x13
    unsigned short child1n;             // 0x15
    tagPARAMCMP (*child2)[];            // 0x17
    tagPARAMCMP (*child1)[];            // 0x1b
};
#pragma pack(pop)

// One parameter of the list the table is made from; a struct has the lists of its members in child1 and child2.
struct tagPARAMCMPLIST {
    tagPARAMCMPLIST *next;
    char field_4[8];
    tagPARAMCMPLIST *child2;            // 0x0c
    tagPARAMCMPLIST *child1;            // 0x10
    unsigned short child2n;             // 0x14
    unsigned short child1n;             // 0x16
    tagPARAMCMP sample;                 // 0x18
};

// @ 0x101a2de0 forced 0,1,2,4,5,7,8,9,3/6; shrinkwrap off
tagPARAMCMP (*__fastcall InlNewParamCmpTable(tagPARAMCMPLIST *list, unsigned short n))[]
{
    unsigned pool = NoCodeGenPass.value ? 0x12 : 4;
    tagPARAMCMP *table = (tagPARAMCMP *)getmem(pool, n * sizeof(tagPARAMCMP));
    for (unsigned i = 0; i < n; ++i) {
        table[i] = list->sample;
        if (list->child1) {
            table[i].child1 = InlNewParamCmpTable(list->child1, list->child1n);
            table[i].child1n = list->child1n;
        }
        if (list->child2) {
            table[i].child2 = InlNewParamCmpTable(list->child2, list->child2n);
            table[i].child2n = list->child2n;
        }
        list = list->next;
    }
    return (tagPARAMCMP (*)[])table;
}

struct LoopBlock {
    char field_0[4];
    LoopBlock *next;                // 0x04
    char field_8[5];
    unsigned char flags;            // 0x0d
};
struct LoopRange {
    char field_0[4];
    LoopBlock *first;
};
struct LoopNode {
    LoopNode *next;
    char field_4[0x18];
    LoopRange *range;               // 0x1c
    LoopBlock *end;                 // 0x20
};
struct LoopRegion {
    LoopRegion *next;
    char field_4[4];
    int field_8;
    char field_c[8];
    LoopNode *first;                // 0x14
    LoopNode **last;                // 0x18
};
struct tagFUNC {
    char field_0[0xc];
    LoopRegion *regions;
};
extern __declspec(thread) int tls_eb40;     // the largest loop that is still inlined

// The number of marked entries in the largest loop, or one more than the limit as soon as one is over it.
// @ 0x10084790 forced 0,12,13,15,16,1,2,3,7,4,5,6,8,9,10,11,14
unsigned char __fastcall InlGetMaxLoopSize(tagFUNC *f)
{
    unsigned char largest = 0;
    for (LoopRegion *region = f->regions; region; region = region->next) {
        if (region->field_8)
            continue;
        unsigned char size = 0;
        LoopNode *end = *region->last;
        for (LoopNode *node = region->first; node != end; node = node->next) {
            for (LoopBlock *block = node->range->first; block != node->end; block = block->next) {
                if (block->flags & 1) {
                    ++size;
                    if (size > tls_eb40)
                        return (unsigned char)(tls_eb40 + 1);
                }
            }
        }
        if (size > largest)
            largest = size;
    }
    return largest;
}
