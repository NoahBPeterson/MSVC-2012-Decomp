// The spill list.
#include "fleet/ncolor_internal_s003.h"
#include "pool.h"
#include "context.h"

struct tagSYM {
    unsigned bits;
    char pad[8];
    tagSYM *field_c;                                // 0xc
};

extern const TupleType g_103fa31c;
extern const TupleType g_103fa318;
extern const TupleType g_103fa314;

struct SpillNode {
    SpillNode *next;                                // 0x0
    tagSYM *sym;                                    // 0x4
    unsigned reg;                                   // 0x8
    unsigned position;                              // 0xc
};

// @ 0x10220ea0 exact
void NColAddToPhysregSpillList(tagSYM *sym, unsigned reg, unsigned position)
{
    tagSYM *s = sym;
    if (!TupleType::EquivType(*(TupleType *)sym, *(TupleType *)&g_103fa314.bits) &&
        !TupleType::EquivType(*(TupleType *)sym, *(TupleType *)&g_103fa318.bits) &&
        !TupleType::EquivType(*(TupleType *)sym, *(TupleType *)&g_103fa31c.bits)) {
        unsigned kind = (sym->bits >> 12) & 0x1f;
        if (!(kind == 12 && ((unsigned short)sym->bits & 0xfff) <= 0x10) &&
            !(kind == 13 && ((unsigned short)sym->bits & 0xfff) <= 0x10) &&
            !(kind == 14 && ((unsigned short)sym->bits & 0xfff) <= 0x10))
            s = sym->field_c;
    }
    SpillNode *node = (SpillNode *)getmem(8, 16);
    node->sym = s;
    node->reg = reg;
    node->position = position;
    node->next = (SpillNode *)((void *&)tlsContext.tls_f660);
    ((void *&)tlsContext.tls_f660) = node;
}
