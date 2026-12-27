// Turns a minimum or maximum into a comparison and a selection.
#include "statements_b163.h"

extern const unsigned char TupCCInverse[];
struct tagARC;
struct ThreadState { char field_0[0xdcc4]; tagFUNC *func; };
extern __declspec(thread) ThreadState tls_8;

int MscIsQuestionable(TupleType type, Tuple *cmp, Tuple *a, Tuple *b, unsigned char cond, int, bool);
tagSYMBOL *newlabel();
tagBLOCK *VNF_InsertStmtBlock(tagFUNC *func, tagBLOCK *after, Tuple *first);
tagARC *FgAddArc(tagFUNC *func, tagBLOCK *from, tagBLOCK *to);


// @ 0x1016e4d0 forced 0,1,3,4,6,7,8,9,10,18,2,5/11,12,13,14,15,16,17; conv ?MakeQuestion@Tuple@@SIPAV1@KVTupleType@@PAV1@111EP6IX11@Z1@Z dead=0; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; frame align pad; reg _t$1 ebx; reg t655 edi; reg _stmt$2 edi; reg t657 esi
void __fastcall sub_1016e4d0(tagFUNC *func, Tuple *t, Tuple *)
{
    Tuple *a = t->src;
    Tuple *dst = t->dst;
    Tuple *b = a->next;
    unsigned char cond = (t->opcode == 0x558) + 3;
    if (SymMask(a) && DefOf(a->sym))
        Tuple::ChangeSDSUtoSDMU(DefOf(a->sym));
    if (SymMask(b) && DefOf(b->sym))
        Tuple::ChangeSDSUtoSDMU(DefOf(b->sym));
    Tuple::UnlinkDst(t, dst);
    Tuple::UnlinkSrc(t, a);
    Tuple::UnlinkSrc(t, b);
    Tuple *cmp = Tuple::MakeTmpCompare(0x53d, t->type, a, b, Tuple::InsertAfter, t);
    if (MscIsQuestionable(t->type, cmp, a, b, cond, 0, true)) {
        Tuple *q = Tuple::MakeQuestion(0x552, t->type, dst, cmp->dst, a, b, cond, Tuple::InsertAfter, cmp);
        SetLeafDef(dst, q);
    } else {
        Tuple *tmp = Tuple::MakeTmpVar(dst->type);
        Tuple *label = Tuple::MakeLabel(newlabel());
        Tuple *branch = Tuple::MakeBranch(0x546, TupCCInverse[cond], label, cmp->dst, cmp, Tuple::InsertAfter, cmp);
        Tuple::InsertAfter(branch, label);
        Tuple::MakeUnary(0x510, dst->type, tmp, b, Tuple::InsertAfter, t);
        Tuple::MakeUnary(0x510, dst->type, tmp, a, Tuple::InsertAfter, branch);
        Tuple *copy = Tuple::MakeUnary(0x510, dst->type, dst, tmp, Tuple::InsertAfter, label);
        SetLeafDef(dst, copy);
        tagBLOCK *stmt = VNF_InsertStmtBlock(func, (tagBLOCK *)t->field_2c, branch->next);
        stmt = VNF_InsertStmtBlock(func, stmt, label);
        VNF_InsertStmtBlock(func, stmt, label->next);
        ThreadState *state = &tls_8;
        __assume(state != 0);
        FgAddArc(state->func, (tagBLOCK *)t->field_2c, stmt);
        label->field_28 = (int)stmt;
        branch->field_28 = t->field_28;
        t->field_28 = 0;
    }
    Tuple::Remove(t, 0);
}
