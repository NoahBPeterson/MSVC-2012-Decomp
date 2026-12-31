// build: ltcg /Ob1
// Counts the arguments of a call that can stand in directly for the parameters of the inlinee.
#include "tuple.h"
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
struct tagSYMLINK {
    int field_0;
    tagSYMBOL *symbol;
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
struct tagMOD;
struct initil;
#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *link;                // 0x00
    int field_4;
    tagMOD *mod;                    // 0x08
    tagSYMBOL *segment;             // 0x0c
    int field_10;
    int field_14;
    int offset;                     // 0x18
    int size;                       // 0x1c
    unsigned flags;                 // 0x20
    int field_24[4];
    unsigned char storage;          // 0x34
    unsigned char field_35;
    unsigned char field_36;
    initil *init;                   // 0x37
    unsigned bits;                  // 0x3b
    unsigned char field_3f;
    unsigned char field_40;
    unsigned char field_41;
    unsigned char field_42;
    int alignment;                  // 0x43
    char field_47[13];
    tagSYMBOL **field_54;           // 0x54
    struct tagFUNCINFO *info;       // 0x58
    unsigned field_5c;
};
#pragma pack(pop)
struct tagFUNCINFO {
    char field_0[0xf3];
    unsigned char directParams;
};
__declspec(noinline) tagSYMBOL *GetCandidateEntry(Tuple *t)
{
    Tuple *target = t->src;
    if (target->kind == 4)
        return target->symbol;
    return target->sym->owner->symbol;
}
__declspec(noinline) int WvmParamIsDirectSubstCandidate(tagSYMBOL *sym, int number)
{
    if (number > 8)
        return 0;
    return 1 << (number - 1) & sym->info->directParams;
}
int WvmTupIsRPCandidate(Tuple *, unsigned long *);
// @ 0x101c9eb0 exact
unsigned char InlMergeActualFormalPres(Tuple *t)
{
    tagSYMBOL *callee = GetCandidateEntry(t);
    Tuple *arg = t->src->next;
    unsigned char merged = 0;
    int number = 1;
    for (; arg; arg = arg->next) {
        if (1 << arg->kind & 6) {
            Tuple *def = arg->sym->def;
            if (def && (def->opcode == 0x50d || def->opcode == 0x524)) {
                if (WvmParamIsDirectSubstCandidate(callee, number)) {
                    Tuple *value = def->src;
                    if (1 << value->kind & 0x180 || value->kind == 3 || WvmTupIsRPCandidate(value, 0))
                        merged++;
                }
                number++;
            }
        }
    }
    return merged;
}
