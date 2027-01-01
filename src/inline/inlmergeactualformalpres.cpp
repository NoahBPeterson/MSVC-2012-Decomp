// build: ltcg /Ob1
// Counts the arguments of a call that can stand in directly for the parameters of the inlinee.
#include "fesymbol.h"
#include "symbol.h"
#include "tuple.h"
struct tagBLOCK;
struct tagPROBEINFO;
struct tagSYMLINK {
    int field_0;
    tagSYMBOL *symbol;
    int field_8;
    void *field_c;
    int field_10;
};
struct tagMOD;
struct initil;
#pragma pack(push, 1)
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
