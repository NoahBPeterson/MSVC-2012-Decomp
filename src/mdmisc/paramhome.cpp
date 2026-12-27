// Does the function refer to the incoming parameter home locations?
#include "tuple.h"
#include "context.h"

struct BlockInfo {
    BlockInfo *next;                // +0x00
    char field_4[0x1c - 4];
    Tuple *first;                   // +0x1c
};
struct FuncInfo {
    char field_0[8];
    BlockInfo *blocks;              // +0x08
};
struct SymInfo {
    char field_0[8];
    unsigned char storage;          // +0x08
};

// @ 0x1008fa80 forced 0,2,11,12,13,3,4,5,8,10,6,7~,9,14,15,16,17,1
int MdmUsesParamHomeLocations(tagFUNC *func)
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    if (state->tls_116b8)
        return 1;
    for (Tuple *t = ((FuncInfo *)func)->blocks->next->first; t; t = t->next) {
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        int pass = 0;
        for (Tuple *leaf = t->src;; leaf = leaf->next) {
            if (!leaf) {
                if (pass++)
                    break;
                leaf = t->dst;
                if (!leaf)
                    break;
            }
            if ((1 << leaf->kind) & 0xc && ((SymInfo *)leaf->sym)->storage == 5)
                return 1;
        }
    }
    return 0;
}
