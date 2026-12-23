// Gives the temporaries inside a copied leaf copies of their own definitions.
enum tagMEMPOOL { POOL_0 };
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    int line;
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static Tuple *Copy(Tuple *, tagMEMPOOL);
};
struct tagSYMLINK {
    int field_0;
    int field_4;
    int field_8;
    void *field_c;
    int field_10;
};
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    union { tagSYMLINK *owner; tagSYM *first; };
    tagSYM *next;
    int field_14;
    Tuple *def;
    int field_1c;
    int number;
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
    int field_38;
    Tuple *last;
};
// Whether the leaf's kind is one of the kinds in the mask.
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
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
        leaf->reg = leaf->sym = SymMakeEquiv(copy->sym, leaf->type, SizeOf(leaf->type), sym->field_28);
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
