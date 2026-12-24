// OptCleanupHelper: phase 3 of the pure-expression optimizer - lengthen/shorten fixups, peepholes,
// constant folding (optimize.obj).
#include "tuple.h"

// @ 0x10170ba0 forced 0,1,6,7,9,11,12,14,15,16,23,25,26,30,8,19,22,2,3,4,5,20,21,17,18/10,13,24,27,28,29; conv ?FactUnary@@YIPAVTuple@@PAV1@0K@Z dead=2

// The compiler's thread state; only the WVM flag is read here.
struct OptimizeTls {
    char pad_0[0x123f4];
    int wvmFlag;            // 0x123f4
};
extern __declspec(thread) OptimizeTls tls_0;

Tuple *__fastcall OptPushLengthConvert(Tuple *t, Tuple *parent, int flag);
Tuple *__fastcall OptPeeps(Tuple *t, Tuple *parent);
Tuple *__fastcall OptConstFold(Tuple *t, Tuple *parent);
Tuple *__fastcall FactUnary(Tuple *t, Tuple *parent, unsigned long);
Tuple *__fastcall OptLengthenShorten(Tuple *src, Tuple *t);
Tuple *__fastcall OptFoldConvert(Tuple *t, Tuple *parent);
int __fastcall OptDistrib(Tuple **pt, unsigned long op, Tuple *parent);
Tuple *__fastcall OptPopShortenConvert(Tuple *t, Tuple *parent);
void __fastcall OptRemoveLengthenShorten(Tuple *src, Tuple *t);

// Whether the tuple is a leaf: a kind the leaf mask holds.
static __forceinline int IsLeaf(Tuple *t)
{
    return ((1 << t->kind) & 0xffe) != 0;
}

// Undoes what the subtrees left in this tuple: distributes, factors or folds it.
static __forceinline Tuple *OptFixup(Tuple *t, Tuple *parent)
{
    if (tls_0.wvmFlag)
        t = OptPopShortenConvert(t, parent);
    switch (t->opcode) {
    case 0x514:                         // convert: fold convert(convert)
        if (tls_0.wvmFlag)
            return OptFoldConvert(t, parent);
        break;
    case 0x52c:                         // add: factor a unary operand
        return FactUnary(t, parent, 0);
    case 0x537:                         // shift right by an and: distribute it
        if (t->src->opcode == 0x531)
            OptDistrib(&t, 0x531, parent);
        break;
    }
    return t;
}

Tuple *__fastcall OptCleanupHelper(Tuple *t, Tuple *parent, int flag)
{
    t = OptPushLengthConvert(t, parent, flag);
    int childFlag = 0;
    if (!IsLeaf(t) && flag) {
        switch (t->opcode) {
        case 0x514: case 0x516:
        case 0x52c: case 0x52d: case 0x52e:
            childFlag = 1;
        }
    }
    Tuple *next;
    for (Tuple *src = t->src; src; src = next) {
        next = src->next;
        if (!IsLeaf(src))
            OptCleanupHelper(src, t, childFlag);
        else if (tls_0.wvmFlag)
            OptLengthenShorten(src, t);
    }
    t = OptFixup(t, parent);
    if (!tls_0.wvmFlag || t->opcode != 0x514)
        t = OptPeeps(t, parent);
    t = OptConstFold(t, parent);
    if (tls_0.wvmFlag && !IsLeaf(t)) {
        for (Tuple *src = t->src; src; src = next) {
            next = src->next;
            OptRemoveLengthenShorten(src, t);
        }
    }
    return t;
}
