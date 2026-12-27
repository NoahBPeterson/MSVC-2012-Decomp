// Makes the block fill or block copy that a loop is replaced by, with its operands converted and its type recorded.
#include "context.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
enum TyBaseType { TY_NONE };
enum TyFEAlign { TY_ALIGN_NONE };
class TupleType {
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
public:
    TupleType(TyBaseType base, int size) { Init(base, size, TY_ALIGN_NONE); }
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
    union { tagBLOCK *block; unsigned leafFlags; unsigned scale : 4; };
    int line;
    union { tagSYM *sym; struct { unsigned char size; unsigned char tag; }; };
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
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *AppendDst(Tuple *, Tuple *);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeSymSet(unsigned);
    static Tuple *MakeTmpReg(TupleType);
    static Tuple *MakeMbUnary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIntrinsic(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, Tuple *, unsigned short, void (*)(Tuple *, Tuple *), Tuple *);
};
struct tagGOPTLIST {
    tagGOPTLIST *next;
    Tuple *tup;
};
struct tagSYM {
    TupleType type;
    int field_4;
    unsigned char kind;
    unsigned char field_9;
    short field_a;
    tagSYM *first;
    int field_10;
    int field_14;
    Tuple *def;
    struct tagHSH *hash;
    unsigned long number;
    int field_24[5];
    short field_38;
    unsigned short flags;
    tagGOPTLIST *derived;
    int field_40[7];
    tagGOPTLIST *defs;
    tagGOPTLIST *uses;
};
unsigned char LoptIsRegionConstant(Tuple *);
extern TupleType g_103e7908;
extern TupleType g_103e7910;
static __forceinline CContext *State()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state;
}
Tuple *GoptGenerateConvert(TupleType, Tuple *, Tuple *);
void LoptAppendBlockMoveInitType(Tuple *, TupleType, unsigned char);
// @ 0x10157e20 forced 0,1,2,3,5,6,7,9,11,4,10,8; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; conv ?MakeIntrinsic@Tuple@@SIPAV1@KVTupleType@@PAV1@1111GP6IX11@Z1@Z dead=0; reg _valueSize$1 ecx
Tuple *LoptGenerateBlockMoveInit(Tuple *target, unsigned targetPas, unsigned char targetLog, Tuple *source, unsigned sourcePas, unsigned char sourceLog,
    TupleType type, unsigned char flag, Tuple *length, Tuple *instr)
{
    unsigned short intrinsic;
    TupleType valueType;
    if (LoptIsRegionConstant(source)) {
        intrinsic = 0xad;
        valueType = State()->managed ? g_103e7910 : type;
    } else {
        intrinsic = 0xac;
        valueType = ((TupleType &)State()->pointerType);
    }
    TupleType lengthType;
    lengthType = TupleType((TyBaseType)2, State()->managed == 0 ? 8 : 4);
    length = GoptGenerateConvert(lengthType, length, instr);
    source = GoptGenerateConvert(valueType, source, instr);
    target = GoptGenerateConvert(((TupleType &)State()->pointerType), target, instr);
    Tuple *size = Tuple::MakeTmpUnary(0x50d, lengthType, length, Tuple::InsertBefore, instr);
    unsigned base = valueType.bits >> 12 & 0x1f;
    Tuple *value;
    if (base == 6 || base == 7) {
        Tuple *reg = Tuple::MakeTmpReg(valueType);
        int valueSize = valueType.bits & 0xfff;
        value = Tuple::MakeMbUnary(0x524, valueType, reg, source, Tuple::MakeIntConst(g_103e7908, valueSize), Tuple::InsertBefore, instr);
        reg->sym->def = value;
    } else
        value = Tuple::MakeTmpUnary(0x50d, valueType, source, Tuple::InsertBefore, instr);
    Tuple *address = Tuple::MakeTmpUnary(0x50d, ((TupleType &)State()->pointerType), target, Tuple::InsertBefore, instr);
    Tuple *call = Tuple::MakeIntrinsic(0, g_103e7908, 0, address->dst, value->dst, size->dst, 0, intrinsic, Tuple::InsertBefore, instr);
    Tuple *alignment = Tuple::MakeTmpUnary(0x50d, g_103e7908, Tuple::MakeIntConst(g_103e7908, (__int64)1 << (unsigned char)(targetLog - 1)), Tuple::InsertBefore, size);
    Tuple::AppendSrc(call, alignment->dst);
    if (intrinsic == 0xac) {
        alignment = Tuple::MakeTmpUnary(0x50d, g_103e7908, Tuple::MakeIntConst(g_103e7908, (__int64)1 << (unsigned char)(sourceLog - 1)), Tuple::InsertBefore, alignment);
        Tuple::AppendSrc(call, alignment->dst);
        Tuple::AppendSrc(call, Tuple::MakeSymSet(sourcePas));
    }
    Tuple::AppendDst(call, Tuple::MakeSymSet(targetPas));
    LoptAppendBlockMoveInitType(call, type, flag);
    return call;
}
