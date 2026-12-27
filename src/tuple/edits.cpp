#include "tuple.h"
#include "context.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

void PogoTupInvertCBranch(Tuple *);

// @ 0x10048300 forced 0,2,1
void Tuple::InvertCBranch(Tuple *t)
{
    if (tlsContext.profileMode)
        PogoTupInvertCBranch(t);
    InvertCBranchCondCode(t);
}

// @ 0x101ac470 exact
void Tuple::SetLinenumbers(Tuple *first, Tuple *end)
{
    for (Tuple *t = first; t != end; t = t->next)
        t->line = ((unsigned short &)tlsContext.line);
}

// @ 0x10157200 forced 0,1,5/3,2,4; headmerge L5#1 off
void Tuple::RemoveFromCondSetterList(Tuple *branch, Tuple *setter)
{
    Tuple **link = &branch->condSetterList;
    Tuple *item = *link;
    // List nodes carry the setter pointer in the type word.
    if ((Tuple *)item->type.bits == setter) {
        _ReadWriteBarrier(); // Keep the head unlink separate from the search.
        *link = item->next;
    } else {
        while ((Tuple *)item->next->type.bits != setter)
            item = item->next;
        link = &item->next;
        item = *link;
        *link = item->next;
    }
    Free(item);
}

// @ 0x1015d800 forced frame align pad
Tuple *Tuple::ReplaceDst(Tuple *t, Tuple *oldDst, Tuple *newDst)
{
    Tuple *result = ReplaceAndUnlinkDst(t, oldDst, newDst);
    Free(oldDst);
    return result;
}

// @ 0x1016c9a0 forced frame align pad
Tuple *Tuple::HoistLeaf(Tuple *leaf, void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where)
{
    return MakeTmpUnary(0x510, leaf->type, leaf, insert, where);
}

// @ 0x100a2a90 exact
unsigned char Tuple::IsOpcodeCommutative(unsigned long op)
{
    if (op != 0x52c && op != 0x52e) {
        if (op <= 0x530)
            return 0;
        if (op <= 0x533)
            return 1;
        if (op > 0x540)
            return 0;
        if (op <= 0x53e)
            return 0;
    }
    return 1;
}

// @ 0x100a42c0 forced 0,1,2,4,5,6/3
unsigned char Tuple::IsShiftOp(Tuple *t)
{
    switch (t->opcode) {
    case 0x530: case 0x537:
        return 1;
    case 0x553:
        switch (t->intrinNum) {
        case 0xe9: case 0xea: case 0xeb:
            return 1;
        }
    }
    return 0;
}
