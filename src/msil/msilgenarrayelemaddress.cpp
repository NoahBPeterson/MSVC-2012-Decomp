// build: ltcg /Ob1
// Makes the address of an array element by an intrinsic, keeping the array's object-pointer flag.
enum tagMEMPOOL { MEMPOOL_DEFAULT };
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
enum TyBaseType { TYBT_NONE };
enum TyFEAlign { TYFEA_NONE };
class TupleType {
    void Init(TyBaseType, unsigned short, TyFEAlign);
public:
    unsigned bits;
    TupleType() {}
    TupleType(unsigned base, unsigned short size) { Init((TyBaseType)base, size, TYFEA_NONE); }
    unsigned short Size() const { return (unsigned short)bits & 0xfff; }
    unsigned Base() const { return bits >> 12 & 0x1f; }
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    union { unsigned char flags; struct { unsigned char field_d : 7; unsigned char isGcPtrRef : 1; }; };
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    union { Tuple *prev; unsigned long token; };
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
    void set_isGcPtrRef(unsigned char);
    static Tuple *MakeTmpReg(TupleType);
    static Tuple *MakeIntrinsic(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, Tuple *, unsigned short, void (*)(Tuple *, Tuple *), Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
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
struct tagLOADSYM { Tuple *def0; int field_4; unsigned char field_8; unsigned char field_9; union { unsigned char flags; struct { unsigned char field_a : 6; unsigned char isGcPtr : 1; }; }; };
struct TLSBLOCK { char field_0[0xdca0]; TupleType ptrType; };
__declspec(thread) TLSBLOCK tls_0;
// The real body (0x10048420), here so the linked build sees what it changes.
__declspec(noinline) void Tuple::set_isGcPtrRef(unsigned char value)
{
    flags = (flags & 0x7f) | (value << 7);
}
// Invented: a second caller, so the link does not specialize set_isGcPtrRef for one caller. The original has many.
__declspec(noinline) void KeepGcPtrRef(Tuple *t, unsigned char value)
{
    t->set_isGcPtrRef(value);
}
// @ 0x101fd4c0 forced conv ?MakeIntrinsic@Tuple@@SIPAV1@KVTupleType@@PAV1@1111GP6IX11@Z1@Z dead=0; frame align pad
Tuple *MSILGenArrayElemAddress(Tuple *arr, Tuple *index, Tuple *extra, Tuple *where)
{
    Tuple *tmp = Tuple::MakeTmpReg(tls_0.ptrType);
    tmp->set_isGcPtrRef(arr->isGcPtrRef);
    tagLOADSYM *sym = (tagLOADSYM *)tmp->sym;
    sym->isGcPtr = arr->isGcPtrRef;
    Tuple *a = Tuple::MakeTmpUnary(0x50d, arr->type, arr, Tuple::InsertBefore, where);
    Tuple *b = Tuple::MakeTmpUnary(0x50d, index->type, index, Tuple::InsertBefore, where);
    Tuple *addr = Tuple::MakeIntrinsic(0, tls_0.ptrType, tmp, a->dst, b->dst, 0, 0, 0xba7, Tuple::InsertBefore, where);
    tmp->sym->def = addr;
    if (extra)
        Tuple::AppendSrc(addr, Tuple::MakeTmpUnary(0x50d, extra->type, extra, Tuple::InsertBefore, addr)->dst);
    return Tuple::Copy(tmp, MEMPOOL_DEFAULT);
}
