// Putting physical registers into the instruction stream (the NColMdInsertPhysreg functions).
#include "tuple.h"
#include "sym.h"           // tagSYM, with its type in field_0

unsigned long MapOpcode(unsigned long op);
unsigned long LoMOVorLEA(Tuple *t);

// A move between the symbol and the physical register, as an instruction before `instr`: a SymTuple for the symbol
// (its destination) and a RegTuple for the register (its source), made into one instruction of opcode 0x510 that
// takes `instr`'s region and line, with the opcode MapOpcode gives for a move of its destination operand.
// @ 0x10222b00 exact
void __fastcall NColMdInsertPhysregStore(Tuple *instr, tagSYM *sym, tagSYM *physreg)
{
    // The two makers stand inside MakeUnary's argument list on purpose. Written as three statements, the compiler
    // stages MakeUnary's arguments late and spills `instr` to a stack slot; nested, it stages the function pointer
    // and the tail first and keeps instr, sym and the type in callee-saved registers, as the original does.
    // TupleType has a copy constructor, so each type argument is copied into its stack slot through its address
    // (a class is never passed in a register here); a plain word would be pushed in one instruction.
    TupleType ty = sym->field_0;
    Tuple *mov = Tuple::MakeUnary(0x510, ty,
                                  Tuple::MakeSym(0x4fc, ty, sym),
                                  Tuple::MakeReg(0x4fb, ty, physreg, physreg),
                                  Tuple::InsertBefore, instr);
    mov->set_region((tagREGION *)instr->block);
    mov->line = instr->line;
    mov->opcode = MapOpcode(LoMOVorLEA(mov->dst));
}

// The other direction: a move put after `instr`, the register the destination and the symbol's place the source.
// The original reserves a 4-byte stack slot it never uses (push ecx at the entry, pop ecx before the ret); no
// source shape tried keeps it, under any of the other ways to compile. Otherwise byte-exact: 111 of 113 bytes.
// @ 0x10222a80 open frame: reserves a dead 4-byte stack slot (push ecx / pop ecx), as six other open functions do
void __fastcall NColMdInsertPhysregLoad(Tuple *instr, tagSYM *sym, tagSYM *physreg)
{
    TupleType type = sym->field_0;
    Tuple *mov = Tuple::MakeUnary(0x510, type,
                                  Tuple::MakeReg(0x4fb, type, physreg, physreg),
                                  Tuple::MakeSym(0x4fc, type, sym),
                                  Tuple::InsertAfter, instr);
    mov->set_region((tagREGION *)instr->block);
    mov->line = instr->line;
    mov->opcode = MapOpcode(LoMOVorLEA(mov->src));
}
