// Gives the temporaries inside a copied leaf copies of their own definitions.
enum tagMEMPOOL { POOL_0 };
struct tagBLOCK;
struct tagPROBEINFO;
struct tagSYMLINK {
    int field_0;
    int field_4;
    int field_8;
    void *field_c;
    int field_10;
};
// Whether the leaf's kind is one of the kinds in the mask.
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
#include "symbol.h"
#include "accessors.h"
CHECKED_READ(def)
// Whether the leaf is a temporary that has a single definition.
static __forceinline bool HasDef(Tuple *leaf) { return In(leaf->kind, 6) && Read_def(leaf->sym); }
struct SizeWord { unsigned short size : 12; };
static __forceinline unsigned short SizeOf(const TupleType &type) { return ((SizeWord *)&type)->size; }
Tuple *OptDupPureTree(Tuple *);
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);
static __forceinline void RenameTmpReg(Tuple *leaf)
{
    if (leaf && HasDef(leaf)) {
        Tuple *copy = Tuple::Copy(OptDupPureTree(Read_def(leaf->sym))->dst, POOL_0);
        tagSYM *sym = leaf->sym;
        leaf->reg = leaf->sym = SymMakeEquiv(copy->sym, leaf->type, SizeOf(leaf->type), sym->offset);
        leaf->type = copy->type;
    }
}
// @ 0x101aeda0 forced 0,1,2,3,4,12,13,16,14/5,6,7,8,9,10,11,15
void OptRenameLeafTmpRegs(Tuple *leaf)
{
    if (In(leaf->kind, 0x60)) {
        Tuple **base = &leaf->src;
        if ((*base && HasDef(*base)) || (leaf->dst && HasDef(leaf->dst))) {
            RenameTmpReg(leaf->dst);
            leaf = *base;
        }
    }
    RenameTmpReg(leaf);
}
