// Assigning registers to the sources and destinations of tuples.
#include "regasg.h"
#include "context.h"

tagSYM *__fastcall RegFindAssignedReg(tagSYM *);
Tuple *__fastcall RegFindInDstList(tagSYM *, Tuple *);
tagSYM *__fastcall RegGetSubReg(tagSYM *, int, int);

// @ 0x101e2f20 exact
void __fastcall RegAssignSrcs(Tuple *t)
{
    for (Tuple *u = *(Tuple **)((char *)t + 0x30); u; u = u->next) {
        if (u->kind != KIND_REG)
            continue;
        tagSYM *s = (tagSYM *)u->field_28;
        if (s->kind == 1) {
            if (((tagSYM *)u->field_24)->kind == 1)
                continue;
            // field_c points at the register-class symbol, whose field_20 is the register number the
            // regmap slot is indexed by; a class-register source with the flag set frees its slot here.
            tagSYM *cls = (tagSYM *)s->field_c_int;
            unsigned rnum = cls->number_int;
            if (rnum < 0x160 && tlsContext.regmap[rnum] == cls && (*(unsigned *)((char *)u + 0x1c) & 0x4000))
                tlsContext.regmap[rnum] = 0;
            continue;
        }
        tagSYM *assigned = RegFindAssignedReg(s);
        u->field_28 = (int)RegGetSubReg(assigned,
            (*(unsigned short *)((char *)u + 0x10) & 0xfff) * 8,
            ((tagSYM *)u->field_24)->offset * 8);
        if (RegFindInDstList(s, t))
            continue;
        tlsContext.regmap[assigned->number_int] = 0;
    }
}
