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

// @ 0x101b0660 forced 0,1,2,3,4,5,6,7,9,10,11,8; frame align on; conv ?MakeUserAddr@Tuple@@SIPAV1@PAUtagSYMBOL@@@Z align; reg s300 ecx; reg s309 esi
Tuple *CgiBlkInitOrMovToCall(Tuple *instr, unsigned char isInit, Tuple **const)
{
    CgiBlockIntrinToCallRemoveExtraSources(instr);
    int elementSize = ElementSize(instr);
    Tuple *count = instr->src->next->next;
    Tuple *definition = count->sym->definition;
    Tuple *value = definition->src;
    if (value->kind != KIND_CONST) {
        // The count is in elements: shift it to get bytes.
        const TupleType index = g_103fa5e8;
        Tuple *bytes = LoMakeTmpVarReg(index);
        Tuple::MakeUnary(0x13b, index, bytes, LoForceOprToType(value, index, definition),
                         Tuple::InsertBefore, definition);
        int shift = Log2(elementSize);
        if (shift)
            Tuple::MakeBinary(0x288, index, bytes, bytes, Tuple::MakeIntConst(g_103fa5cc, shift),
                              Tuple::InsertBefore, definition);
        if (bytes != definition->src)
            Tuple::ReplaceSrc(definition, definition->src, bytes);
        SzoRetypeLeaf(definition->dst, index, 0);
        definition->type = index;
        SzoRetypeLeaf(count, index, 0);
    } else
        Tuple::ReplaceSrc(definition, value, Tuple::MakeIntConst(definition->type, elementSize * Read_value(value)));
    tagSYMBOL *symbol = libentry(isInit ? "memset" : "memcpy", 0, 0);
    return LoLowerCall(Tuple::ChangeToCall(instr, 0x18, Tuple::MakeUserAddr(symbol), 0));
}
