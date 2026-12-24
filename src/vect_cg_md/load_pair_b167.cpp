// Loads the two elements of a vector from separate places and puts them together: one function for each kind of
// element, all called from VECT_CgMdLoadNoncontiguous. The third argument is not used.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    explicit TupleType(unsigned b) : bits(b) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned short Size() const { return bits & 0xfff; }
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
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpIntrinsic(unsigned short, TupleType, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpIntrinsic(unsigned short, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpIntrinsic(unsigned short, TupleType, Tuple *, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIntrinsic(unsigned short, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIntrinsic(unsigned short, TupleType, Tuple *, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIntrinsic(unsigned short, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpIntrinsic(unsigned short, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpVar(TupleType);
    static Tuple *MakeSymSet(unsigned);
    static Tuple *MakeIndir(unsigned long, TupleType, tagSYM *, long, Tuple *, Tuple *, unsigned, unsigned char);
};
// The start of std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> >.
struct TupleVector {
    Tuple **first, **last, **end;
    Tuple *&operator[](unsigned i) { return first[i]; }
};
TupleType VECT_CgVectorizeType(TupleType type, int width, TupleType *scalar);
unsigned ItfNewPAS(unsigned, long, unsigned);
// Copies the type out of the call's result, which then stays in memory until its first use.
static __forceinline TupleType Same(TupleType type) { return type; }
// Copies the address of one element to a temporary. The address is read twice from the vector here: a single read gives
// other registers.
static __forceinline Tuple *LoadCopy(TupleVector &bases, int index, Tuple *before)
{
    Tuple *base = bases[index];
    return Tuple::MakeTmpUnary(0x50d, base->type, bases[index], Tuple::InsertBefore, before);
}
extern const TupleType g_103fa884;      // a vector of two doubles

// @ 0x10254da0 forced conv ?MakeTmpIntrinsic@Tuple@@SIPAV1@GVTupleType@@PAV1@P6IX11@Z1@Z dead=3; conv ?MakeTmpIntrinsic@Tuple@@SIPAV1@GVTupleType@@PAV1@1P6IX11@Z1@Z dead=4; frame align pad
// Two doubles.
void sub_10254da0(TupleVector &bases, Tuple *t, Tuple *, int width, int)
{
    int count = *(volatile int *)&width;     // read before the call's other arguments: `vector` then takes its slot
    TupleType vector(Same(VECT_CgVectorizeType(t->type, count, 0)));
    Tuple *low = LoadCopy(bases, 0, t);
    low = Tuple::MakeTmpIntrinsic(0x201, vector, low->dst, Tuple::InsertBefore, t);
    Tuple *high = LoadCopy(bases, 1, t);
    high = Tuple::MakeTmpIntrinsic(0x201, vector, high->dst, Tuple::InsertBefore, t);
    low = Tuple::MakeTmpUnary(0x50d, vector, low->dst, Tuple::InsertBefore, t);
    high = Tuple::MakeTmpUnary(0x50d, vector, high->dst, Tuple::InsertBefore, t);
    Tuple::MakeTmpIntrinsic(0x1ec, vector, low->dst, high->dst, Tuple::InsertBefore, t);
}

// @ 0x10254e90 forced conv ?MakeTmpIntrinsic@Tuple@@SIPAV1@GVTupleType@@PAV1@P6IX11@Z1@Z dead=3; conv ?MakeTmpIntrinsic@Tuple@@SIPAV1@GVTupleType@@PAV1@1P6IX11@Z1@Z dead=4; frame align pad; reg t503 edx; reg t495 edx; reg t496 eax
// Two integers of 4 bytes.
void sub_10254e90(TupleVector &bases, Tuple *t, Tuple *, int width, int stride)
{
    TupleType type = t->type;
    int count = *(volatile int *)&width;     // read before the call's other arguments: `vector` then takes its slot
    TupleType vector(Same(VECT_CgVectorizeType(type, count, 0)));
    unsigned pas = ItfNewPAS(t->src->field_28, 0, t->type.Size());
    Tuple *value = Tuple::MakeIndir(0x4fe, t->type, 0, 0, bases[0], 0, pas, 0xff);
    value = Tuple::MakeTmpUnary(0x512, type, value, Tuple::InsertBefore, t);
    value = Tuple::MakeTmpUnary(0x50d, type, value->dst, Tuple::InsertBefore, t);
    Tuple *low = Tuple::MakeTmpIntrinsic(0x2f6, vector, value->dst, Tuple::InsertBefore, t);
    pas = ItfNewPAS(t->src->field_28, stride, t->type.Size());
    value = Tuple::MakeIndir(0x4fe, t->type, 0, 0, bases[1], 0, pas, 0xff);
    value = Tuple::MakeTmpUnary(0x512, type, value, Tuple::InsertBefore, t);
    value = Tuple::MakeTmpUnary(0x50d, type, value->dst, Tuple::InsertBefore, t);
    Tuple *high = Tuple::MakeTmpIntrinsic(0x2f6, vector, value->dst, Tuple::InsertBefore, t);
    low = Tuple::MakeTmpUnary(0x50d, vector, low->dst, Tuple::InsertBefore, t);
    high = Tuple::MakeTmpUnary(0x50d, vector, high->dst, Tuple::InsertBefore, t);
    Tuple::MakeTmpIntrinsic(0x307, vector, low->dst, high->dst, Tuple::InsertBefore, t);
}

// @ 0x10178da0 forced conv ?MakeIntrinsic@Tuple@@SIPAV1@GVTupleType@@PAV1@111P6IX11@Z1@Z dead=6; frame align pad; reg t377 edx; reg t386 edx; order 1 4 < 1
// Two integers of 8 bytes.
void sub_10178da0(TupleVector &bases, Tuple *t, Tuple *, int width, int stride)
{
    int count = *(volatile int *)&width;     // read before the call's other arguments: `vector` then takes its slot
    TupleType vector(Same(VECT_CgVectorizeType(t->type, count, 0)));
    // No code of its own: it ends the scheduler's first region one instruction earlier, as in the original.
    _ReadWriteBarrier();
    Tuple *result = Tuple::MakeTmpVar(vector);
    Tuple *address = LoadCopy(bases, 0, t);
    Tuple *memory = Tuple::MakeSymSet(ItfNewPAS(t->src->field_28, 0, t->type.Size()));
    Tuple::MakeIntrinsic(0x30b, vector, result, address->dst, memory, Tuple::InsertBefore, t);
    Tuple *low = Tuple::MakeTmpUnary(0x50d, vector, result, Tuple::InsertBefore, t);
    address = LoadCopy(bases, 1, t);
    memory = Tuple::MakeSymSet(ItfNewPAS(t->src->field_28, stride, t->type.Size()));
    Tuple::MakeIntrinsic(0x2a9, g_103fa884, result, low->dst, address->dst, memory, Tuple::InsertBefore, t);
}
