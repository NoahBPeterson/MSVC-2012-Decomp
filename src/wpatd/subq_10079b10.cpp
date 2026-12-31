// @ 0x10079b10 forced 0,3,4,5,6,20,21,1,2,13,14,15,16,17,19,18,22,8,9,12,10,11/7; conv ?WpaTDAddAlignToIndir@@YIXPAUtagFUNC@@PAVTuple@@1@Z dead=1; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3
// WpaTDGenMemRefAlignInfoUseAux from wpatd.obj: walks the function's tuple list.
// For intrinsic tuples it feeds the alignment operands of the memory-reference
// intrinsics to the alignment pass; for other tuples it records the alignment of
// every indirection operand (dst list first, then src list).
#include "tuple.h"

struct tagSYMBOL;
struct tagBLOCK;

enum TyBaseType { TY_BLOCK = 6 };
enum TyFEAlign { TY_ALIGN_DEFAULT = 0 };



struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                   // +0x1c
};

struct tagFUNC {
    void *field_0;                  // +0x00
    int field_4;                    // +0x04
    tagBLOCK **blocks;              // +0x08
};

extern TupleType g_103f9864;

void __fastcall WpaTDAddAlignToIntrinsic(tagFUNC *, Tuple *, Tuple *, Tuple *, TupleType, int);
void __fastcall WpaTDAddAlignToIndir(tagFUNC *, Tuple *, Tuple *);
int __fastcall WpaTDIsOptionalAlignmentArg(Tuple *);

void __fastcall WpaTDGenMemRefAlignInfoUseAux(tagFUNC *func)
{
    for (Tuple *t = (*func->blocks)->first; t; t = t->next) {
        if (!(t->flags & 1))
            continue;
        if (t->kind == 0x12) {
            switch (t->intrinNum) {
            case 0xaa:
            case 0xac:
                if (WpaTDIsOptionalAlignmentArg(t->src->next->next->next)) {
                    WpaTDAddAlignToIntrinsic(func, t, t->src, t->src->next->next->next, g_103f9864, 1);
                    Tuple *align = t->src->next->next->next->next;
                    WpaTDAddAlignToIntrinsic(func, t, t->src->next, align, g_103f9864, 1);
                }
                break;
            case 0xad:
                WpaTDAddAlignToIntrinsic(func, t, t->src, t->src->next->next->next, g_103f9864, 1);
                break;
            case 0xba0:
                WpaTDAddAlignToIntrinsic(func, t, t->src, t->src->next->next, TupleType(TY_BLOCK, 0), 0);
                break;
            }
        } else {
            int pass = 0;
            Tuple *op = t->dst;
            for (;; op = op->next) {
                if (!op) {
                    if (pass++)
                        break;
                    op = t->src;
                    if (!op)
                        break;
                }
                if (op->kind == 6)
                    WpaTDAddAlignToIndir(func, t, op);
            }
        }
    }
}
