// Recognizes a pattern that amounts to a shift left by one.
#include "tuple.h"
#include "accessors.h"

extern Tuple *__fastcall PpFindUniqueDefSequence(Tuple *t, Tuple *limit, Tuple **out, int *count, int flag);

struct SymKind {
    char pad_0[8];
    unsigned char kind;                             // 0x08
};

static __forceinline unsigned SizeOf(Tuple *t)
{
    return (unsigned short)t->type.bits & 0xfff;
}

// Whether a tuple is a shift left of the constant one, and by what.
// @ 0x1019f650 forced 0,16,17,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15; reg _src$1 ecx; reg t259 ecx; reg t258 ecx; spill t259
Tuple *__fastcall PpIs1ShiftLeft(Tuple *t, Tuple *limit, Tuple **out, Tuple **out2, int *count)
{
    *count = 0;
    unsigned base = SizeOf(t);
    Tuple *def = PpFindUniqueDefSequence(t, limit, out2, count, 0);
    if (!def)
        return 0;
    if (def->opcode != 0x288 || base != SizeOf(def))
        return 0;
    Tuple *shifted = def->src;
    *out = def;
    Tuple *second = PpFindUniqueDefSequence(def, shifted, out2, count, 0);
    if (!second || second->opcode != 0x13b)
        return 0;
    Tuple *src = second->src;
    if (src->kind != 7 || src->field_28 != 1 || src->field_2c != 0)
        return 0;
    Tuple *next = def->src->next;
    if (next->kind != 1 || !next->field_28 || ((SymKind *)next->field_28)->kind != 1)
        return next;
    Tuple *third = PpFindUniqueDefSequence(def, next, out2, count, 1);
    if (third != def) {
        if (!third || third->opcode != 0x13b)
            return 0;
        return third->src;
    }
    return def->src->next;
}
