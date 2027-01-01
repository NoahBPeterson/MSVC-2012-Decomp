// Finds the instruction that uses the value of an operand, and follows it through plain moves.
#include "fesymbol.h"
#include "accessors.h"
// Finds the use of a tuple's value, looking through copies, and hands out the operand that uses it.
#include "flowblocks.h"
class BottomUpInformation {
};
struct tagCALLGRAPHNODE {
    char field_0[0x50];
    BottomUpInformation info;
};
#pragma pack(push, 1)
#pragma pack(pop)
struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[0xf];
    Tuple *def;
    char field_1c[0x20];
    Tuple *use;
    int field_40;
    unsigned char manyDefs : 1;
};

inline int hasSymbol(Tuple *t)
{
    return (1u << t->kind) & 6;
}

CHECKED_READ(def)
CHECKED_READ(sym)
CHECKED_READ(kind)
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (!found)
        return 0;
    return found;
}
static __forceinline bool HasDefinition(Tuple *t)
{
    unsigned char kind = t->kind;
    return In(kind, 6) && t->sym->def;
}
// @ 0x1010e740 forced 0,1,2,15,16,19,3,4,5,6,7,8,12,13,9,10,14,17,18,11; reg _sym$1 edx; reg _src$1 ecx
Tuple *WpaBUFindUse(Tuple *t, Tuple **operand)
{
    Tuple *use = 0;
    *operand = 0;
    if (In(Read_kind(t), 6) && Read_def(t->sym)) {
        Tuple *def = t->sym->def;
        use = Tuple::FindUseSym(def, Read_sym(def->dst), operand);
    } else if (In(Read_kind(t), 6)) {
        tagSYM *sym = t->sym;
        if (sym->kind == 3 && !sym->manyDefs) {
            use = sym->use;
            if (use) {
                for (Tuple *src = use->src; src; src = src->next) {
                    if (src->kind == 2 && src->sym == sym) {
                        *operand = src;
                        break;
                    }
                }
            }
        }
    }
    if (use && use->opcode == 0x510) {
        Tuple *nextOperand;
        Tuple *next = WpaBUFindUse(use->dst, &nextOperand);
        if (next) {
            use = next;
            *operand = nextOperand;
        }
    }
    return use;
}
