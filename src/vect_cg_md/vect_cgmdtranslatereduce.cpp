// Replaces the reduction of a vector by the instructions that add up its elements.
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned Size() const { return bits & 0xfff; }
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
    static void Remove(Tuple *, int);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeTmpIntrinsic(unsigned short, TupleType, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpIntrinsic(unsigned short, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpIntrinsic(unsigned short, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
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
void SymSetSyDef(tagSYM *, Tuple *);
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
static __forceinline tagSYM *SymOf(Tuple *t)
{
    _ReadWriteBarrier();
    return t->sym;
}
static __forceinline void SetDef(Tuple *leaf, Tuple *def)
{
    if (leaf->sym->owner->field_10)
        SymSetSyDef(SymOf(leaf), def);
    else
        SymOf(leaf)->def = def;
}
// Whether the leaf's kind is one of the kinds in the mask.
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}

Tuple *VECT_CgMdTranslateReduce_f32x4(Tuple *, Tuple *);
Tuple *VECT_CgMdTranslateReduce_f64x2(Tuple *, Tuple *);
Tuple *VECT_CgMdTranslateReduce_i128(Tuple *, TupleType, Tuple *);
template<class F> Tuple *VECT_CgMdTranslateReduce256(Tuple *, Tuple *, F reduce);
// @ 0x10176ac0 forced 0,1,2,3,4,10,11,12,14,15,5,6,9/7,8,13; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; headmerge L28#1 off; reg t266 eax
Tuple *VECT_CgMdTranslateReduce(Tuple *t)
{
    TupleType type = t->type;
    Tuple *vector = t->src->sym->def->src;
    Tuple *sum;
    switch (vector->type.bits) {
    case 0xc010:
        sum = VECT_CgMdTranslateReduce_f32x4(vector, t);
        break;
    case 0xc020:
        sum = VECT_CgMdTranslateReduce256(vector, t, VECT_CgMdTranslateReduce_f32x4);
        break;
    case 0xd010:
        sum = VECT_CgMdTranslateReduce_f64x2(vector, t);
        break;
    case 0xd020:
        sum = VECT_CgMdTranslateReduce256(vector, t, VECT_CgMdTranslateReduce_f64x2);
        break;
    case 0xe010:
    case 0xe020:
        sum = VECT_CgMdTranslateReduce_i128(vector, type, t);
        break;
    default:
        __assume(0);
    }
    Tuple *copy = Tuple::MakeUnary(0x510, type, t->dst, sum->dst, Tuple::InsertBefore, t);
    Tuple *dst = copy->dst;
    if (In(dst->kind, 6) && dst->sym->def) {
        if (dst->sym->owner->field_10)
            SymSetSyDef(SymOf(dst), copy);
        else
            SymOf(dst)->def = copy;
    }
    Tuple::Remove(t->src->sym->def, 0);
    Tuple::Remove(t, 0);
    return copy;
}
