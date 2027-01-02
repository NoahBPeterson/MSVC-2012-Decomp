// Whether a symbol's use is one of the induction-variable kinds tied to another symbol.
#include "tuple.h"
#include "symbol.h"

struct DepNode {
    int field_0;                                   // 0
    int kind;                                      // 4
    char pad_8[4];
    Tuple *dep;                                    // 0xc
};

// @ 0x1015b750 forced 0,1,2,5,6,3,4
int __fastcall LoptIsDependentInduc(tagSYM *a, tagSYM *b)
{
    DepNode *node = (DepNode *)a->node;
    if (!node)
        return 0;
    switch (node->kind) {
    case 0x539:
    case 0x53b:
        if (node->dep->sym == b)
            return 1;
        break;
    }
    return 0;
}
