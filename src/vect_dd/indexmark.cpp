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

static __forceinline Tuple *definition(Tuple *operand)
{
    if ((1u << (operand->kind & 31)) & 6)
        return operand->sym->sdsu.definition;
    return 0;
}

CHECKED_READ(prev)
CHECKED_READ(kind)

static __forceinline int registerMask(unsigned char kind)
{
    // The explicit zero branch keeps both mask operations in the generated code.
    int mask = (1u << (kind & 31)) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline bool inductionVariable(Tuple *operand)
{
    // The original checks the register class here and again on the definition lookup.
    if (registerMask(Read_kind(operand)) && !(registerMask(Read_kind(operand)) && operand->sym->sdsu.definition)) {
        Tuple *link = operand->prev;
        if (link && Read_prev(link) && Read_kind(Read_prev(link)) == 0x1f)
            return ((VectInfo *)Read_prev(link)->field_3c)->iv == link;
    }
    return false;
}

// @ 0x1015f870 open 89% frame: the local slots and the reloaded induction-variable link still differ
Tuple *DataDependence::DD_MarkIndexExpression(Tuple *statement, Tuple *expr, int earliest)
{
    Tuple *start = expr;
    expr->field_14 = (int)statement;
    if (expr->opcode == 0x52e) {
        int pos = 1;
        Tuple *first = expr->src;
        for (Tuple *t = first; t; t = t->next, ++pos) {
            if (!((1u << (Read_kind(t) & 31)) & 6) || definition(t))
                continue;
            Tuple *link = t->prev;
            if (link && Read_prev(link) && Read_kind(Read_prev(link)) == 0x1f &&
                ((VectInfo *)Read_prev(link)->field_3c)->iv == link) {
                DD_MarkNewCoeff(pos == 1 ? first->next : first, expr);
                break;
            }
        }
    }
    for (Tuple *t = expr->src; t; t = t->next) {
        if (((1u << (t->kind & 31)) & 6) && t->sym->sdsu.definition) {
            Tuple *item = DD_MarkIndexExpression(statement, t->sym->sdsu.definition, earliest);
            if ((unsigned)item->field_2c < (unsigned)earliest) {
                earliest = item->field_2c;
                start = item;
            }
        }
    }
    return start;
}

// @ 0x101a9030 open 84% regalloc: kind reloads and the placement of the physical register test differ
bool DataDependence::DD_IsAPseudoDimension(Tuple *operand)
{
    if (Read_kind(operand) == 7 && (operand->condition & 31) == 31)
        return false;
    if (inductionVariable(operand))
        return false;
    if (operand->kind == 7)
        return true;
    if ((1u << (operand->kind & 31)) & 0x66) {
        if (operand->kind == KIND_REG) {
            PhysicalRegister *reg = (PhysicalRegister *)operand->reg;
            if (reg && reg->kind == 1 && (RegAttrib[reg->id] & 4))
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
