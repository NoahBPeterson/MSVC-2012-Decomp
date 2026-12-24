// build: ltcg
// Restoring the callee-saved registers before a return.
#include "tuple.h"

// A symbol; the first ones, in the thread's register table, are the physical registers.
struct tagSYM {
    char field_0[9];
    unsigned char flags;        // 0x10: the function uses the register
    char field_a[0x20 - 0xa];
    unsigned long field_20;     // register number
    char field_24[0x2c - 0x24];
    int encoding;
    char field_30[0x64 - 0x30];
};

struct tagFUNC {
    char field_0[0x58];
    int field_58;               // the frame register
    char field_5c[0x70 - 0x5c];
    int field_70;
    tagSYM *field_74;
    tagSYM *field_78;
    tagSYM *field_7c;
    tagSYM *field_80;
    char field_84[0x98 - 0x84];
    int field_98;
    char field_9c[1];
    unsigned char field_9d;
    unsigned char field_9e[0xac - 0x9e];
    unsigned field_ac;          // the registers that are saved with a move, one bit each
    char field_b0[0xe4 - 0xb0];
    unsigned field_e4;
    unsigned field_e8;
};

struct ThreadState {
    char field_0[0x113f4 - 0xd0];
    tagSYM *regTable;
};
extern __declspec(thread) ThreadState tls_d0;

extern const unsigned long RegAttrib[];
extern TupleType g_103fa808, g_103fa804;

Tuple *MdmMakePopReg(int reg, Tuple *where);
Tuple *LoMakePopReg(int reg, Tuple *where);
unsigned long MapOpcode(unsigned long opcode);
tagSYM *MscGetCorrespondingXMMRegister(tagSYM *sym, int which);
Tuple *MdmRestoreIntReg(tagFUNC *func, unsigned long reg, Tuple *where, int off);
Tuple *MdmRestoreFloatReg(tagFUNC *func, unsigned long reg, Tuple *where, int off);

// As in frame.cpp: the caller relies on it leaving func and reg alone.
__declspec(noinline) int MdmIsOneOfFrameRegs(tagFUNC *func, unsigned long reg)
{
    return reg == func->field_58 || reg == func->field_74->field_20 || reg == func->field_7c->field_20 ||
           ((func->field_e8 & 0x4000000) && reg == 6);
}


static __forceinline tagSYM *RegTable()
{
    tagSYM *table = tls_d0.regTable;
    __assume(table != 0);
    return table;
}

static __forceinline unsigned SavedBit(unsigned reg)
{
    return 1u << (RegTable()[reg].encoding + (reg > 0x10 ? 0x10 : 0));
}

// @ 0x1006bdc0 open 85%
Tuple *__fastcall RestoreCallees(tagFUNC *func, Tuple *where, int moves)
{
    Tuple *result = where;
    int count = 0;              // registers restored with a move
    int pops = 0;

    if (func->field_e4 & 0x80000) {
        unsigned long reg = func->field_80->field_20;
        if (!(tls_d0.regTable[reg].flags & 0x10))
            result = MdmMakePopReg(reg, result);
    }
    for (unsigned reg = 0x10; reg >= 1; --reg) {
        if ((RegAttrib[reg] & 3) == 1 && (RegTable()[reg].flags & 0x10) && !MdmIsOneOfFrameRegs(func, reg)) {
            if (func->field_ac & SavedBit(reg))
                ++count;
            else
                ++pops;
        }
    }
    if (moves > count && moves - count < pops)
        pops += count - moves;

    if (pops != 0) {
        Tuple *last = result;
        for (unsigned reg = 0x10; reg >= 1; --reg) {
            if ((RegAttrib[reg] & 3) == 1 && (RegTable()[reg].flags & 0x10) &&
                !(func->field_ac & SavedBit(reg)) && !MdmIsOneOfFrameRegs(func, reg) && pops > 0) {
                --pops;
                last = LoMakePopReg(reg, last);
                last->opcode = MapOpcode(0x80);
            }
        }
        result = last;
    }

    if (func->field_74->field_20 != 5 && func->field_74 != func->field_78)
        result = MdmMakePopReg(func->field_74->field_20, result);
    if (func->field_e8 & 0x10000000) {
        result = Tuple::MakeUnary(0x1d4, g_103fa804, Tuple::MakePhysReg(2, g_103fa808), Tuple::MakePhysReg(5, g_103fa808),
                                  Tuple::InsertAfter, where);
        Tuple::AppendDst(result, Tuple::MakePhysReg(5, g_103fa808));
    }
    if (func->field_78->field_20 != 5)
        result = MdmMakePopReg(func->field_78->field_20, result);
    if (func->field_58)
        result = MdmMakePopReg(func->field_58, result);
    if (func->field_e8 & 0x4000000) {
        tagSYM *esi = &tls_d0.regTable[6];
        if (func->field_7c != esi && func->field_74 != esi && func->field_78 != esi)
            result = MdmMakePopReg(6, result);
    }

    int offset = func->field_70;
    Tuple *tail = where->prev;
    if (count) {
        for (unsigned reg = 1; reg <= 0x10; ++reg) {
            if ((RegAttrib[reg] & 3) == 1 && (RegTable()[reg].flags & 0x10) &&
                (func->field_ac & SavedBit(reg)) && !MdmIsOneOfFrameRegs(func, reg)) {
                if (moves) {
                    tail = MdmRestoreIntReg(func, reg, tail,
                        offset + (func->field_9e[func->field_9d - moves] + 1 + func->field_98) * 8);
                    --moves;
                } else {
                    offset -= 8;
                    tail = MdmRestoreIntReg(func, reg, tail, offset);
                }
            }
        }
    }
    if (moves) {
        for (unsigned reg = 1; reg <= 0x10; ++reg) {
            if ((RegAttrib[reg] & 3) == 1 && (RegTable()[reg].flags & 0x10) &&
                !(func->field_ac & SavedBit(reg)) && !MdmIsOneOfFrameRegs(func, reg) && moves) {
                tail = MdmRestoreIntReg(func, reg, tail,
                    offset + (func->field_98 + 1 + func->field_9e[func->field_9d - moves]) * 8);
                --moves;
            }
        }
    }

    if (offset % 0x10)
        offset -= offset % 0x10;
    for (unsigned reg = 0x140; reg <= 0x14f; ++reg) {
        if ((RegAttrib[reg] & 3) == 1) {
            tagSYM *table = tls_d0.regTable;
            if (table[MscGetCorrespondingXMMRegister(&table[reg], 1)->field_20].flags & 0x10) {
                offset -= 0x10;
                tail = MdmRestoreFloatReg(func, reg, tail, offset);
            }
        }
    }
    return result;
}
