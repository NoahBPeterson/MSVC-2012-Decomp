#include "builder_types.h"
#include <string.h>
#include "context.h"

// The tables of virtual functions of other tuples, by their addresses: C++ has no name for one.
extern char g_1002ba5c, g_1002ba70, g_1002bab0;
#pragma comment(linker, "/alternatename:?g_1002ba5c@@3DA=??_7CondSetterListTuple@@6B@")
#pragma comment(linker, "/alternatename:?g_1002ba70@@3DA=??_7BlockTuple@@6B@")
#pragma comment(linker, "/alternatename:?g_1002bab0@@3DA=??_7RegSetTuple@@6B@")
char *getmem(unsigned, unsigned);

// @ 0x1004b8e0 forced 0,1,3/2; frame align pad
Tuple *Tuple::MakeCondSetterList(Tuple *instr, Tuple *setter)
{
    Tuple *storage = (Tuple *)Tuple::operator new(0x14, MP_HEAP);
    Tuple *node;
    if (storage) {
        node = storage;
        node->kind = 0x1e;
        node->vtable = &g_1002ba5c;
    } else {
        node = 0;
    }
    (Tuple *&)node->type = setter;
    node->next = instr->condSetters;
    instr->condSetters = node;
    return node;
}

// @ 0x1019bd40 forced 0,1,3/2; frame align pad
Tuple *Tuple::MakeRegSet(tagBV *regs)
{
    Tuple *storage = (Tuple *)Tuple::operator new(0x28, MP_HEAP);
    Tuple *node;
    if (storage) {
        node = storage;
        node->kind = 0xa;
        node->vtable = &g_1002bab0;
    } else {
        node = 0;
    }
    node->opcode = MapOpcode(0x50b);
    node->regs = regs;
    return node;
}

// @ 0x100be380 forced 0,2,3,1; order 2 2 < 4; order 2 3 < 4
Tuple *Tuple::MakeBlock()
{
    Tuple *block = tlsContext.freeTuples[0x34];
    if (block) {
        tlsContext.freeTuples[0x34] = block->next;
        memset(block, 0, 0x34);
    } else {
        block = (Tuple *)getmem(0, 0x34);
    }
    block->field_e |= 1;
    block->kind = 0x19;
    block->vtable = &g_1002ba70;
    block->line = 0;
    block->opcode = 0x591;
    return block;
}
