// build: ltcg /Ob1
#include "symbol.h"
#include "tuple.h"
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;
    int field_24;
    unsigned long number;
    char field_2c[8];
    unsigned char kind, field_35, flags36;
    char field_37[4];
    unsigned typeInfo;
};
#pragma pack(pop)
Tuple *EhFuncletTuples(Tuple *);
void SbvSetBit(tagBV *, unsigned long);

// The scalar pointer survives this call in edx.
int WpaSymIsSafe(tagSYM *sym)
{
    tagSYMBOL *symbol = sym->base->symbol;
    return symbol && symbol->kind == 1 && (symbol->typeInfo & 0x1e0) != 0x40 &&
           !(symbol->flags & 0x2000);
}

// @ 0x100ce9a0 forced 0,18,19,20,1,2,3,4,15,16,5,14,6,7,8,9,10,11,12,13,21,17
void WpaTDCollectOriginallyRefdScalars(tagFUNC *func, Tuple *t, tagBV *refs)
{
    for (; t; t = t->next) {
        switch (t->opcode) {
        case 0x555:
            break;
        case 0x579:
            WpaTDCollectOriginallyRefdScalars(func, EhFuncletTuples(t), refs);
            break;
        default:
            if (!(t->flags & TUPLE_IS_INSTR))
                break;
            for (Tuple *src = t->src; src; src = src->next) {
                if (src->kind != 2)
                    continue;
                tagSYM *sym = src->sym->base;
                unsigned type = sym->type.BaseType();
                if (type != 6 && type != 7 && WpaSymIsSafe(sym) && !sym->base->next &&
                    sym->base->symbol && (sym->base->symbol->flags36 & 0x20) && refs)
                    SbvSetBit(refs, sym->symbol->number);
            }
        }
    }
}
