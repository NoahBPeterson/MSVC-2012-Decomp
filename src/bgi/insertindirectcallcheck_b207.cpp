// Inserts the check that the target of an indirect call is a function's start.
#include "bgi_checks_b207.h"
Tuple *IndirectCallCheckFailInstruction(Tuple *, Tuple *);
Tuple *InsertIndirectCallCheckLib(tagFUNC *, Tuple *, Tuple *);

// @ 0x101c7460 forced conv ?InsertIndirectCallCheckLib@@YIPAVTuple@@PAUtagFUNC@@PAV1@1@Z dead=0; reg t546 eax; reg t543 ecx; reg t562 ecx; reg s688 edx
void InsertIndirectCallCheck(tagFUNC *fn, Tuple *t)
{
    Tuple *at = BreakSDSU(t);
    Tuple *target = Tuple::Copy(t->src, POOL_0);
    target->type = g_103e79a4;
    SetLine(fn, t);
    if (CheckMode() == 0x10000000 || CheckMode() == 0x20000000) {
        InsertIndirectCallCheckLib(fn, target, at);
        return;
    }
    Tuple *label = Tuple::MakeLabel(newlabel());
    Tuple::InsertBefore(at, label);
    Tuple *fail = IndirectCallCheckFailInstruction(target, label);
    Tuple *index = Tuple::MakeTmpBinary(0x537, g_103e79a4, target, Tuple::MakeIntConst(g_103e79ac, 10), Tuple::InsertBefore, fail);
    Tuple *table = Tuple::MakeTmpVar(g_103e79a4);
    Tuple::MakeUnary(0x510, g_103e79a4, table, Tuple::MakeSymSimple(SymMakeUserVar(g_103e7980.value)), Tuple::InsertBefore, index);
    if (BGIOptTable.value) {
        Tuple *cmp = Tuple::MakeTmpCompare(0x53d, g_103e79a4, Tuple::MakeIntConst(g_103e79a4, 0), table, Tuple::InsertBefore, index);
        HandlePogo(Tuple::MakeBranch(0x546, 1, label, cmp->dst, cmp, Tuple::InsertAfter, cmp));
    }
    Tuple *cell = Tuple::MakeIndir(0x4ff, g_103e79ac, 0, 0, table, Tuple::Copy(index->dst, POOL_0), 1, 0xff);
    cell->alignment = 3;
    Tuple *load = Tuple::MakeTmpReg(g_103e79ac);
    load = Tuple::MakeUnary(0x510, g_103e79ac, load, cell, Tuple::InsertAfter, index);
    Tuple *bit = Tuple::MakeTmpVar(g_103e79a4);
    Tuple *shift = Tuple::MakeBinary(0x537, bit->type, bit, Tuple::Copy(target, POOL_0), Tuple::MakeIntConst(g_103e79ac, 4), Tuple::InsertAfter, load);
    Tuple *cmp = Tuple::MakeTmpCompare(0x53e, g_103e79ac, Tuple::Copy(load->dst, POOL_0), bit, Tuple::InsertAfter, shift);
    HandlePogo(Tuple::MakeBranch(0x546, 7, label, cmp->dst, cmp, Tuple::InsertAfter, cmp));
}
