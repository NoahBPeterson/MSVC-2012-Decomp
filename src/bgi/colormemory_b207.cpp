// Marks a stretch of memory in the table of writable memory as writable or not.
#include "bgi_checks_b207.h"
unsigned __int64 BitPattern(__int64, MemoryType, int);
void ColorMemoryLib(tagFUNC *, Tuple *, Tuple *, int, Tuple *, PadType);

static __forceinline int IsGuarded(MemoryType type) { return type == MT_1 || type == MT_2; }

// @ 0x101c6010 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,24,23,25,26,27,28,29,30,31,32,33,34; conv ?ColorMemoryLib@@YIXPAUtagFUNC@@PAVTuple@@1H1W4PadType@@@Z dead=0; frame align on; reg t658 eax; reg t666 eax; reg t668 eax; reg t675 eax; reg s897 ecx
void ColorMemory(tagFUNC *fn, Tuple *address, Tuple *size, int how, unsigned __int64 pattern, Tuple *where, MemoryType type)
{
    unsigned __int64 bytes = 0;
    int known = IsIntConst(size);
    if (known)
        bytes = size->value_u64;
    if (how == 0 && (type == MT_1 || type == MT_2) && bytes <= 8)
        return;
    if (known && bytes <= 0x1c0 && CheckMode() != 0x10000000 && CheckMode() != 0x20000000) {
        if (bytes == 0)
            return;
        Tuple *index = Tuple::MakeTmpVar(g_103e79a4);
        index = Tuple::MakeBinary(0x537, g_103e79a4, index, address, Tuple::MakeIntConst(g_103e79a4, 6), Tuple::InsertBefore, where);
        Tuple *table = Tuple::MakeTmpVar(g_103e79a4);
        Tuple::MakeUnary(0x510, g_103e79a4, table, Tuple::MakeSymSimple(SymMakeUserVar(g_103e797c.value)), Tuple::InsertBefore, index);
        if (BGIOptTable.value) {
            Tuple *split = BreakSDSU(where);
            Tuple *label = Tuple::MakeLabel(newlabel());
            Tuple::InsertBefore(split, label);
            Tuple *cmp = Tuple::MakeTmpCompare(0x53d, g_103e79a4, Tuple::MakeIntConst(g_103e79a4, 0), table, Tuple::InsertBefore, index);
            HandlePogo(Tuple::MakeBranch(0x546, 1, label, cmp->dst, cmp, Tuple::InsertAfter, cmp));
        }
        Tuple *cell = Tuple::MakeIndir(0x4ff, g_103e79ac, 0, 0, table, Tuple::Copy(index->dst, POOL_0), 1, 0xff);
        cell->exponent = 0;
        Tuple *bit = Tuple::MakeTmpBinary(0x537, g_103e79a4, Tuple::Copy(address, POOL_0), Tuple::MakeIntConst(g_103e79a4, 3), Tuple::InsertAfter, index);
        bit = Tuple::MakeTmpBinary(0x531, g_103e79a4, Tuple::Copy(bit->dst, POOL_0), Tuple::MakeIntConst(g_103e79a4, 7), Tuple::InsertAfter, bit);
        if (pattern == 0)
            pattern = BitPattern(bytes, type, how);
        Tuple *mask = Tuple::MakeTmpBinary(0x530, g_103e79a4, Tuple::MakeIntConst(g_103e79a4, pattern), Tuple::Copy(bit->dst, POOL_0), Tuple::InsertAfter, bit);
        if (how == 2)
            Tuple::MakeBinary(0x532, g_103e79a4, cell, Tuple::Copy(cell, POOL_0), Tuple::Copy(mask->dst, POOL_0), Tuple::InsertAfter, mask);
        else {
            mask = Tuple::MakeTmpUnary(0x515, g_103e79a4, Tuple::Copy(mask->dst, POOL_0), Tuple::InsertAfter, mask);
            Tuple::MakeBinary(0x531, g_103e79a4, cell, Tuple::Copy(cell, POOL_0), Tuple::Copy(mask->dst, POOL_0), Tuple::InsertAfter, mask);
        }
    } else {
        // The guard of a guarded block, its last 8 bytes, keeps its mark.
        Tuple *length = how == 0 && (type == MT_1 || type == MT_2) ? Tuple::MakeIntConst(g_103e79a4, bytes - 8) : size;
        ColorMemoryLib(fn, address, length, how, where, type == MT_1 || type == MT_2 ? PAD_0 : PAD_1);
    }
}
