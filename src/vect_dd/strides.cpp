#include "block.h"
#include "vect.h"

struct tagSYM {
    char field_0[9];
    unsigned char flags;
    char field_a[0xe];
    // Read twice in DD_StrictSecondaryStrideFromPhi (tested against zero in memory, then loaded).
    Tuple *volatile definition;
};

// Returning the mask from a local keeps the full-width `and eax, imm` instead of `test al, imm`.
static __forceinline int BaseTypeMask(const TupleType &type)
{
    int mask = (1 << type.BaseType()) & 0x1e;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline int KindMask(unsigned char kind)
{
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

class DataDependence {
    static Tuple *DD_StrictSecondaryStrideFromPhi(Tuple *);
    static bool DD_SecondaryIVInializedProperly(Tuple *, Tuple *);
    static unsigned char DD_CollectConstant(Coefficient *, Tuple *, Tuple *);
};

// @ 0x101a1090 forced 0,12,1,2,3,4,5,6,7,10,8,9,11,13,14
Tuple *DataDependence::DD_StrictSecondaryStrideFromPhi(Tuple *phi)
{
    for (Tuple *input = phi->src; input; input = input->next) {
        if (!input->ud_link)
            continue;
        Tuple *def = input->ud_link->prev;
        if (!def || def->opcode != 0x510)
            continue;
        Tuple *src = def->src;
        if (!((1u << src->kind) & 6))
            continue;
        tagSYM *sym = src->sym;
        if (!sym->definition)
            continue;
        Tuple *update = sym->definition;
        if (update->opcode == 0x52c)
            for (Tuple *operand = update->src; operand; operand = operand->next)
                if (operand->kind == 7)
                    return operand;
    }
    return 0;
}

// @ 0x10165c60 forced 0,1,2,3,4,9,10,5,6,7,11,13,12,8
bool DataDependence::DD_SecondaryIVInializedProperly(Tuple *phi, Tuple *loop)
{
    if (!BaseTypeMask(phi->type))
        return false;
    Tuple *dst = phi->dst;
    if (KindMask(dst->kind) && dst->sym->definition)
        return false;
    if (dst->sym->flags & 2)
        return false;
    for (Tuple *src = phi->src; src; src = src->next) {
        if (src->ud_link) {
            Tuple *def = src->ud_link->prev;
            if (def->kind == 0x17 ||
                ((tagBLOCK *)Tuple::FindPrevOpcode(def, 0x591)->field_28)->loop_tuple != loop)
                return true;
        }
    }
    return false;
}

struct IntegerLeaf {
    char field_0[0x28];
    unsigned __int64 value;
};

// @ 0x101aa9b0 forced 0,4,5,9,10,11,14,15,1,2,3,12,13,6,8,7
unsigned char DataDependence::DD_CollectConstant(Coefficient *coeff, Tuple *expr, Tuple *value)
{
    bool positive = expr->opcode == 0x52c || (expr->opcode == 0x52d && value == expr->src);
    if (expr->opcode == 0x52e) {
        if (coeff->factor)
            return 0;
        coeff->factor = value;
    } else if (positive) {
        if (coeff->addend)
            return 0;
        coeff->addend = value;
    } else {
        if (coeff->addend)
            return 0;
        coeff->addend = Tuple::MakeIntConst(value->type, -((IntegerLeaf *)value)->value);
    }
    return 1;
}
