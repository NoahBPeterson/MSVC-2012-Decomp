// Inserting moves that bring a memory operand into (or out of) a physical register.
#include "tuple.h"
struct tagSYM;
struct tagREGION;



unsigned long MapOpcode(unsigned long op);
unsigned long LoMOVorLEA(Tuple *t);

// Both directions inherit volatility from the operand and location from the instruction.
static __forceinline void FinishMemOprMove(Tuple *mov, Tuple *mem, Tuple *instr)
{
    if (Tuple::HasVolatile(mem))
        Tuple::Volatilize(mov, 0);
    mov->opcode = MapOpcode(LoMOVorLEA(mem));
    mov->set_region((tagREGION *)instr->block);
    mov->line = instr->line;
}

// @ 0x1004d640 forced 0,2/1; frame align pad
void __fastcall NColMdInsertMemOprLoad(Tuple *instr, Tuple *mem, tagSYM *sym, tagSYM *physreg)
{
    TupleType ty = mem->type;
    Tuple *mov = Tuple::MakeUnary(0x510, ty,
                                  Tuple::MakeReg(0x4fb, ty, sym, physreg),
                                  mem,
                                  Tuple::InsertBefore, instr);
    FinishMemOprMove(mov, mem, instr);
}

// @ 0x101ab7e0 forced 0,2/1; frame align pad
void __fastcall NColMdInsertMemOprStore(Tuple *instr, Tuple *mem, tagSYM *sym, tagSYM *physreg)
{
    TupleType ty = mem->type;
    Tuple *mov = Tuple::MakeUnary(0x510, ty,
                                  mem,
                                  Tuple::MakeReg(0x4fb, ty, sym, physreg),
                                  Tuple::InsertAfter, instr);
    FinishMemOprMove(mov, mem, instr);
}
