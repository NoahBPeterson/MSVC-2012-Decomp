// build: ltcg
// @ 0x1004f200 forced 0,1,52,2,3,4,5,6,7,8,9,10,11,12,13,15,16,17,18,19,20,21,22,32,33,34,35,36,45,46,47,48,49,51,38,42,14,44,40,50/23,24,25,26,27,28,29,30,31,37,39,41,43; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; conv ?MakeIntrinsic@Tuple@@SIPAV1@KVTupleType@@PAV1@1111GP6IX11@Z1@Z dead=0; reg _source$1 ecx; reg _target$1 ecx
// RdrConstantVectorInitToIntrin (reader.obj): a run of constant stores into one array becomes a single load of the
// vector constant; the stores become the operands of the intrinsic.
struct tagSYM;
class Tuple;
typedef void (*InsertFn)(Tuple *, Tuple *);
enum TyBaseType { TY_VECTOR_FLOAT = 0xc, TY_VECTOR_DOUBLE = 0xd, TY_VECTOR_INT = 0xe };
enum TyFEAlign { ALIGN_0 };

class TupleType {
public:
    unsigned bits;                                  // bits 0..11: the size, bits 12..16: the base type
    TupleType() {}
    TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}

private:
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
};

class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    char field_d[3];
    TupleType type;                                 // 0x10
    int field_14;
    Tuple *prev;                                    // 0x18
    int field_1c[2];
    tagSYM *sym;                                    // 0x24
    int field_28[2];
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34

    static Tuple *MakeTmpReg(TupleType);
    static Tuple *MakeIntrinsic(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, Tuple *, unsigned short,
                                InsertFn, Tuple *);
    static Tuple *MakeSym(unsigned long, TupleType, tagSYM *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, InsertFn, Tuple *);
    static Tuple *ReplaceDst(Tuple *, Tuple *, Tuple *);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
};

struct tagSYM {
    char field_0[8];
    unsigned char kind;                             // 0x08
    char field_9[3];
    tagSYM *base;                                   // 0x0c
    char field_10[8];
    Tuple *definition;                              // 0x18
    char field_1c[0xc];
    int offset;                                     // 0x28
    int field_2c;
    unsigned char alignment;                        // 0x30: the logarithm + 1
};

extern const unsigned long SymExtractOpcode[];
Tuple *RdrConstantVectorInitHelper(Tuple *, tagSYM *, TupleType, int, int);
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);
unsigned long MapOpcode(unsigned long);

struct TagModule {
    char field_0[0x363];
    unsigned char hasSse;                           // 0x363
    unsigned char hasAvx;                           // 0x364
};
extern __declspec(thread) TagModule *tls_850;

// Its body stands in misc/maxvecsize.cpp. It is here because the linked caller keeps the offset in edx over the call.
__declspec(noinline) int MscGetMaximumVectorSize(int isFloat)
{
    if (isFloat)
        return tls_850->hasAvx ? 32 : 16;
    return tls_850->hasSse ? 16 : 0;
}

static __forceinline int AlignmentBytes(tagSYM *sym)
{
    unsigned char shift = sym->alignment - 1;
    return (int)(1i64 << shift);
}

void RdrConstantVectorInitToIntrin(Tuple *store, Tuple **last)
{
    Tuple *source = store->src;
    if (source->kind != 7 && source->kind != 8)
        return;
    Tuple *target = store->dst;
    if (target->kind != 2)
        return;
    tagSYM *sym = target->sym;
    tagSYM *base = sym->base;
    int length = AlignmentBytes(base);
    int offset = sym->offset;
    if (length < 16) {
        length = MscGetMaximumVectorSize(0);
        if (length == 0)
            return;
    } else {
        int longest = MscGetMaximumVectorSize(1);
        if (length >= longest)
            length = longest;
        if (offset % length)
            return;
    }

    TupleType type = store->type;
    int size = type.bits & 0xfff;
    TupleType vector;
    if (type.bits < 0x1001)
        return;
    if (type.bits == 0x1008 || type.bits == 0x1004 || type.bits <= 0x1002)
        vector = TupleType(TY_VECTOR_INT, length, ALIGN_0);
    else if (type.bits == 0x5004)
        vector = TupleType(TY_VECTOR_FLOAT, length, ALIGN_0);
    else if (type.bits == 0x5008)
        vector = TupleType(TY_VECTOR_DOUBLE, length, ALIGN_0);
    else
        return;

    unsigned short opcode;
    switch (vector.bits) {
    case 0xc010: opcode = 0x1fe; break;
    case 0xc020: opcode = 0x83a; break;
    case 0xd010: opcode = 0x2ad; break;
    case 0xd020: opcode = 0x839; break;
    case 0xe010:
        switch (type.bits) {
        case 0x1001: opcode = 0x30f; break;
        case 0x1002: opcode = 0x30e; break;
        case 0x1004: opcode = 0x30d; break;
        case 0x1008: opcode = 0x546; break;
        }
        break;
    case 0xe020:
        switch (type.bits) {
        case 0x1001: opcode = 0x83b; break;
        case 0x1002: opcode = 0x83c; break;
        case 0x1004: opcode = 0x83d; break;
        case 0x1008: opcode = 0x83e; break;
        }
        break;
    default:
        return;
    }

    Tuple *constant = RdrConstantVectorInitHelper(store, base, type, offset, offset + length);
    if (!constant)
        return;
    Tuple *value = Tuple::MakeTmpReg(vector);
    Tuple *intrinsic = Tuple::MakeIntrinsic(0x50d, vector, value, 0, 0, 0, 0, opcode, Tuple::InsertAfter, constant);
    value->sym->definition = intrinsic;
    tagSYM *whole = SymMakeEquiv(target->sym, vector, length, 0);
    Tuple *destination = Tuple::MakeSym(SymExtractOpcode[whole->kind], vector, whole);
    Tuple::MakeUnary(0x510, vector, destination, value, Tuple::InsertAfter, intrinsic);

    Tuple *done;
    int count = length / size;
    for (int i = 0; i < count; i++) {
        Tuple *element = Tuple::MakeTmpReg(type);
        Tuple::ReplaceDst(constant, constant->dst, element);
        element->sym->definition = constant;
        constant->opcode = MapOpcode(0x50d);
        constant->src->type = type;
        constant->type = type;
        Tuple::AppendSrc(intrinsic, element);
        done = constant;
        constant = constant->prev;
    }
    *last = done;
}
