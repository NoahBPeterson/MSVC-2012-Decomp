// build: ltcg /Ob1
// @ 0x1016c410 forced 0,2,3,1; frame align pad
// Expands a strcpy/wcscpy intrinsic into a byte/word copy loop; returns the result copy (misc.obj).
#include "tuple.h"
enum tagMEMPOOL { MPOOL_0 = 0, MPOOL_1 = 1, MPOOL_4 = 4 };
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
struct tagSYM {
    char pad_00[0x04];
    tagSYMBOL *symbol;     // 0x04
    char pad_08[0x10];
    Tuple *value;          // 0x18
};
struct tagFUNC;
tagSYMBOL *funcnewlabel(tagFUNC *);
extern TupleType g_103e8178, g_103e8174;
unsigned long MapOpcode(unsigned long);

// The link knows that Unlink leaves its argument in ecx.
__declspec(noinline) void Tuple::Unlink(Tuple *t)
{
    if (t->prev)
        t->prev->next = t->next;
    if (t->next)
        t->next->prev = t->prev;
    t->prev = 0;
    t->next = 0;
}

Tuple *MscStringCopy(tagFUNC *func, Tuple *t, int wide)
{
    TupleType ty;
    int sz;
    if (wide) {
        ty = g_103e8174;
        sz = 2;
    } else {
        ty = g_103e8178;
        sz = 1;
    }
    Tuple *dstArg = t->src;
    Tuple *srcArg = dstArg->next;
    Tuple *res;
    Tuple *tmp;
    Tuple *top;
    Tuple *sum;
    Tuple *compare;
    Tuple *i1;
    Tuple *resultCopy;

    Tuple *def = srcArg->sym->value;
    def->opcode = MapOpcode(0x510);
    Tuple::ChangeSDSUtoSDMU(def);
    def = dstArg->sym->value;
    def->opcode = MapOpcode(0x510);
    Tuple::ChangeSDSUtoSDMU(def);
    i1 = Tuple::MakeUnaryNoDst(0x510, t->type, dstArg, Tuple::InsertBefore, t);   // keeps the result: dst pointer
    res = t->dst;
    i1->dst = res;
    t->dst = 0;
    tmp = Tuple::MakeTmpVar(ty);
    top = Tuple::MakeLabel(funcnewlabel(func));
    Tuple::InsertBefore(t, top);
    Tuple::MakeUnary(0x510, ty, tmp, Tuple::MakeIndir(0x4fe, ty, 0, 0, srcArg, 0, 0, 0xff),
                     Tuple::InsertBefore, t);
    Tuple::MakeUnary(0x510, ty, Tuple::MakeIndir(0x4fe, ty, 0, 0, dstArg, 0, 0, 0xff), tmp,
                     Tuple::InsertBefore, t);
    sum = Tuple::MakeTmpBinary(0x52c, srcArg->type, srcArg, Tuple::MakeIntConst(srcArg->type, sz),
                               Tuple::InsertBefore, t);
    Tuple::MakeUnary(0x510, srcArg->type, srcArg, sum->dst, Tuple::InsertBefore, t);
    sum = Tuple::MakeTmpBinary(0x52c, dstArg->type, dstArg, Tuple::MakeIntConst(dstArg->type, sz),
                               Tuple::InsertBefore, t);
    Tuple::MakeUnary(0x510, dstArg->type, dstArg, sum->dst, Tuple::InsertBefore, t);
    compare = Tuple::MakeTmpCompare(0x53d, ty, tmp, Tuple::MakeIntConst(ty, 0), Tuple::InsertBefore, t);
    Tuple::MakeBranch(0x546, 2, top, compare->dst, compare, Tuple::InsertBefore, t);
    resultCopy = Tuple::Copy(res, MPOOL_0);
    Tuple::InsertBefore(t, resultCopy);
    Tuple::Unlink(t);
    Tuple::Free(t);
    return resultCopy;
}
