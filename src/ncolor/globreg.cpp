// Rewrite references to a spilled global register, preserving volatile memory transfers.
#include "accessors.h"
#include "context.h"

CHECKED_READ(line)

struct tagSYM { unsigned type; tagSYM *value; };
struct tagFUNC {
    char pad_0[0x48];
    unsigned lineBase;
};
enum tagMEMPOOL : int;

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    TupleType type;
    int field_14, field_18;
    unsigned operandFlags;
    unsigned short line;
    tagSYM *sym, *reg;
    int field_2c;
    Tuple *src, *dst;

    static Tuple *FindReg(Tuple *, tagSYM *);
    static Tuple *ChangeToSym(Tuple *);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *Volatilize(Tuple *, int);
    static int HasVolatile(Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
};

void LoLegalize(Tuple *);
Tuple *MscFixUpAlignmentAndSizeMismatch(Tuple *);

// @ 0x10186680 forced 0,10,1,2,3,5,6,9,11,19,12,13,18,20,21,22,23,24,26,4,25,14,17/7,8,15,16
void NColSpillGlobregInInstr(tagFUNC *func, Tuple *instr, tagSYM *reg, Tuple *home)
{
    int fix = 0;
    int late = 0;
    for (Tuple *src = instr->src; src; src = src->next) {
        if (src->kind == 1 && src->reg == reg) {
            if (src->operandFlags & 0x80)
                late = 1;
            else
                fix = 1;
            Tuple::ChangeToSym(src);
            if (home) {
                Tuple *load = Tuple::MakeUnary(0x510, src->type, Tuple::Copy(src, (tagMEMPOOL)0), home,
                                               Tuple::InsertBefore, instr);
                if (Tuple::HasVolatile(home))
                    Tuple::Volatilize(load, 0);
            }
        }
    }
    for (Tuple *dst = instr->dst; dst; dst = dst->next) {
        if (dst->kind == 1 && dst->reg == reg) {
            Tuple::ChangeToSym(dst);
            if (home) {
                Tuple *store = Tuple::MakeUnary(0x510, home->type, home, dst, Tuple::InsertAfter, instr);
                if (Tuple::HasVolatile(home))
                    Tuple::Volatilize(store, 0);
            }
            fix = 1;
        }
    }
    ((unsigned &)tlsContext.line) = instr->line;
    if (instr->line)
        ((unsigned &)tlsContext.sourceLine) = func->lineBase + instr->line;
    if (fix) {
        LoLegalize(instr);
        MscFixUpAlignmentAndSizeMismatch(instr);
    }
    if (late)
        LoLegalize(instr);
}

Tuple *CmdInsertEnter(tagSYM *, tagSYM *, Tuple *);
Tuple *CmdInsertExit(tagSYM *, tagSYM *, Tuple *);
