// Spilling a value from a register into memory.
#include "regasg.h"
#include "context.h"

enum { OP_REG = 0x4fb };                                // the opcode of a register operand
enum { SYM_PHYSREG = 1, SYM_VARIABLE = 3 };

unsigned long __fastcall LoMoveOpcode(TupleType type);
tagSYM *__fastcall RegGetSubReg(tagSYM *sym, int size, int offset);
tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset);

// Tuple kinds 17 and 19, which a reload does not go behind.
static __forceinline int IsSkipKind(Tuple *t)
{
    int m = (1 << t->kind) & 0xa0000;
    if (!m)
        return 0;
    return m;
}

// `reg` is needed for something else at `t`: store its value in a temporary in front of `t` and load it again at `where`,
// the instruction that wants it back or the label of a block (then the load goes to the end of the block before it).
// `def`: the last definition of the register in front of `t`; `use`: the operand of `where` that reads the same variable.
// @ 0x101e3e40 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,17,18,19,13,14,15,16,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35; frame align pad; reg _reg$1#1 ebx; reg t627#1 ebx; reg t629#1 ecx; reg _phys$1#1 ecx; reg _phys$1#2 ecx; reg t614 eax
void __fastcall RegSpill(unsigned long reg, Tuple *t, Tuple *where)
{
    // `temp` is the table of the physical registers' symbols, 0x64 bytes each; the shared header types it otherwise.
    tagSYM *phys = (tagSYM *)&((REGTEMP *&)tlsContext.registers)[reg];
    Tuple *def = 0;
    for (Tuple *p = t->prev; p; p = p->prev) {
        if (p->kind == KIND_BLOCK)
            break;
        if (p->flags & TUPLE_IS_INSTR) {
            def = Tuple::FindDstRegInterf(p, phys);
            if (def)
                break;
        }
    }

    Tuple *use;
    TupleType type;
    Tuple *tmp;
    // Left with `break` once the variable's own type will do. Written as if / else the forced lines no longer give the original.
    do {
        if (def && def->sym->field_8 == SYM_VARIABLE && def->sym->field_18) {
            if (where->kind != KIND_BLOCK)
                use = Tuple::FindSrcSym(where, def->sym);
            else
                use = 0;
            if (use) {
                type = use->type;
                if (((unsigned short)def->type.bits & 0xfff) > (unsigned short)(type.bits & 0xfff))
                    type = def->type;
                else
                    def = use;
                tmp = Tuple::MakeTmpVar(type);
                break;
            }
            def = 0;
        }
        type = *(TupleType *)phys;
        tmp = Tuple::MakeTmpVar(type);
        def = use = Tuple::MakeReg(OP_REG, type, def ? def->sym : tmp->sym, phys);
    } while (0);

    Tuple *spill = Tuple::MakeUnary(LoMoveOpcode(type), type, tmp, def, Tuple::InsertBefore, t);
    if (use->reg->field_8 != SYM_PHYSREG) {
        Tuple *src = spill->src;
        src->reg = RegGetSubReg((tagSYM *)&((REGTEMP *&)tlsContext.registers)[reg], ((unsigned short)src->type.bits & 0xfff) * 8, 0);
    }

    Tuple *reload;
    if (use->sym->field_8 == SYM_VARIABLE && use->sym->field_18) {
        reload = Tuple::MakeTmpUnary(LoMoveOpcode(type), type, tmp, Tuple::InsertBefore, where);
        reload->dst->reg = tlsContext.regmap[reg];
        if (use->sym != def->sym) {
            unsigned short size = (unsigned short)use->type.bits & 0xfff;
            use->sym = SymMakeEquiv(reload->dst->sym, use->type, size,
                                    use->sym->field_28 - def->sym->field_28);
        } else {
            use->sym = reload->dst->sym;
        }
    } else {
        if (where->kind == KIND_BLOCK) {
            while (!(where->flags & TUPLE_IS_INSTR) || IsSkipKind(where))
                where = where->prev;
        } else {
            where = where->prev;
        }
        reload = Tuple::MakeUnary(LoMoveOpcode(type), type, use, tmp, Tuple::InsertAfter, where);
    }
    reload->line = where->line;
}
