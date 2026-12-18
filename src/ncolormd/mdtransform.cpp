// Machine-dependent instruction transforms of the new register allocator: the exit-save and enter-load moves
// made over a tuple's operands, the LEA-preferred operand of a load, and the alignment check on a
// memory-operand candidate.
#include "tuple.h"

unsigned long MapOpcode(unsigned long op);
unsigned long LoMOVorLEA(Tuple *t);
void LoLegalize(Tuple *t);
int NColMdCanReplaceCandWithMem(Tuple *t, tagSYM *sym);
int MscCheckSymAlignmentConstraint(unsigned long op, tagSYM *sym, unsigned char alignment);

// Turn the exit-save move of a physical register back into a real instruction: the move's destination operand
// stands in t->dst, and the opcode chosen for it is mapped and stored, then the tuple is legalized.
// @ 0x1008f8f0 exact
void NColMdTransformExitsave(Tuple *t)
{
    t->opcode = MapOpcode(LoMOVorLEA(t->dst));
    LoLegalize(t);
}

// The same for the enter-load move, whose operand stands in t->src.
// @ 0x1008fb00 exact
void NColMdTransformEnterload(Tuple *t)
{
    t->opcode = MapOpcode(LoMOVorLEA(t->src));
    LoLegalize(t);
}

// The operand a LEA would prefer: of the load whose operand t is, the destination tuple for a move of opcode
// 0x4fe, the source tuple for 0x501, and nothing otherwise.
// @ 0x101a3080 forced 0,2,4,5,1,3
Tuple *NColMdLeaPref(Tuple *t)
{
    Tuple *load = t->src;
    if (load->opcode == 0x4fe)
        return load->src;
    if (load->opcode == 0x501)
        return load->dst;
    return 0;
}

// Can the candidate register of t be replaced by its memory home: the plain check first, then the alignment
// constraint of the instruction the candidate comes from, with the caller's alignment.
// @ 0x100cb8d0 forced 0,2,1
int NColMdCanReplaceCandWithMemWithAlignment(Tuple *t, tagSYM *sym, int alignment)
{
    int result = NColMdCanReplaceCandWithMem(t, sym);
    if (result)
        result = MscCheckSymAlignmentConstraint(t->opcode, sym, alignment);
    return result;
}
