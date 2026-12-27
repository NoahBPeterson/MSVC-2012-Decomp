// Converts an operand that is narrower than a register to register width, where the operation allows it.
#include "context.h"
struct tagSYM;
struct tagBLOCK;
enum TyBaseType { TY_NONE };
enum TyFEAlign { TY_ALIGN_NONE };
class Tuple;
class TupleType {
public:
    union { unsigned bits; unsigned short size : 12; };
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
private:
    void Init(enum TyBaseType, unsigned short, enum TyFEAlign);
    friend Tuple *OptLengthenShorten(Tuple *, Tuple *);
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
    __int64 value;
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
};
// Whether the leaf's kind is one of the kinds in the mask.
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
Tuple *OptInsertConvert(Tuple *, Tuple *, TupleType);
// The size of a register in bytes.
static __forceinline int RegisterSize() { return tlsContext.managed ? 4 : 8; }
// @ 0x101dd9e0 exact
Tuple *OptLengthenShorten(Tuple *leaf, Tuple *t)
{
    unsigned base = leaf->type.bits >> 12 & 0x1f;
    if (!(1 << base & 0x1e))
        return leaf;
    switch (t->opcode) {
    case 0x530:
        if (leaf == t->src->next)
            return leaf;
        break;
    case 0x514:
        if (t->type.size == RegisterSize())
            return leaf;
        break;
    case 0x515: case 0x516: case 0x52c: case 0x52e: case 0x531: case 0x532: case 0x533: case 0x53d:
        break;
    default:
        return leaf;
    }
    if (!(1 << leaf->kind & 0xffe))
        return leaf;
    int size = RegisterSize();
    if (leaf->type.size >= size)
        return leaf;
    TupleType type;
    type.Init((TyBaseType)base, RegisterSize(), (TyFEAlign)size);
    Tuple *result = OptInsertConvert(leaf, t, type);
    if (t->opcode == 0x514)
        return result;
    return OptInsertConvert(result, t, leaf->type);
}
