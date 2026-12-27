// Rewriting the operands that may be aliased, before the SSA form is taken away.
#include "accessors.h"
#include "context.h"

struct tagBLOCK;

class TupleType {
public:
    unsigned bits;
    int CanEnreg() const;
};

class Tuple {
public:
    void *vtable;                                       // 0x00
    Tuple *next;                                        // 0x04
    unsigned opcode;                                    // 0x08
    unsigned char kind;                                 // 0x0c
    unsigned char flags;                                // 0x0d
    unsigned char field_e[2];                           // 0x0e
    TupleType type;                                     // 0x10
    unsigned ssaState : 2;                              // 0x14
    unsigned defNo : 30;                                // 0x14, the number of the definition, 0: none
    Tuple *ud_link;                                     // 0x18
    int field_1c[5];                                    // 0x1c
    Tuple *src;                                         // 0x30
};

struct tagBLOCK {
    tagBLOCK *next;                                     // 0x00
    int field_4[6];                                     // 0x04
    Tuple *first;                                       // 0x1c, the last one of the block before
    Tuple *last;                                        // 0x20
};

struct tagGRAPH {
    tagBLOCK *blocks;                                   // 0x00
};

struct tagFUNC {
    int field_0[2];                                     // 0x00
    tagGRAPH *graph;                                    // 0x08
};

char *getmem(unsigned pool, unsigned size);
Tuple *SsaRewriteAliasedDef(Tuple *def, Tuple **variables);
Tuple *SsaRewriteAliasedUse(Tuple *instr, Tuple *leaf, Tuple *def);

// @ 0x10158960 forced 0,18,19,20,1,6,7,8,14,15,16,17,2,3,4,5,10,11,12,13/9; shrinkwrap off
void SsaAliasedRewrite(tagFUNC *func)
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    Tuple **variables = (Tuple **)getmem(0x18, (((unsigned &)state->lastOperand) + 1) * sizeof(Tuple *));
    for (tagBLOCK *block = func->graph->blocks; block; block = block->next) {
        for (Tuple *t = block->last->ud_link; t != block->first; t = t->ud_link) {
            if (!(t->flags & 1))
                continue;
            if (t->opcode == 0x529)                     // the phis stand first in the block
                break;
            for (Tuple *leaf = t->src; leaf; ) {
                Tuple *next = leaf->next;
                if (!leaf->ssaState
                    && (leaf->kind == 6 || (t->opcode == 0x529 && leaf->kind == 7))
                    && leaf->ud_link) {
                    if (leaf->type.CanEnreg())
                        next = SsaRewriteAliasedUse(t, leaf, SsaRewriteAliasedDef(leaf->ud_link, variables))->next;
                }
                leaf = next;
            }
        }
    }
}
