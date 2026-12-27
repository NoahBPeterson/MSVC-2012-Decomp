// Inserts the check that the memory a write goes to is marked as writable.
#include "bgi_checks_b207.h"
Tuple *WriteCheckFailInstruction(Tuple *, unsigned, Tuple *);
void InsertWriteCheckLib(tagFUNC *, Tuple *, Tuple *, Tuple *);

static __forceinline void BreakVolatile(Tuple *t)
{
    if (Tuple::HasVolatile(t))
        Tuple::Volatilize(t, 0);
}

// @ 0x101c7900 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,26,21,22,23,24,25,27,28
void InsertWriteCheck(tagFUNC *fn, Tuple *t, Tuple *address, Tuple *size)
{
    if (CheckMode() != 0x10000000 && CheckMode() != 0x20000000 && size->kind == 7 &&
        (__int64)size->value > 0 && (__int64)size->value <= 0x1c8) {
        Tuple *at = BreakSDSU(t);
        __int64 bytes = size->value;
        SetLine(fn, at);
        Tuple *label = Tuple::MakeLabel(newlabel());
        Tuple::InsertBefore(at, label);
        if (BGIOptTable.value) {
            Tuple *cmp = Tuple::MakeTmpCompare(0x53d, g_103e79a4, Tuple::MakeIntConst(g_103e79a4, 0), Tuple::MakeUserVar(g_103e797c.value), Tuple::InsertBefore, label);
            HandlePogo(Tuple::MakeBranch(0x546, 1, label, cmp->dst, cmp, Tuple::InsertBefore, label));
        }
        Tuple *fail = WriteCheckFailInstruction(address, (unsigned)bytes, label);
        if (bytes <= 8) {
            Tuple *index = Tuple::MakeTmpBinary(0x537, g_103e79a4, address, Tuple::MakeIntConst(g_103e79ac, 9), Tuple::InsertBefore, fail);
            BreakVolatile(index);
            Tuple *cell = Tuple::MakeIndir(0x4ff, g_103e79ac, 0, 0, Tuple::MakeUserVar(g_103e797c.value), index->dst, 1, 0xff);
            cell->alignment = 3;
            Tuple *load = Tuple::MakeTmpReg(g_103e79a4);
            load = Tuple::MakeUnary(0x510, g_103e79a4, load, cell, Tuple::InsertAfter, index);
            Tuple *bit = Tuple::MakeTmpBinary(0x537, address->type, address, Tuple::MakeIntConst(g_103e79ac, 3), Tuple::InsertAfter, load);
            BreakVolatile(bit);
            Tuple *cmp = Tuple::MakeTmpCompare(0x53e, g_103e79ac, load->dst, bit->dst, Tuple::InsertAfter, bit);
            HandlePogo(Tuple::MakeBranch(0x546, 7, label, cmp->dst, cmp, Tuple::InsertAfter, cmp));
        } else {
            Tuple *index = Tuple::MakeTmpBinary(0x537, g_103e79a4, address, Tuple::MakeIntConst(g_103e79ac, 6), Tuple::InsertBefore, fail);
            BreakVolatile(index);
            Tuple *cell = Tuple::MakeIndir(0x4ff, g_103e79a4, 0, 0, Tuple::MakeUserVar(g_103e797c.value), index->dst, 1, 0xff);
            Tuple *load = Tuple::MakeTmpUnary(0x510, g_103e79a4, cell, Tuple::InsertBefore, fail);
            Tuple *bit = Tuple::MakeTmpBinary(0x537, g_103e79a4, address, Tuple::MakeIntConst(g_103e79ac, 3), Tuple::InsertBefore, fail);
            BreakVolatile(bit);
            bit = Tuple::MakeTmpBinary(0x531, g_103e79a4, bit->dst, Tuple::MakeIntConst(g_103e79ac, 7), Tuple::InsertBefore, fail);
            Tuple *bits = Tuple::MakeTmpBinary(0x537, g_103e79a4, load->dst, bit->dst, Tuple::InsertBefore, fail);
            bytes = (bytes + 7) >> 3;
            Tuple *mask = Tuple::MakeIntConst(g_103e79a4, ~(-1i64 << bytes));
            Tuple *marks = Tuple::MakeTmpBinary(0x531, g_103e79a4, bits->dst, mask, Tuple::InsertBefore, fail);
            Tuple *cmp = Tuple::MakeTmpCompare(0x53d, g_103e79ac, marks->dst, mask, Tuple::InsertBefore, fail);
            HandlePogo(Tuple::MakeBranch(0x546, 1, label, cmp->dst, cmp, Tuple::InsertAfter, cmp));
        }
    } else
        InsertWriteCheckLib(fn, t, address, size);
}
