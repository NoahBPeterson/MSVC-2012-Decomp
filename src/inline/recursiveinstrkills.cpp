// Whether an instruction writes something that the expression tree of a leaf reads.
#include "tuple.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
struct tagSYMLINK {
    int field_0;
    int field_4;
    int field_8;
    void *field_c;
    int field_10;
};
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    union { tagSYMLINK *owner; tagSYM *first; };
    tagSYM *next;
    int field_14;
    Tuple *def;
    int field_1c;
    int number;
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
    int field_38;
    Tuple *last;
};
// Whether something other than the tuples that name the variable can read or write it.
static __forceinline bool Escapes(tagSYM *sym)
{
    if (sym->field_9 & 2)
        return true;
    unsigned char kind = sym->kind;
    return !(kind == 4 || kind == 3 || kind == 5 || kind == 6);
}
static __forceinline bool IsCall(Tuple *t)
{
    unsigned char kind = t->kind;
    return kind == 0xe || kind == 0x12;
}
int InstrKills(Tuple *, Tuple *);
// @ 0x100bb0d0 forced 0,1,15,21,22,23,24,25,16,17,19,20,9,10,11,26,27,18,2,3,4,14,5,12,13,6,7,8
int RecursiveInstrKills(Tuple *t, Tuple *leaf)
{
    Tuple *def = leaf->sym->def;
    if (IsCall(def)) {
        if (IsCall(t))
            return 1;
        for (Tuple *dst = t->dst; dst; dst = dst->next) {
            unsigned char kind = dst->kind;
            if (kind == 2) {
                if (Escapes(dst->sym))
                    return 1;
            } else if (kind == 6)
                return 1;
        }
    }
    for (Tuple *src = def->src; src; src = src->next) {
        unsigned char kind = src->kind;
        if (1 << kind & 6 && src->sym->def) {
            if (RecursiveInstrKills(t, src))
                return 1;
        } else if (kind == 2 || kind == 6) {
            if (InstrKills(t, src))
                return 1;
        }
    }
    return 0;
}
