// build: /EHs-c-
// @ 0x100fce10 open 82%
// ecg.obj: ECGUniqueizeVirtualCallees - after the virtual-call fan-out grew, keep one
// entry per (caller, callee-symbol) pair: collect them in a set, then rebuild the
// linked list of the affected callgraph slot from it.
#define _HAS_EXCEPTIONS 0
#include "pool.h"
#include <set>
#include <utility>

struct tagSYMBOL;

struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;         // 0
    void *field_4;                  // 4
    void *field_8;                  // 8
    char field_c[0xe8];
    unsigned short field_f4;        // 0xf4
    char field_f6[2];
    char *field_f8;                 // 0xf8: array of 0x18-byte slots
    unsigned field_fc;              // 0xfc
};

class CallGraphNodeSymbolPairLess {
public:
    bool operator()(const std::pair<tagCALLGRAPHNODE *, tagSYMBOL *> &_Left,
                    const std::pair<tagCALLGRAPHNODE *, tagSYMBOL *> &_Right) const;
};

typedef std::pair<tagCALLGRAPHNODE *, tagSYMBOL *> CalleePair;
typedef std::set<CalleePair, CallGraphNodeSymbolPairLess, UTCPoolAllocator<8, CalleePair> > CalleeSet;

void __fastcall ECGUniqueizeVirtualCallees(tagCALLGRAPHNODE *node, unsigned short index)
{
    CalleeSet set;
    tagCALLGRAPHNODE *list = *(tagCALLGRAPHNODE **)(node->field_f8
        + (index - node->field_f4) * 0x18 + 0x10);

    while (list != 0) {
        set.insert(CalleePair((tagCALLGRAPHNODE *)list->field_4, (tagSYMBOL *)list->field_8));
        list = list->next;
    }

    tagCALLGRAPHNODE *head = 0;
    for (CalleeSet::iterator it = set.begin(); it != set.end(); ++it) {
        tagCALLGRAPHNODE *caller = it->first;
        tagSYMBOL *callee = it->second;
        tagCALLGRAPHNODE *n = (tagCALLGRAPHNODE *)getmem(0x2a, 0xc);
        n->field_4 = caller;
        n->field_8 = callee;
        n->next = head;
        head = n;
        if (caller == 0 && callee == 0)
            node->field_fc |= 0x40;
    }
    *(tagCALLGRAPHNODE **)(node->field_f8 + (index - node->field_f4) * 0x18 + 0x10) = head;
}
