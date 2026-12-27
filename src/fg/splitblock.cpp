// Splitting a basic block at a tuple.
#include <string.h>
#include "context.h"

enum tagMEMPOOL { Heap = 0 };
struct tagBLOCK;

class Tuple {
    virtual int virtual_function_to_aid_debuggability();
    static void *operator new(unsigned, tagMEMPOOL);
public:
    Tuple *next;
    int opcode;
    unsigned char kind;
    char field_d[11];
    Tuple *prev;
    int field_1c;
    unsigned short line;
    char field_22[6];
    tagBLOCK *block;
    char field_2c[8];

    Tuple(unsigned char k) : kind(k) {}
    static Tuple *MakeBlock();
};

class BlockTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    BlockTuple() : Tuple(0x19) {}
};

__forceinline Tuple *Tuple::MakeBlock()
{
    Tuple *marker = new (Heap) BlockTuple;
    marker->line = 0;
    marker->opcode = 0x591;
    return marker;
}

struct tagGRAPHNODE;
struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    char field_8[0x14];
    Tuple *marker;
    Tuple *last;
    char field_24[0x94];
    int number;
    unsigned char profiled;
    char field_bd;
    short field_be;
    short field_c0;
};

struct tagGRAPH {
    tagBLOCK *first;
    char field_4[12];
    unsigned pool;
    unsigned nodeSize;
    int field_18;
    tagBLOCK *freeNodes;
};

struct tagFUNC {
    char field_0[8];
    tagGRAPH *graph;
};

char *getmem(unsigned, unsigned);
tagGRAPHNODE *GrAddNode(tagGRAPH *);
void PogoFgSplitBlock(tagBLOCK *, tagBLOCK *, Tuple *);

// @ 0x101068b0 forced 0,1,3,4,6,7,8,10,12,13,14,16,19,5,15,11,2,9/17,18; frame align pad
tagBLOCK *FgSplitBlock(tagFUNC *func, tagBLOCK *block, Tuple *at)
{
    Tuple *marker = Tuple::MakeBlock();
    marker->prev = at->prev;
    at->prev = marker;
    marker->next = at;
    marker->prev->next = marker;

    Tuple *end = block->last;
    tagGRAPH *graph = func->graph;
    tagBLOCK *next = block->next;
    tagBLOCK *split;
    if (next) {
        split = graph->freeNodes;
        if (split) {
            graph->freeNodes = split->next;
            memset(split, 0, graph->nodeSize);
        } else {
            split = (tagBLOCK *)getmem(graph->pool, graph->nodeSize);
        }

        split->next = next;
        split->prev = next->prev;
        if (split->prev)
            split->prev->next = split;
        else
            graph->first = split;
        next->prev = split;
    } else {
        split = (tagBLOCK *)GrAddNode(graph);
    }
    split->last = end;
    split->marker = marker;
    split->number = -1;
    split->field_be = 0;
    split->field_c0 = -1;
    marker->block = split;
    if (split->prev)
        split->prev->last = marker;
    split->field_be = block->field_be;
    split->field_c0 = block->field_c0;
    if (at->kind == 0x1a)
        at->block = split;
    if (tlsContext.profileMode == 2 && block->profiled)
        PogoFgSplitBlock(split, block, at);
    return split;
}
