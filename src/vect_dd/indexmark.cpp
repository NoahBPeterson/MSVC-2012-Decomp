// Follow the definitions feeding a subscript and identify its induction variable.
#include "vect.h"
#include "sym.h"
#include "accessors.h"

struct tagBLOCK {
    char field_0[0xac];
    Tuple *loop;
};
struct PhysicalRegister {
    char field_0[8];
    unsigned char kind;
    char field_9[0x17];
    unsigned id;
};
extern const unsigned long RegAttrib[];
class DataDependence {
    static void DD_MarkNewCoeff(Tuple *, Tuple *);
    static Tuple *DD_MarkIndexExpression(Tuple *, Tuple *, int);
    static bool DD_IsAPseudoDimension(Tuple *);
};

CHECKED_READ(kind)

static __forceinline int registerMask(unsigned char kind)
{
    // The explicit zero branch keeps both mask operations in the generated code.
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// The original loads the previous tuple for each of the three tests; volatile keeps the loads apart.
static __forceinline Tuple *prevOf(Tuple *link)
{
    return *(Tuple *volatile *)&link->prev;
}

static __forceinline unsigned char kindOfPrev(Tuple *link)
{
    unsigned char kind = prevOf(link)->kind;
    __assume(kind < 64);
    return kind;
}

static __forceinline bool isInductionLink(Tuple *link)
{
    return link && prevOf(link) && kindOfPrev(link) == 0x1f && link == ((VectInfo *)prevOf(link)->field_3c)->iv;
}

// @ 0x1015f870 forced 0,16,17,18,19,20,21,22,23,1,10,11,2,9,3,4,5,6,7,8,12,13,15,14
Tuple *DataDependence::DD_MarkIndexExpression(Tuple *statement, Tuple *expr, int earliest)
{
    int pos = 1;
    Tuple *start = expr;
    expr->field_14 = (int)statement;
    if (expr->opcode == 0x52e) {
        Tuple *first = expr->src;
        for (Tuple *t = expr->src; t; t = t->next, ++pos) {
            if (!registerMask(Read_kind(t)) || (registerMask(Read_kind(t)) && t->sym->sdsu.definition))
                continue;
            if (isInductionLink(t->prev)) {
                if (pos == 1)
                    DD_MarkNewCoeff(first->next, expr);
                else
                    DD_MarkNewCoeff(first, expr);
                break;
            }
        }
    }
    for (Tuple *t = expr->src; t; t = t->next) {
        if (((1 << t->kind) & 6) && t->sym->sdsu.definition) {
            Tuple *item = DD_MarkIndexExpression(statement, t->sym->sdsu.definition, earliest);
            if ((unsigned)item->field_2c < (unsigned)earliest) {
                earliest = item->field_2c;
                start = item;
            }
        }
    }
    return start;
}

// @ 0x101a9030 forced 0,3,4,5,10,11,12,13,14,16,17,18,19,21,20,22,23,1,2,6,7,8,9/15; unspill k1; copyprop L12#2 off; copyprop L14#7 off
bool DataDependence::DD_IsAPseudoDimension(Tuple *operand)
{
    unsigned char kind = operand->kind;
    if (kind == 7 && (operand->condition & 31) == 31)
        return false;
    bool one = true;                            // the original compares with a register that holds 1
    if (registerMask(Read_kind(operand)) && !(registerMask(Read_kind(operand)) && operand->sym->sdsu.definition) &&
        isInductionLink(operand->prev))
        return false;
    if (kind == 7)
        return true;
    if ((1 << kind) & 0x66) {
        if (kind == one) {
            PhysicalRegister *reg = (PhysicalRegister *)operand->reg;
            if (reg && reg->kind == one && (RegAttrib[reg->id] & 4))
                return false;
        }
        Tuple *link = operand->prev;
        if (link && (link->field_14 & ~3)) {
            Tuple *def = link->prev;
            if (def->kind == 0x17 || !Tuple::FindBlock(def)->loop)
                return true;
        }
    }
    return false;
}
