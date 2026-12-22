// Builds the pointer adjustment of a C++ cast, or a plain copy when there is nothing to add.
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
    static Tuple *Copy(Tuple *, enum tagMEMPOOL);
    static Tuple *MakeBinary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIntConst(TupleType, __int64);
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
enum tagMEMPOOL { MP_0 };
void RdrSetUnionAccess(Tuple *);
Tuple *RdrAddCvts(Tuple **, TupleType, Tuple **);
// @ 0x100b8600 forced 0,1,2,3,7,9,8,4,5,6; frame align pad
Tuple *MscCxxGenAdjustHelper(Tuple *src, Tuple *dst, unsigned long op, int adjust, Tuple *where)
{
    Tuple *result;
    if (!adjust) {
        RdrSetUnionAccess(src);
        if (src && In(src->kind, 6) && src->sym->def && In(dst->kind, 6) && dst->sym->def)
            result = Read_def(src->sym);
        else
            result = Tuple::MakeUnary(0x510, dst->type, dst, src, Tuple::InsertBefore, where);
    } else {
        Tuple *copy = Tuple::Copy(src, MP_0);
        RdrAddCvts(&copy, dst->type, &where);
        result = Tuple::MakeBinary(op, dst->type, dst, copy, Tuple::MakeIntConst(dst->type, adjust), Tuple::InsertBefore, where);
        RdrSetUnionAccess(result);
    }
    return result;
}
