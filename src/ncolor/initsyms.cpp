// Number the two classes of symbol roots and weight memory references in loops.
#include "tuple.h"
#include "context.h"

struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *first;
    char pad_20[0xac - 0x20];
    void *loop;
};
struct FlowGraph { tagBLOCK *blocks; };
struct tagFUNC {
    char pad_0[8];
    FlowGraph *graph;
};
struct tagSYM {
    char pad_0[8];
    unsigned char kind;
    tagSYM *root;
    char pad_10[0x28];
    unsigned lifetime;
    unsigned field_3c;
    unsigned weight;
};

// @ 0x1017a350 forced 0,1,2,3,5,6,7,8,9,10,11,12,15,17,18,19,20,28,29,30,4,13,14,21,23,25,26,27,16,22,24
unsigned NColInitializeSyms(tagFUNC *func, unsigned *assigned, unsigned *tuples)
{
    int inLoop = 0;
    unsigned count = 0, fixed = 0, position = 0;
    for (Tuple *t = func->graph->blocks->first; t; t = t->next) {
        ++position;
        if (t->flags & TUPLE_IS_INSTR) {
            for (int i = 0; i < 2; ++i) {
                for (Tuple *op = i ? t->src : t->dst; op; op = op->next) {
                    if (op->kind == KIND_REG) {
                        tagSYM *root = op->sym->root;
                        if (op->reg) {
                            if (root->kind != 1 && !root->lifetime)
                                root->lifetime = ++fixed;
                        } else if (!root->lifetime) {
                            root->lifetime = ++count;
                        }
                    } else if (op->kind == 2) {
                        op->sym->root->weight += inLoop ? 2 : 1;
                    }
                }
            }
        } else if (t->kind == 0x17) {
            tlsContext.tls_f6a8 = t;
        } else if (t->opcode == 0x595) {
            tlsContext.entryEnd = position;
        } else if (t->kind == KIND_BLOCK && t->field_28) {
            inLoop = ((tagBLOCK *)t->field_28)->loop != 0;
        }
    }
    *assigned = fixed;
    *tuples = position;
    return count;
}
