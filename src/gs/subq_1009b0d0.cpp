// build: ltcg
// GSOptCheckOffsetAndScale (gs.obj): decompose an address operand into symbol, offset and scale.
// Recursive over the definition of a register operand; the constants found are folded into *poffset / *pscale.

#include "tuple.h"
#include "accessors.h"

struct tagSYM;



struct tagSYM {
    unsigned type;                                  // 0
    char pad_4[0x14];
    Tuple *def;                                     // 0x18: its only definition
};

CHECKED_READ(def)
CHECKED_READ(value)

// 0x100ae740 (src/tuple/fix_integer.cpp has its marker). Its body is here because the link knows from it that the call
// reads no memory.
__declspec(noinline) __int64 Tuple::FixIval(__int64 value, TupleType type)
{
    unsigned shift = (8 - (type.bits & 0xfff)) * 8;
    unsigned base = (type.bits >> 12) & 31;
    if (base == 2 || base == 4)
        value &= ~0ui64 >> shift;
    else
        value = (value << shift) >> shift;
    return value;
}

// The kinds with a symbol whose definition can be followed.
static __forceinline int IsRegister(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x1009b0d0 forced 0,1,2,32,3,5,6,7,8,9,12,13,14,15,16,17,23,30,27,28,29~,4,24,25,10,31,26,11,18,19,20,21,22; reg t296 esi
int __fastcall GSOptCheckOffsetAndScale(Tuple *t, tagSYM **psym, unsigned __int64 *poffset, unsigned __int64 *pscale)
{
    if (t->kind == 7) {
        *poffset = t->value;
        return 1;
    }
    if (t->kind == 2) {
        *psym = t->sym;
        return 1;
    }
    if (!IsRegister(t) || !Read_def(t->sym))
        return 0;
    Tuple *def = Read_def(t->sym);
    Tuple *operand;
    Tuple *constant;
    do {
        switch (def->opcode_u32) {
        case 0x514:
            if (!((1 << def->dst->type.base()) & 0x1e) || !((1 << def->src->type.base()) & 0x1e))
                return 0;
            if (!GSOptCheckOffsetAndScale(def->src, psym, poffset, pscale))
                return 0;
            continue;                                   // to the tail below
        case 0x52c:
        case 0x52e:
            operand = def->src;
            constant = def->src->next;
            if (operand->kind == 7) {
                operand = def->src->next;
                constant = def->src;
            }
            break;
        case 0x530:
            operand = def->src;
            constant = operand->next;
            break;
        default:
            return 0;
        }
        if (constant->kind != 7)
            return 0;
        if (!GSOptCheckOffsetAndScale(operand, psym, poffset, pscale))
            return 0;
        switch (def->opcode_u32) {
        case 0x52c:
            *poffset += constant->value;
            break;
        case 0x52e:
            *poffset *= Read_value(constant);
            if (*psym) {
                *pscale *= Read_value(constant);
                *pscale = Tuple::FixIval(*pscale, def->type);
            }
            break;
        default:
            if (Read_value(constant) >= 0x40)
                return 0;
            *poffset <<= Read_value(constant);
            if (*psym) {
                *pscale <<= Read_value(constant);
                *pscale = Tuple::FixIval(*pscale, def->type);
            }
            break;
        }
    } while (0);
    *poffset = Tuple::FixIval(*poffset, def->type);
    return 1;
}
