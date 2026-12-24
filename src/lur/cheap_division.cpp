// Check the divisor and, for nonconstants, the loop holding its definition.
#include "lur.h"

struct tagSYMBOL {
    char field_0[0x10];
    unsigned field_10;
};

struct tagSYM {
    char field_0[8];
    unsigned char kind;
    unsigned char flags9;
    unsigned char flagsA;
    char field_b;
    tagSYMBOL *symbol;
    char field_10[0x34];
    unsigned char flags44;
};

struct DivisionBlock {
    char field_0[0xac];
    tagLOOP *owner;
};

enum FPMOperation { FPM_OP_11 = 11 };
unsigned char FPMOperationIsAllowed(FPMOperation);
class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;

// @ 0x101aa560 forced 0,3,20,1,2,4,9,10,11,12,16,18,19,13,14,15,17/5,6,7,8
int LurCheapDivision(tagLOOP *loop, Tuple *t)
{
    if ((t->type.bits & 0x1f000) == 0x5000 && !FPMOperationIsAllowed(FPM_OP_11))
        return 0;
    Tuple *divisor = t->src->next;
    unsigned char kind = divisor->kind;
    if ((1u << kind) & 0x180)
        return 1;
    if (NoCodeGenPass.value) {
        if (kind != 1 && (kind != 2 || !(divisor->sym->flags44 & 4)))
            return 0;
    } else if (kind != 1) {
        if (kind != 2)
            return 0;
        tagSYM *sym = divisor->sym;
        if (sym->symbol->field_10)
            return 0;
        if (sym->kind != 4 && sym->kind != 3 && sym->kind != 5 && sym->kind != 6)
            return 0;
        if ((sym->flags9 & 2) && (sym->flagsA & 0x80))
            return 0;
    }
    Tuple *def = divisor->ud_link;
    if (!def)
        return 0;
    return loop != ((DivisionBlock *)Tuple::FindBlock(def->prev))->owner;
}
