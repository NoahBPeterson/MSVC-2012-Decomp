// Turns a counted fill or move into a call of memset or memcpy.
#include "block_b211.h"

// The power of two that a size is.
static __forceinline int Log2(unsigned size)
{
    int shift = 0;
    while (size >>= 1)
        shift++;
    return shift;
}

// @ 0x101b0660 open 85%
Tuple *CgiBlkInitOrMovToCall(Tuple *instr, unsigned char isInit, Tuple **const)
{
    CgiBlockIntrinToCallRemoveExtraSources(instr);
    int elementSize = instr->elementSize;
    Tuple *count = instr->src->next->next;
    Tuple *definition = count->sym->definition;
    Tuple *value = definition->src;
    if (value->kind != KIND_CONST) {
        // The count is in elements: shift it to get bytes.
        Tuple *bytes = LoMakeTmpVarReg(g_103fa5e8);
        Tuple::MakeUnary(0x13b, g_103fa5e8, bytes, LoForceOprToType(value, g_103fa5e8, definition),
                         Tuple::InsertBefore, definition);
        int shift = Log2(elementSize);
        if (shift)
            Tuple::MakeBinary(0x288, g_103fa5e8, bytes, bytes, Tuple::MakeIntConst(g_103fa5cc, shift),
                              Tuple::InsertBefore, definition);
        if (bytes != definition->src)
            Tuple::ReplaceSrc(definition, definition->src, bytes);
        SzoRetypeLeaf(definition->dst, g_103fa5e8, 0);
        definition->type = g_103fa5e8;
        SzoRetypeLeaf(count, g_103fa5e8, 0);
    } else
        Tuple::ReplaceSrc(definition, value, Tuple::MakeIntConst(definition->type, elementSize * value->value));
    tagSYMBOL *symbol = libentry(isInit ? "memset" : "memcpy", 0, 0);
    return LoLowerCall(Tuple::ChangeToCall(instr, 0x18, Tuple::MakeUserAddr(symbol), 0));
}
