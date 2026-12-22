enum ISA_AVAILABILITY { ISA_NONE = 0 };
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class VectorOpcodeTable {
public:
    static unsigned long GetOpcode(unsigned short);
    unsigned short match(unsigned long, TupleType, int, ISA_AVAILABILITY) const;
};
extern const VectorOpcodeTable vectorOpcodeTable;
class Tuple;
struct tagSYM {
    int field_0[6];
    Tuple *def;
};
typedef void (*Insert)(Tuple *, Tuple *);
class Tuple {
public:
    int field_0;
    Tuple *next;
    int field_8[2];
    TupleType type;
    int field_14[4];
    tagSYM *sym;
    int field_28[2];
    Tuple *src, *dst;
    int field_38[4];
    unsigned short intrinNum;
    static Tuple *UseLeaf(Tuple *);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, Insert, Tuple *);
    static Tuple *MakeTmpIntrinsic(unsigned short, TupleType, Insert, Tuple *);
    static Tuple *MakeIntrinsic(unsigned short, TupleType, Tuple *, Tuple *, Insert, Tuple *);
};
TupleType VECT_CgVectorizeType(TupleType, int, TupleType *);
Tuple *VECT_CgGetVectorSource(Tuple *);

static __forceinline unsigned long Opcode(Tuple *t)
{
    unsigned number = t->intrinNum;
    __assume(number <= 0xffff);
    return VectorOpcodeTable::GetOpcode((unsigned short)number);
}

// @ 0x10177560 forced conv ?match@VectorOpcodeTable@@QBEGKVTupleType@@HW4ISA_AVAILABILITY@@@Z dead=0,4; conv ?MakeTmpIntrinsic@Tuple@@SIPAV1@GVTupleType@@P6IXPAV1@1@Z1@Z dead=2; reg width ebx; reg op edi; reg p edi; reg intrinsic ebx; reg t#1 ecx; reg s291 edx; reg t255 eax; reg t256 eax
void VECT_GenIntrinsicIntrinsic(Tuple *t, int width, ISA_AVAILABILITY isa)
{
    unsigned short op = vectorOpcodeTable.match(Opcode(t), t->type, width, isa);
    TupleType vector = VECT_CgVectorizeType(t->type, width, 0);
    TupleType type = vector;
    Tuple *intrinsic = Tuple::MakeTmpIntrinsic(op, type, Tuple::InsertBefore, t);
    Tuple *p = t->src;
    if (!p)
        return;
    do {
        Tuple *source = VECT_CgGetVectorSource(p->sym->def->src);
        Tuple *copy = Tuple::MakeTmpUnary(0x50d, type, source, Tuple::InsertBefore, intrinsic);
        Tuple::AppendSrc(intrinsic, copy->dst);
        p = p->next;
    } while (p);
}

// @ 0x101769e0 forced 0,1,2,3,5,4; conv ?match@VectorOpcodeTable@@QBEGKVTupleType@@HW4ISA_AVAILABILITY@@@Z dead=0,4; prio src first; reg src edi; reg op edi; reg leaf ebx; frame align pad
void VECT_ScalarPromote_CreateDefIntrinsic(Tuple *where, Tuple *src, Tuple *dst, bool match,
                                         int width, ISA_AVAILABILITY isa)
{
    Tuple *leaf = Tuple::UseLeaf(src);
    TupleType scalar;
    TupleType vector = VECT_CgVectorizeType(leaf->type, width, &scalar);
    TupleType type = leaf->type;
    unsigned mask = (1u << ((type.bits >> 12) & 31)) & 0x1e;
    __assume(mask <= 0x1e);
    if (!mask)
        type = scalar;
    unsigned short op;
    if (match) {
        op = vectorOpcodeTable.match(0x56b, src->type, width, isa);
        leaf->type = type;
    } else
        op = 0x2f6;
    Tuple *copy = Tuple::MakeTmpUnary(0x50d, type, leaf, Tuple::InsertBefore, where);
    Tuple::MakeIntrinsic(op, vector, dst, copy->dst, Tuple::InsertBefore, where);
}
