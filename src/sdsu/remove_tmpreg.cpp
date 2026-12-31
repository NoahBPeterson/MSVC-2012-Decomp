// Takes a temporary register out of an instruction's destinations, freeing its home symbol when nothing else needs it.
#include "tuple.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
struct tagSYM {
    TupleType type;
    int field_4;
    unsigned char kind;
    unsigned char field_9;
    unsigned char field_a;
    unsigned char flags;            // 0xb
    tagSYM *home;                  // 0xc
    int field_10[2];
    Tuple *def;                     // 0x18
    int field_1c;
    unsigned long regNumber;        // 0x20
    unsigned long field_24;
};
static __forceinline bool HasDef(Tuple *leaf)
{
    return (1 << leaf->kind & 6) && leaf->sym->def;
}
void SymFree(tagSYM *);
void ColRemoveGlobregFromHashTable(tagSYM *, int);
// @ 0x100607b0 forced 0,1,3,5,14,16,17,19,21,22,24,25,15,6,18,20,23/2,4,7,8,9,10,11,12,13; reg t340 eax; reg t343 eax
int remove_tmpreg(Tuple *instr, Tuple *leaf)
{
    tagSYM *home = leaf->sym->home;
    if (((unsigned short)leaf->type.bits & 0xfff) == home->field_24 && (leaf == instr->dst || !Tuple::FindReg(instr->src, leaf->sym))) {
        SymFree(home);
        if (leaf->reg->kind == 2)
            ColRemoveGlobregFromHashTable(leaf->reg, 0);
    }
    Tuple *prev = 0;
    if (instr->kind == 0x15)
        for (Tuple *call = (Tuple *)instr->field_3c; call; call = call->next) {
            Tuple *d = Tuple::FindDstSym(call, leaf->sym);
            if (d) {
                if (d->reg->kind == 1)
                    Tuple::ReplaceDst(call, d, Tuple::MakePhysReg(leaf->reg->regNumber, leaf->type));
                else {
                    d->sym->def = 0;
                    Tuple::ChangeToSym(d);
                }
                break;
            }
        }
    tagSYM *reg = leaf->reg;
    if (reg->kind == 1) {
        Tuple::ReplaceDst(instr, leaf, Tuple::MakePhysReg(leaf->reg->regNumber, leaf->type));
        reg->field_a &= ~0x40;
        return 0;
    }
    for (Tuple *d = instr->dst; d && d != leaf; d = d->next)
        prev = d;
    if (prev)
        prev->next = leaf->next;
    else
        instr->dst = leaf->next;
    if (1 << leaf->kind & 0x60)
        Tuple::RemoveMemRefRegs(instr, leaf);
    Tuple::Free(leaf);
    return 1;
}
