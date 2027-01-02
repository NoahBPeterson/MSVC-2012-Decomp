// Inserting moves for candidate registers, as instructions next to the one that uses them.
#include "tuple.h"
#include "sym.h"

unsigned long MapOpcode(unsigned long op);
unsigned long LoMOVorLEA(Tuple *t);

// @ 0x1004b9d0 exact
void __fastcall NColMdInsertCandStore(Tuple *instr, tagSYM *sym, tagSYM *physreg)
{
    TupleType ty = sym->type;
    Tuple *mov = Tuple::MakeUnary(0x510, ty,
                                  Tuple::MakeSym(0x4fc, ty, sym),
                                  Tuple::MakeReg(0x4fb, ty, sym, physreg),
                                  Tuple::InsertAfter, instr);
    mov->line = instr->line;
    mov->set_region((tagREGION *)instr->block);
    mov->opcode = MapOpcode(LoMOVorLEA(mov->dst));
}

// @ 0x1004d120 exact
void __fastcall NColMdInsertCandLoad(Tuple *instr, tagSYM *sym, tagSYM *physreg)
{
    TupleType ty = sym->type;
    Tuple *mov = Tuple::MakeUnary(0x510, ty,
                                  Tuple::MakeReg(0x4fb, ty, sym, physreg),
                                  Tuple::MakeSym(0x4fc, ty, sym),
                                  Tuple::InsertBefore, instr);
    mov->set_region((tagREGION *)instr->block);
    mov->line = instr->line;
    mov->opcode = MapOpcode(LoMOVorLEA(mov->src));
}
