// Optimizes the expressions of a run of instructions, then propagates copies in it.
#include "accessors.h"
#include "context.h"
CHECKED_READ(line)
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    unsigned short line;
    unsigned short field_22;
    union { tagSYM *sym; struct { unsigned char size; unsigned char state; }; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
};
struct tagBLOCK { tagBLOCK *next; char field_4[0x14]; unsigned flags; Tuple *first; Tuple *last; };
struct BlockList { tagBLOCK *head; tagBLOCK *tail; };
struct tagFUNC { char field_0[8]; BlockList *blocks; char field_c[0x3c]; int firstLine; };

struct tagSYM { char field_0[0x18]; Tuple *def; };
Tuple *OptInstrExpr(Tuple *);
unsigned char GoptLocalForwardCopyPropagation(Tuple *);
unsigned char GoptLocalReverseCopyPropagation(Tuple *);
// @ 0x10162290 forced 0,1,2,3,4,5,6,7,8,9,10,15,16,11,12/13,14; frame align pad
void GoptOptimizeExpressionRange(Tuple *first, Tuple *last, tagFUNC *func)
{
    Tuple *next;
    Tuple *end = last->next;
    for (Tuple *t = first; t != end; t = next) {
        next = t->next;
        ((unsigned &)tlsContext.line) = t->line;
        if (Read_line(t))
            ((unsigned &)tlsContext.sourceLine) = Read_line(t) + func->firstLine;
        if (t->flags & 1 && t->state != 2)
            OptInstrExpr(t);
    }
    end = last->next;
    for (Tuple *t = first; t != end; t = next) {
        next = t->next;
        if (t->opcode == 0x510) {
            Tuple *dst = t->dst;
            if (1 << dst->kind & 6 && dst->sym->def && !GoptLocalForwardCopyPropagation(t))
                GoptLocalReverseCopyPropagation(t);
        }
    }
}
