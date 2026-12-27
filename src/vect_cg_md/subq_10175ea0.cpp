// @ 0x10175ea0 forced 0,1,2,3,4,5,6,7,8,9,12,14/10,11,13; conv ?MakeTmpIntrinsic@Tuple@@SIPAV1@GVTupleType@@PAV1@1P6IX11@Z1@Z dead=4; conv ?MakeTmpIntrinsic@Tuple@@SIPAV1@GVTupleType@@PAV1@P6IX11@Z1@Z dead=3; conv ?match@VectorOpcodeTable@@QBEGKVTupleType@@HW4ISA_AVAILABILITY@@@Z dead=0,4
// VECT_CgMdTranslateReduce_i128 (vect_cg_md.obj): translates a 128-bit vector reduction:
// shifts the vector by half its width and combines both halves until one element is left,
// then reads that element. Reconstructed from the 2012 listing only (no 2005/2008 source exists).
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned short Size() const { return (unsigned short)bits & 0xfff; }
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
    static void Unlink(Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static void ChangeSDSUtoSDMU(Tuple *);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpIntrinsic(unsigned short, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpIntrinsic(unsigned short, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeSymSimple(tagSYM *);
};
struct tagSYM {
    char pad_0[0x18];
    Tuple *def;                 // 0x18
};
enum ISA_AVAILABILITY { ISA_NONE };
class VectorOpcodeTable {
public:
    unsigned short match(unsigned long opcode, TupleType type, int width, ISA_AVAILABILITY isa) const;
};
extern const VectorOpcodeTable vectorOpcodeTable;
extern const TupleType g_103fa87c;
static __forceinline int kindMask(unsigned char kind)
{
    int mask = (1u << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// Read with an assertion, as in accessors.h: the original loads it for the test and for the call.
static __forceinline Tuple *definition(tagSYM *sym) { __assume(sym != 0); return sym->def; }

tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset);

Tuple *__fastcall VECT_CgMdTranslateReduce_i128(Tuple *a, TupleType element, Tuple *before)
{
    TupleType type = a->type;
    // Fold the upper half onto the lower one until one element is left.
    for (int half = 8; half >= element.Size(); half /= 2) {
        Tuple *whole = Tuple::MakeTmpUnary(0x50d, type, a, Tuple::InsertBefore, before);
        Tuple *count = Tuple::MakeTmpUnary(0x50d, g_103fa87c, Tuple::MakeIntConst(g_103fa87c, half),
                                           Tuple::InsertBefore, before);
        Tuple *source = whole->dst;
        Tuple *upper = Tuple::MakeTmpIntrinsic(0x2e6, type, source, count->dst, Tuple::InsertBefore, before);
        if (kindMask(a->kind) && definition(a->sym))
            Tuple::ChangeSDSUtoSDMU(definition(a->sym));
        whole = Tuple::MakeTmpUnary(0x50d, type, a, Tuple::InsertBefore, before);
        upper = Tuple::MakeTmpUnary(0x50d, type, upper->dst, Tuple::InsertBefore, before);
        unsigned short number = vectorOpcodeTable.match(0x52c, element, 0x80, ISA_NONE);
        a = Tuple::MakeTmpIntrinsic(number, type, whole->dst, upper->dst, Tuple::InsertBefore, before)->dst;
    }
    Tuple *result;
    if (element.Size() == 4) {
        Tuple *copy = Tuple::MakeTmpUnary(0x50d, type, a, Tuple::InsertBefore, before);
        result = Tuple::MakeTmpIntrinsic(0x2f7, element, copy->dst, Tuple::InsertBefore, before);
    } else if (element.Size() == 8) {
        Tuple *copy = Tuple::MakeTmpUnary(0x50d, type, a, Tuple::InsertBefore, before);
        result = Tuple::MakeTmpIntrinsic(0x75b, element, copy->dst, Tuple::InsertBefore, before);
    } else {
        Tuple *part = Tuple::MakeSymSimple(SymMakeEquiv(a->sym, element, element.Size(), 0));
        result = Tuple::MakeTmpUnary(0x510, element, part, Tuple::InsertBefore, before);
        Tuple::ChangeSDSUtoSDMU(a->sym->def);
    }
    return result;
}
