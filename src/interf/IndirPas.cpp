// The points-to set of a tuple's dereferenced operand, and its entry in the two global sets (interf.obj).
#include "tuple.h"

struct tagBLOCK;
struct tagBV;
struct tagSYM;

extern __declspec(thread) int tls_index;
struct ItfState {
    char pad_0[0xec04];
    tagBV *set2;   // 0xec04: set for operand kind 2
    tagBV *set1;   // 0xec08: set for operand kind 1
};
extern __declspec(thread) ItfState tls_0;   // the start of the thread's state

unsigned __fastcall IndirPasAux(tagSYM *sym, tagBV *bv, unsigned index, tagBLOCK *block, int *out);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
void __fastcall SbvClrBit(tagBV *bv, unsigned long bit);

// @ 0x100d3830 open 91% regalloc: the original pushes ebx in the prologue, keeps the loaded set in ebx and spills the thread-state pointer to the dead block argument slot; this build keeps the pointer in ebx (pushed late, with an add ebx,0) and spills the set
unsigned __fastcall IndirPas(Tuple *t, tagBV *bv, unsigned index, tagBLOCK *block)
{
    int flag = 0;
    Tuple *src = t->src;
    int kind = t->field_28;
    t->field_28 = 0;
    unsigned pas = IndirPasAux(src->sym, bv, index, block, &flag);
    if (flag) {
        if (kind == 1)
            SbvSetBit(tls_0.set1, pas);
        else if (kind == 2)
            SbvSetBit(tls_0.set2, pas);
    } else {
        tagBV *set1 = tls_0.set1;
        if (SbvTestBit(set1, pas) && kind != 1)
            SbvClrBit(set1, pas);
        tagBV *set2 = tls_0.set2;
        if (SbvTestBit(set2, pas) && kind != 2)
            SbvClrBit(set2, pas);
    }
    return pas;
}
