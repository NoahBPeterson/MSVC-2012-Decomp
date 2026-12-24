// vect_cg.obj: VECT_UnrollReduction. Turn an unrolled reduction into its vector
// form: check the reduction source tuple, make the vector type and the intrinsic,
// copy the tuple and redirect its sources and destination.

enum ISA_AVAILABILITY { ISA_NONE = 0 };
enum tagMEMPOOL { MEMPOOL_0 = 0 };

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

struct s_realt {
    unsigned long v[2];
};

class Tuple;
struct tagSYM {
    char field_0[0x18];
    Tuple *def;                     // 0x18
};

typedef void (*Insert)(Tuple *, Tuple *);

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned long opcode;           // 0x08
    unsigned char kind;             // 0x0c
    unsigned char field_d;
    unsigned char field_e;
    unsigned char field_f;
    TupleType type;                 // 0x10
    int field_14;
    Tuple *prev;                    // 0x18
    int field_1c;
    unsigned short line;            // 0x20
    unsigned short field_22;
    tagSYM *sym;                    // 0x24
    tagSYM *reg;                    // 0x28
    int field_2c;
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    static Tuple *MakeTmpVar(TupleType);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, Insert, Tuple *);
    static Tuple *MakeIntrinsic(unsigned short, TupleType, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *MakeFloatConst(TupleType, s_realt *);
    static Tuple *ReplaceAndUnlinkSrc(Tuple *, Tuple *, Tuple *);
    static Tuple *ReplaceAndUnlinkDst(Tuple *, Tuple *, Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
};
extern s_realt Flzero;

class VectorOpcodeTable {
public:
    unsigned short match(unsigned long, TupleType, int, ISA_AVAILABILITY) const;
};
extern const VectorOpcodeTable vectorOpcodeTable;

TupleType VECT_CgVectorizeType(TupleType, int, TupleType *);

namespace std {
template<class A, class B> struct pair {
    A first;
    B second;
    pair(const A &a, const B &b) : first(a), second(b) {}
};
}
std::pair<Tuple *, Tuple *> VECT_WidenConverts_FeedLd(Tuple *, int);

// Whether a leaf's kind is one of those in `kinds`.
static __forceinline int KindIn(Tuple *leaf, int kinds)
{
    int mask = (1 << leaf->kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline Tuple *DefOf(tagSYM *sym)
{
    Tuple *def = sym->def;
    __assume(sym != 0);
    return def;
}

// @ 0x10177310 forced 0,6,7,2,9,4,5,8,10,1/3; counts entry=1000 fill; speed off; conv ?match@VectorOpcodeTable@@QBEGKVTupleType@@HW4ISA_AVAILABILITY@@@Z dead=0,4; frame align pad; reg _def$1 edi; reg _leaf$1 edx; reg t395 edi; reg s281 eax; reg s481 esi
Tuple *__fastcall VECT_UnrollReduction(Tuple *a, Tuple *b, Tuple *c, Tuple *d, int n,
                                       ISA_AVAILABILITY isa)
{
    // As in the original, `def` keeps no defined value when the source is no register with a definition.
    Tuple *def;
    Tuple *leaf = d->src->next;
    if (KindIn(leaf, 6) && DefOf(leaf->sym)) {
        def = DefOf(leaf->sym);
        if (def->opcode != 0x512)
            return 0;
    }
    Tuple *sum = Tuple::MakeTmpVar(c->type);
    TupleType scalar;
    TupleType vector = VECT_CgVectorizeType(b->type, n, &scalar);
    unsigned short op = vectorOpcodeTable.match(0x56b, b->type, n, isa);
    Tuple *zero;
    TupleType type;
    if ((b->type.bits & 0x1f000) == 0x5000) {
        zero = Tuple::MakeFloatConst(b->type, &Flzero);
        type = scalar;
        zero->type = type;
    } else {
        zero = Tuple::MakeIntConst(b->type, 0);
        type = b->type;
    }
    Tuple *tmp = Tuple::MakeTmpUnary(0x50d, type, zero, Tuple::InsertAfter, c);
    Tuple::MakeIntrinsic(op, vector, sum, tmp->dst, Tuple::InsertAfter, tmp);
    Tuple *wide = VECT_WidenConverts_FeedLd(def, n).second;
    Tuple *copy = Tuple::Copy(d, MEMPOOL_0);
    Tuple::ReplaceAndUnlinkSrc(copy, copy->src->next, wide);
    Tuple::ReplaceAndUnlinkSrc(copy, copy->src, sum);
    Tuple::ReplaceAndUnlinkDst(copy, copy->dst, sum);
    Tuple::InsertAfter(d, copy);
    return copy;
}
