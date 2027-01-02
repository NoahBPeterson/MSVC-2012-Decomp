// Lets a call store its result straight into the variable that the only use copies it to.
#include "symlink.h"
#include "accessors.h"
CHECKED_READ(dst)
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned Size() const { return bits & 0xfff; }
    static bool EquivType(const TupleType &a, const TupleType &b);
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
    union { tagBLOCK *block; unsigned char useFlags; };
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
    static void Free(Tuple *);
    static void Remove(Tuple *, int);
    static void InsertAfter(Tuple *, Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *FindUse(Tuple *, Tuple **);
    static Tuple *MakeUserVar(tagSYMBOL *);
    static Tuple *MakeFloatConst(TupleType, struct s_realt *);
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
// Whether something other than the tuples that name the variable can read or write it.
static __forceinline bool Escapes(tagSYM *sym)
{
    if (sym->field_9 & 2)
        return true;
    unsigned char kind = sym->kind;
    return !(kind == 4 || kind == 3 || kind == 5 || kind == 6);
}
struct tagTUPLELIST;
enum tagMEMPOOL { POOL_FUNCTION };
extern s_realt Flqnan;
int KilledOrRefdBetween(Tuple *, Tuple *, Tuple *);
void SymFree(tagSYM *);
int WrnUpdateMarklist(tagTUPLELIST **, Tuple *, Tuple *);
int iltype(TupleType);
tagSYMBOL *newname(unsigned, long, unsigned short, tagMEMPOOL, int, unsigned long);
// @ 0x10197c30 forced 0,1,2,3,4,5,6,7,12,13,14,20,10,11,21,22,8,9,15,16,18,19/17; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; reg t365 eax; reg t370 eax
tagSYM *UseCallDst(Tuple *call, Tuple **where, Tuple *last, tagTUPLELIST **marks)
{
    if (!In(call->dst->kind, 6) || !call->dst->sym->def)
        return 0;
    Tuple *leaf;
    Tuple *use = Tuple::FindUse(call, &leaf);
    if (leaf->useFlags & 0x80 || use->opcode != 0x510)
        return 0;
    Tuple *target = use->dst;
    if (target->kind != 2 || !TupleType::EquivType(Read_dst(call)->type, use->type))
        return 0;
    tagSYM *sym = target->sym;
    if (Escapes(sym) && KilledOrRefdBetween(target, last, 0))
        return 0;
    if (KilledOrRefdBetween(target, *where, call) || KilledOrRefdBetween(target, call, use))
        return 0;
    if (sym->kind == 3 && !sym->owner->field_10) {
        TupleType type = target->type;
        Tuple *value;
        if ((type.bits & 0x1f000) == 0x5000)
            value = Tuple::MakeFloatConst(type, &Flqnan);
        else
            value = Tuple::MakeUserVar(newname(iltype(type), type.Size(), 1, POOL_FUNCTION, 4, 0));
        *where = Tuple::MakeUnary(0x510, type, target, value, Tuple::InsertAfter, *where);
    }
    SymFree(leaf->sym);
    Tuple::Free(call->dst);
    call->dst = 0;
    WrnUpdateMarklist(marks, use, 0);
    Tuple::Remove(use, 0);
    return sym;
}
