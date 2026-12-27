// Stores the elements of a vector to separate addresses, with the code that fits the vector's type.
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
    static Tuple *MakeTmpIntrinsic(unsigned short, TupleType, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpIntrinsic(unsigned short, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpIntrinsic(unsigned short, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
};
extern const TupleType g_103fa87c;
extern TupleType g_103fa894;
void VECT_CgMdStoreNoncontiguous_f32x2(Tuple *, Tuple **, Tuple *);
void VECT_CgMdStoreNoncontiguous_f32x4(Tuple *, Tuple **, Tuple *);
void VECT_CgMdStoreNoncontiguous_f64x2(Tuple *, Tuple **, Tuple *);
void VECT_CgMdStoreNoncontiguous_i32x4(Tuple *, Tuple **, Tuple *);
void VECT_CgMdStoreNoncontiguous_i32xN(Tuple *, Tuple **, Tuple *, int);
void VECT_CgMdStoreNoncontiguous_i64xN(Tuple *, Tuple **, Tuple *, int);
template<class F> void VECT_CgMdStoreNoncontiguous256(F store, Tuple *, Tuple **, Tuple *);
// @ 0x10178c10 forced 0,1,2,3,4,5,11,12,17,18,15,22,8,9,19,20/6,16,7,10,13,14,21; conv ?VECT_CgMdStoreNoncontiguous_i64xN@@YIXPAVTuple@@PAPAV1@0H@Z dead=3
void VECT_CgMdStoreNoncontiguous(Tuple *t, Tuple **bases, Tuple *where)
{
    switch (t->type.bits) {
    case 0xc008:
        VECT_CgMdStoreNoncontiguous_f32x2(t, bases, where);
        break;
    case 0xc010:
        VECT_CgMdStoreNoncontiguous_f32x4(t, bases, where);
        break;
    case 0xd010:
        VECT_CgMdStoreNoncontiguous_f64x2(t, bases, where);
        break;
    case 0xc020:
        VECT_CgMdStoreNoncontiguous256(VECT_CgMdStoreNoncontiguous_f32x4, t, bases, where);
        break;
    case 0xd020:
        VECT_CgMdStoreNoncontiguous256(VECT_CgMdStoreNoncontiguous_f64x2, t, bases, where);
        break;
    case 0xe008:
        VECT_CgMdStoreNoncontiguous_i32xN(t, bases, where, 2);
        break;
    case 0xe010:
        if (bases[0]->type.bits == g_103fa87c.bits || bases[0]->type.bits == g_103fa894.bits)
            VECT_CgMdStoreNoncontiguous_i32xN(t, bases, where, 4);
        else
            VECT_CgMdStoreNoncontiguous_i64xN(t, bases, where, 2);
        break;
    case 0xe020:
        if (bases[0]->type.bits == g_103fa87c.bits || bases[0]->type.bits == g_103fa894.bits)
            VECT_CgMdStoreNoncontiguous256(VECT_CgMdStoreNoncontiguous_i32x4, t, bases, where);
        else
            VECT_CgMdStoreNoncontiguous_i64xN(t, bases, where, 4);
        break;
    default:
        __assume(0);
    }
}
