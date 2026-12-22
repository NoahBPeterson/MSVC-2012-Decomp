// Preprocess a for-loop for the loop unroller (lur.obj).
#include "lur.h"

// Opaque pointer targets reached through field_10/field_18/field_20/field_24/field_30.
struct F08 { char pad_0[8]; void *field_8; };
struct F18 { char pad_0[0x18]; void *field_18; };
struct F20 { char pad_0[0x20]; void *field_20; };
struct F24 { char pad_0[0x24]; void *field_24; };
struct F10 { char pad_0[0x10]; void *field_10; };
struct F30 { char pad_0[0x30]; void *field_30; };

extern "C" int __fastcall LurInvariantTree(tagLOOP *, Tuple *, int);
extern "C" Tuple *__fastcall LurChangeToTempVar(Tuple *, Tuple *);
extern "C" void __fastcall SduRemoveTree(Tuple *);

// @ 0x1008a140 open 80%
void __fastcall LurPreprocessFor(tagLOOP *loop, tagBLOCK *block, Tuple *tuple)
{
    (void)tuple;
    tagLOOP *lp = loop;
    Tuple *B = (Tuple *)((F18 *)block->field_20)->field_18;
    if (B->kind != 0x11)
        return;
    Tuple *C = (Tuple *)B->field_3c;
    if (!C)
        return;
    void *o1 = lp->field_10;
    void *o2 = ((F08 *)o1)->field_8;
    void *o3 = ((F08 *)o2)->field_8;
    void *o4 = ((F20 *)o3)->field_20;
    Tuple *I = (Tuple *)((F18 *)o4)->field_18;
    if (I->kind != 0x11)
        return;
    if (I->field_3c == 0)
        return;
    Tuple *E = (Tuple *)((F10 *)C)->field_10;
    Tuple *walk = (Tuple *)((F30 *)E)->field_30;
    if (!walk)
        return;
    for (;;) {
        unsigned char kind = walk->kind;
        Tuple *next = walk->next;
        if (((1u << kind) & 6) == 0) {
            walk = next;
            if (!walk)
                return;
            continue;
        }
        void *f24p = ((F24 *)walk)->field_24;
        if (((F18 *)f24p)->field_18 != 0) {
            unsigned op = B->opcode;
            if (op == 0x54d || (op > 0x5bb && (unsigned)B->opcode < 0x71d &&
                                op != 0x627 && op != 0x63f && op != 0x6ae && op != 0x6af)) {
                SduRemoveTree((Tuple *)((F18 *)f24p)->field_18);
                Tuple::ReplaceSrc(E, walk, I);
            }
            return;
        }
        walk = next;
        if (!next)
            return;
        if (!LurInvariantTree(lp, walk, 0)) {
            walk = walk->next;
            if (!walk)
                return;
            continue;
        }
        void *f24p2 = ((F24 *)walk)->field_24;
        Tuple *ct = LurChangeToTempVar((Tuple *)((F18 *)I)->field_18,
                                       (Tuple *)((F18 *)f24p2)->field_18);
        if (!ct) {
            walk = walk->next;
            if (!walk)
                return;
            continue;
        }
        SduRemoveTree((Tuple *)((F18 *)f24p2)->field_18);
        Tuple::ReplaceSrc(E, walk, ct);
        return;
    }
}
