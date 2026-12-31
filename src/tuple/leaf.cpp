// build: ltcg
// Turning a leaf into an extract.
#include "tuple.h"
struct tagSYM;


// Kinds 1 and 2, the registers. Returning the mask itself keeps the original's `and` (docs/codegen.md).
static __forceinline int IsRegister(Tuple *leaf)
{
    int mask = (1 << leaf->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x101e7420 forced frame align pad
Tuple *Tuple::ExtractLeaf(Tuple *leaf, TupleType type, unsigned count, void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where)
{
    if (leaf->kind == 3 || leaf->kind == 5) {
        ChangeToExtract(leaf);
        ChangeLeafType(leaf, type);
        return leaf;
    }
    if (!IsRegister(leaf))
        leaf = HoistLeaf(leaf, insert, where)->dst;
    return MakeIndir(0x4fe, type, 0, 0, leaf, 0, count, 0xff);
}

// The one call in c2.dll (0x102b84c7) loads neither the count nor the function, so they are constants there. A caller
// with the constants the body shows lets the link put them into the body.
Tuple *ExtractAfter(Tuple *leaf, Tuple *like, Tuple *where)
{
    return Tuple::ExtractLeaf(leaf, like->type, 1, Tuple::InsertAfter, where);
}
