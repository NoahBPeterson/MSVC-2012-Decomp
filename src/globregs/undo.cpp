// Undoing a global-register candidate: remove the register uses a candidate added.
#include "context.h"
struct tagSYM;
class Tuple;

// The per-symbol record of the global registers that refer to it (globregs.obj).
struct tagGRINFO {
    char pad_0[8];
    int useCount;                               // 0x08
    char pad_c[4];
    Tuple *firstUse;                            // 0x10
};

struct tagFUNC {
    char pad_0[0x48];
    int lineBase;                               // 0x48
};

struct SymExtra0c {
    char pad_0[0x10];
    int field_10;                               // 0x10
};

struct tagSYM {
    char pad_0[8];
    unsigned char kind;                         // 0x08
    unsigned char field_9;
    unsigned char field_a;                      // 0x0a
    char pad_b;
    SymExtra0c *field_c;                        // 0x0c
    char pad_10[8];
    int field_18;                               // 0x18
    char pad_1c[0x1c];
    tagGRINFO *regInfo;                         // 0x38
    tagSYM *parent;                             // 0x3c
};

class Tuple {
public:
    void *vtable;                               // 0x00
    Tuple *next;                                // 0x04
    int opcode;                                 // 0x08
    unsigned char kind;                         // 0x0c
    unsigned char flags;                        // 0x0d
    char pad_e[0xe];
    unsigned operandFlags;                      // 0x1c
    unsigned short line;                        // 0x20
    char pad_22[2];
    tagSYM *sym;                                // 0x24
    tagSYM *reg;                                // 0x28
    char pad_2c[4];
    Tuple *src;                                 // 0x30
    Tuple *dst;                                 // 0x34

    static Tuple *__fastcall ChangeToSym(Tuple *);
    static void __fastcall Remove(Tuple *, int);
};

int __fastcall CanRemoveDeadDef(Tuple *);
void __fastcall LoLegalize(Tuple *);
Tuple *__fastcall MscFixUpAlignmentAndSizeMismatch(Tuple *);
Tuple *__fastcall GrgChangeRegToImmed(Tuple *, Tuple *, tagSYM *);

// Reads through accessors with an assertion (docs/codegen.md, Reading fields).
static __forceinline unsigned char KindOf(Tuple *op)
{
    __assume(op != 0);
    return op->kind;
}

static __forceinline bool IsCandidateOperand(Tuple *op, tagSYM *sym)
{
    if (KindOf(op) != 1)
        return false;
    tagSYM *opSym = op->sym;
    return opSym == sym || (KindOf(op) == 1 && op->reg && op->reg->kind == 2 && opSym->parent == sym);
}

// @ 0x100ce260 forced 0,15,23,16,17,24,25,33,34,35,37,39,40,26,27,28,29,30,31,32,22,38/1,2,3,5,6,7,8,9,10,11,4,12,13,14,18,19,20,21,36; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1
void __fastcall UndoRegCandidate(tagFUNC *func, tagSYM *sym, Tuple *limit)
{
    tagGRINFO *info = sym->regInfo;
    Tuple *instr = info->firstUse;
    Tuple *op;

    if (instr->opcode == 0x518) {
        Tuple *marker = instr;
        instr = instr->next;
        if (!instr) {
            op = limit;
        } else {
            op = instr->src;
            for (;;) {
                if (op) {
                    if (IsCandidateOperand(op, sym))
                        break;
                    op = op->next;
                    continue;
                }
                instr = instr->next;
                if (!instr)
                    break;
                op = instr->src;
            }
        }
        if (instr == limit)
            return;
        Tuple::Remove(marker, 0);
    } else {
        for (op = instr->dst; op; op = op->next) {
            if (IsCandidateOperand(op, sym))
                break;
        }
        if (op->operandFlags & 0xf)
            return;
        --info->useCount;
        if (sym->kind == 3
            && !sym->field_18
            && !sym->field_c->field_10
            && op == instr->dst
            && !op->next
            && !(sym->field_a & 2)
            && CanRemoveDeadDef(instr)) {
            Tuple::Remove(instr, 0);
            return;
        }
    }

    tlsContext.line = instr->line;
    if (instr->line)
        tlsContext.sourceLine = instr->line + func->lineBase;

    if (sym->kind == 0xd) {
        GrgChangeRegToImmed(instr, op, sym);
    } else {
        Tuple::ChangeToSym(op);
        if (op->operandFlags & 0x80) {
            LoLegalize(instr);
        } else {
            LoLegalize(instr);
            MscFixUpAlignmentAndSizeMismatch(instr);
        }
    }
}
