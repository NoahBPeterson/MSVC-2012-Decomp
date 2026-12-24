// Looks for the selections and branches of a loop that are a minimum or maximum.
#include "statements_b163.h"

// A selection `a < b ? c : d`, taken apart.
struct QuestionInfo {
    Tuple *instr;                  // 0
    Tuple *field_4, *field_8, *field_c, *field_10;
    Tuple *use;                    // 0x14
    Tuple *field_18;
    Tuple *dst;                    // 0x1c
    Tuple *trueValue;              // 0x20
    Tuple *falseValue;             // 0x24
    unsigned char cond;            // 0x28
};
struct CondSetter { char field_0[0x10]; Tuple *instr; };

bool MscQuestionCanBuild(Tuple *t, QuestionInfo &info);
bool VECT_TryCreateMinMaxStmt(Tuple *cmp, QuestionInfo &info, Tuple *loop);

static __forceinline bool IsBranchOpcode(unsigned op)
{
    if (op == 0x54d)
        return true;
    if (op <= 0x5bb)
        return false;
    return op < 0x71d && op != 0x627 && op != 0x63f && op != 0x6ae && op != 0x6af;
}

// @ 0x101a7350 open
void __fastcall sub_101a7350(tagFUNC *func, Tuple *loop, int)
{
    tagBLOCK *end = BlockOf(LoopOf(loop)->exit);
    for (tagBLOCK *stmt = BlockOf(LoopOf(loop)->body); stmt != end; stmt = NextStatement(stmt)) {
        for (Tuple *t = stmt->last->prev; t != stmt->first; t = t->prev) {
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            QuestionInfo info;
            if (t->kind == 0x11) {
                if (!t->field_3c && !IsBranchOpcode(t->opcode))
                    continue;
                if (MscQuestionCanBuild(t, info))
                    VECT_TryCreateMinMaxStmt(((CondSetter *)t->field_3c)->instr, info, loop);
                break;
            } else if (t->opcode == 0x552) {
                info.instr = t;
                info.trueValue = t->src->next;
                info.falseValue = info.trueValue->next;
                info.use = Tuple::FindUse(t, 0);
                info.dst = info.use->dst;
                info.field_18 = 0;
                info.field_4 = info.field_8 = info.field_c = info.field_10 = 0;
                info.cond = (unsigned char)t->field_3c;
                VECT_TryCreateMinMaxStmt(t->src->sym->def, info, loop);
                break;
            }
        }
    }
}
