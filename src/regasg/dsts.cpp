// Assigning registers to the destinations of tuples.
#include "regasg.h"
#include "context.h"

struct tagBV;
struct tagSBVNEXTPOS { void *node; unsigned bits[2]; };
unsigned long __fastcall SbvNextEx(tagBV *, tagSBVNEXTPOS *);
tagSYM *__fastcall RegFindAssignedReg(tagSYM *);
tagSYM *__fastcall RegAssign(Tuple *, Tuple *);
tagSYM *__fastcall RegGetSubReg(tagSYM *, int, int);
void __fastcall RegFixConflict(Tuple *, unsigned long);

// @ 0x101e2dd0 forced 0,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,1,24; counts entry=0 fill bi@1.0=0:0:0; speed off; cse L26#7 off; prio t first; reg t ebx
void __fastcall RegAssignDsts(Tuple *t)
{
    for (Tuple *u = t->dst; u; u = u->next) {
        if (u->kind == KIND_REG) {
            tagSYM *sym = u->reg;
            if (sym->field_8 == 1) {
                tagSYM *cls = (tagSYM *)sym->field_c;
                unsigned long reg = cls->field_20;
                if (reg < 0x160) {
                    tagSYM *held = tlsContext.regmap[reg];
                    if (held && held->field_8 == 3 && held->field_18)
                        RegFixConflict(t, reg);
                    if (u->sym->field_8 != 1)
                        tlsContext.regmap[reg] = cls;
                }
            } else {
                tagSYM *assigned = RegFindAssignedReg(sym);
                if (assigned == (tagSYM *)((REGTEMP *&)tlsContext.registers))
                    assigned = RegAssign(u, t);
                u->reg = RegGetSubReg(assigned, ((unsigned short)u->type.bits & 0xfff) * 8, u->sym->field_28 * 8);
            }
        } else if (u->kind == 0xa) {
            tagSBVNEXTPOS pos;
            tagBV *bv = (tagBV *)u->field_24;
            for (unsigned long reg = SbvNextEx(bv, &pos); reg != -1UL; reg = SbvNextEx(0, &pos)) {
                if (reg < 0x160) {
                    if (tlsContext.regmap[reg] && tlsContext.regmap[reg]->field_8 != 1)
                        RegFixConflict(t, reg);
                }
            }
        }
    }
}
