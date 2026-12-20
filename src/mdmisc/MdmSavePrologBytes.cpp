// Fold a register save into the prolog: rewrite the operand t2 of t as an indirect or EA through a physical register.
#include "internal.h"

extern TupleType g_103fa808;
int __fastcall MdmWillSavePrologBytes(tagFUNC *, Tuple *, Tuple *, unsigned long, long, long *);
unsigned __fastcall ItfNewSymPAS(tagSYM *, unsigned);
Tuple *__fastcall ReplaceDstMemOpt(Tuple *, Tuple *, Tuple *);
Tuple *__fastcall ReplaceSrcMemOpt(Tuple *, Tuple *, Tuple *);

// @ 0x100489b0 open 97% layout: same instructions; the original puts the MakeIndir path first and the Copy/MakeEa paths and the Replace*MemOpt Src call after the join (profile block order), and the return-1 jumps back to the early-return epilogue
int __fastcall MdmSavePrologBytes(tagFUNC *func, Tuple *t, Tuple *t2, Tuple *t3,
                                  unsigned long reg, long arg5, int replaceSrc)
{
    long off;
    if (MdmWillSavePrologBytes(func, t, t2, reg, arg5, &off) <= 0)
        return 0;

    // The original keeps the physical register in the parameter's stack slot.
    reg = (unsigned long)Tuple::MakePhysReg(reg, g_103fa808);
    Tuple *phys = (Tuple *)reg;
    Tuple *ea;
    unsigned mask = (1u << t2->kind) & 0x60;
    if (mask == 0) {
        if (t->opcode != 0x114) {
            tagSYM *sym = t2->sym;
            unsigned n = 0;
            for (unsigned size = t2->type.bits; size >>= 1;)
                n++;
            ea = Tuple::MakeIndir(0x4fe, t2->type, 0, off, phys, 0,
                                  ItfNewSymPAS(sym, sym->field_24), (unsigned char)n + 1);
        } else {
            Tuple *copy = Tuple::Copy(t2, 0);
            copy->src = Tuple::Copy(phys, 0);
            copy->src->operandFlags |= 0x40;
            copy->src->operandFlags |= 0x80;
            copy->field_38 = off;
            ea = copy;
        }
    } else {
        ea = Tuple::MakeEa(0x4fe, g_103fa808, 0, off, phys, 0);
    }
    if (!replaceSrc)
        ReplaceDstMemOpt(t, t2, ea);
    else
        ReplaceSrcMemOpt(t, t2, ea);
    return 1;
}
