// Placing the split points of one global register inside a block, in the old register allocator.
#include "bitvector.h"

// A global register, a physical register, or a variable.
struct tagSYM {
    int field_0;                                        // 0x00
    tagSYM *variable;                                   // 0x04
    unsigned char kind;                                 // 0x08  SymKind
    unsigned char flags;                                // 0x09
    unsigned char marks;                                // 0x0a
    unsigned char field_b;                              // 0x0b
    tagSYM *base;                                       // 0x0c  the whole register this one is a part of
    int priority;                                       // 0x10
    tagSYM *phys;                                       // 0x14  the register chosen, or 0
    tagSYM *nextList;                                   // 0x18
    tagSYM *prevList;                                   // 0x1c
    unsigned long regno;                                // 0x20
};
enum SymKind { SYM_PHYSREG = 1, SYM_GLOBREG = 2, SYM_KIND_3 = 3 };

class TupleType {
public:
    unsigned bits;
};

class Tuple {
public:
    int field_0;                                        // 0x00
    Tuple *next;                                        // 0x04
    int opcode;                                         // 0x08
    unsigned char kind;                                 // 0x0c
    unsigned char flags;                                // 0x0d  1: an instruction
    unsigned short field_e;                             // 0x0e
    TupleType type;                                     // 0x10
    int field_14;                                       // 0x14
    Tuple *prev;                                        // 0x18
    unsigned flags2;                                    // 0x1c
    int field_20;                                       // 0x20
    union {
        tagSYM *sym;                                    // 0x24  operand: the variable
        tagBV *killed;                                  // 0x24  operand of kind 10: the registers it destroys
    };
    tagSYM *reg;                                        // 0x28
    int field_2c;                                       // 0x2c
    Tuple *src;                                         // 0x30
    Tuple *dst;                                         // 0x34
};
enum { OP_LOAD = 0x518, OP_STORE = 0x519 };
enum { OPND_REG = 1, OPND_CALL_KILLS = 0xa };
enum { OPND_SUBREG = 0xf, OPND_NOT_REALLY_LAST = 0x200, OPND_LAST_USE = 0x4000 };

struct tagBLOCK {
    tagBLOCK *next;                                     // 0x00
    char pad_4[0x14];                                   // 0x04..0x17
    unsigned flags;                                     // 0x18
    Tuple *first;                                       // 0x1c
    Tuple *last;                                        // 0x20
    char pad_24[0x1c];                                  // 0x24..0x3f
    tagBV *physIn;                                      // 0x40  physical registers live at the top
};
enum { BLOCK_SPLIT_CHANGED = 0x40000 };

tagBV *__fastcall SbvCreateFrom(tagBV *from);
void __fastcall SbvCopy(tagBV *to, tagBV *from);
void __fastcall SbvMinus(tagBV *to, tagBV *from);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
void __fastcall SbvClrBit(tagBV *bv, unsigned long bit);
void __fastcall SbvFree(tagBV *bv);
Tuple *__fastcall ColMakeSplitPointOne(Tuple *t, unsigned long reg);

// The accessors check what they are given with an assertion, which a release build compiles as __assume. The code shows
// it: the kind is in al for the test (`mov al, [u+0xc] / cmp al, 1`), and the fields of the register symbol are read
// again for each test instead of being kept (docs/codegen.md, Thread-local state, has the same for `tls_8`).
static __forceinline bool IsReg(Tuple *op)
{
    unsigned char kind = op->kind;
    __assume(kind < 32);
    return kind == OPND_REG;
}

static __forceinline tagSYM *RegOf(Tuple *op)
{
    __assume(op->kind == OPND_REG);
    return op->reg;
}

// The number of the whole register that a physical register is a part of.
static __forceinline unsigned long PhysRegno(tagSYM *reg)
{
    __assume(reg->kind == SYM_PHYSREG);
    return reg->base->regno;
}

// `avail`: the registers of `regs` that nothing has touched since the last split point or definition of `sym`. When a use
// of `sym` finds none left, a new split point goes in front of it.
// @ 0x101b6ad0 exact
void __fastcall BlockSplits(tagBLOCK *block, tagSYM *sym, tagBV *regs)
{
    tagBV *live = SbvCreateFrom(block->physIn);
    tagBV *avail = SbvCreateFrom(regs);
    SbvMinus(avail, live);

    for (Tuple *t = block->first; t != block->last; t = t->next) {
        if (!(t->flags & 1))
            continue;
        if (t->opcode != OP_STORE) {
            for (Tuple *u = t->src; u; u = u->next) {
                if (IsReg(u) && RegOf(u) == sym) {
                    if (!avail->head) {
                        SbvCopy(avail, regs);
                        SbvMinus(avail, live);
                        ColMakeSplitPointOne(t->prev, sym->regno);
                        block->flags |= BLOCK_SPLIT_CHANGED;
                    }
                    break;
                }
            }
        }
        for (Tuple *u = t->src; u; u = u->next) {
            if (!IsReg(u))
                continue;
            if (RegOf(u)->kind == SYM_GLOBREG) {
                if (RegOf(u)->phys && (u->flags2 & OPND_LAST_USE) && !(u->flags2 & OPND_NOT_REALLY_LAST))
                    SbvClrBit(live, RegOf(u)->phys->regno);
            } else if (RegOf(u)->kind == SYM_PHYSREG) {
                if (u->sym->kind == SYM_KIND_3) {
                    if ((u->flags2 & OPND_LAST_USE) && !(u->flags2 & OPND_NOT_REALLY_LAST))
                        SbvClrBit(live, PhysRegno(RegOf(u)));
                } else {
                    SbvClrBit(avail, PhysRegno(RegOf(u)));
                }
            }
        }
        for (Tuple *u = t->dst; u; u = u->next) {
            if (IsReg(u)) {
                if (RegOf(u)->kind == SYM_GLOBREG) {
                    if (RegOf(u)->phys) {
                        SbvClrBit(avail, RegOf(u)->phys->regno);
                        SbvSetBit(live, RegOf(u)->phys->regno);
                    }
                } else if (RegOf(u)->kind == SYM_PHYSREG) {
                    SbvClrBit(avail, PhysRegno(RegOf(u)));
                    if (u->sym->kind == SYM_KIND_3)
                        SbvSetBit(live, PhysRegno(RegOf(u)));
                }
            } else if (u->kind == OPND_CALL_KILLS) {
                SbvMinus(avail, u->killed);
            }
        }
        if (t->opcode != OP_LOAD) {
            for (Tuple *u = t->dst; u; u = u->next) {
                if (IsReg(u) && RegOf(u) == sym) {
                    if (!(u->flags2 & OPND_SUBREG)) {
                        SbvCopy(avail, regs);
                        SbvMinus(avail, live);
                    }
                    break;
                }
            }
        }
    }

    SbvFree(live);
    SbvFree(avail);
}
