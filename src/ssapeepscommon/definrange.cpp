// PpSsaDefInRange scans the inclusive range [first, last]. A write can
// invalidate an indirect operand either directly or through its address.
struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[3];
    tagSYM *parent;
    char field_10[0x10];
    unsigned number;
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind;
    unsigned char flags;
    char field_e[0x28 - 0xe];
    tagSYM *reg;
    unsigned field_2c;
    Tuple *src;
    Tuple *dst;

    unsigned char get_kind();
    tagSYM *get_reg();
};

struct RegisterTable {
    char field_0[0x458];
    tagSYM *field_458;
    char field_45c[0x4bc - 0x45c];
    tagSYM *field_4bc;
    char field_4c0[0x520 - 0x4c0];
    tagSYM *field_520;
};
extern __declspec(thread) RegisterTable *tls_113f4;
extern __declspec(thread) int tls_1073c;
int ItfPartialInterf(Tuple *, Tuple *);
int PpSsaIndir1Overlaps2(Tuple *, Tuple *);

#include "accessors.h"
CHECKED_READ(reg)

static __forceinline bool isRegister(Tuple *leaf)
{
    return leaf->get_kind() == 1 && leaf->get_reg() && leaf->get_reg()->kind == 1;
}

static __forceinline bool clobbersRegister(Tuple *t)
{
    if (t->kind != 0x14 && t->opcode != 0x548 && t->opcode != 0x54a)
        return false;
    if (t->opcode >= 0x577 && t->opcode < 0x57e)
        return false;
    switch (t->opcode) {
    case 0x548:
    case 0x56f:
    case 0x571:
    case 0x573:
    case 0x575:
    case 0x576:
    case 0x57e:
    case 0x586:
    case 0x587:
    case 0x589:
        return true;
    default:
        return false;
    }
}

// @ 0x100dd970 open 79% layout: the mode-1 register test is cold and the original retains ecx through both get_reg calls
Tuple *__fastcall PpSsaDefInRange(Tuple *first, Tuple *last, Tuple *leaf)
{
    if (tls_1073c == 1 && leaf->kind == 1 && leaf->reg && leaf->reg->kind == 1) {
        if (Read_reg(leaf)->parent->number == tls_113f4->field_4bc->number ||
            Read_reg(leaf)->parent->number == tls_113f4->field_458->number ||
            Read_reg(leaf)->parent->number == tls_113f4->field_520->number)
            return first;
    }
    int indirect;
    if (leaf->kind == 6)
        indirect = 1;
    else
        indirect = 0;
    for (Tuple *t = first; t != last->next; t = t->next) {
        if (isRegister(leaf) && clobbersRegister(t))
            return t;
        if (isRegister(leaf) && t->kind == 0x14 && t->opcode != 0x577)
            continue;
        if (!(t->flags & 1) && t->opcode != 0x577)
            continue;
        for (Tuple *d = t->dst; d; d = d->next) {
            if (ItfPartialInterf(d, leaf) &&
                (!indirect || d->kind != 6 || PpSsaIndir1Overlaps2(d, leaf)))
                return t;
            if (indirect) {
                if (leaf->src && ItfPartialInterf(d, leaf->src))
                    return t;
                if (leaf->dst && ItfPartialInterf(d, leaf->dst))
                    return t;
            }
        }
    }
    return 0;
}
