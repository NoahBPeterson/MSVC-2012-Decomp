// Expands strlen or wcslen as a loop that counts characters until it finds a zero.
#include "context.h"
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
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
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYMBOL *label; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeBinary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIndir(unsigned long, TupleType, tagSYM *, long, Tuple *, Tuple *, unsigned, unsigned char);
    static Tuple *MakeTmpVar(TupleType);
    static Tuple *MakeLabel(tagSYMBOL *);
    static Tuple *MakeTmpReg(TupleType);
    static Tuple *MakeBranch(unsigned long, unsigned char, Tuple *, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
};
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;
    unsigned char field_9;
    short field_a;
    tagSYM *first;
    int field_10;
    int field_14;
    Tuple *def;
    int field_1c[3];
    int offset;
    char field_2c[0x38];
};
template <class T, class V> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
Tuple *LoAssignResult(Tuple *, Tuple *, Tuple *);
unsigned MscGetSrcPasIndex(Tuple *);
extern TupleType g_103fa5c8;
extern TupleType g_103fa5cc;
extern TupleType g_103fa608;
unsigned long LoMOVorLEA(Tuple *);
#pragma pack(push, 1)
struct tagSYMBOL { char field_0[0x47]; unsigned short labelFlags; };
#pragma pack(pop)
tagSYMBOL *newlabel();
// @ 0x10150660 forced 0,1,3,4,5,7/2,6; frame align on
Tuple *CgiStringLengthMain(Tuple *instr, Tuple **const args, int wide)
{
    TupleType pointerType = args[0]->type;
    TupleType charType;
    int scale;
    if (!wide) {
        charType = g_103fa5cc;
        scale = 0;
    } else {
        charType = g_103fa5c8;
        scale = 1;
    }
    Tuple *text = Tuple::MakeTmpUnary(LoMOVorLEA(args[0]), pointerType, args[0], Tuple::InsertBefore, instr);
    Tuple *start = Tuple::MakeTmpVar(pointerType);
    Tuple::MakeUnary(0x13b, pointerType, start, text->dst, Tuple::InsertBefore, instr);
    Tuple *count = Tuple::MakeTmpVar(((TupleType &)tlsContext.pointerType));
    Tuple::MakeUnary(0x13b, ((TupleType &)tlsContext.pointerType), count, Tuple::MakeIntConst(((TupleType &)tlsContext.pointerType), -1), Tuple::InsertBefore, instr);
    Tuple *loop = Tuple::MakeLabel(newlabel());
    loop->label->labelFlags |= 4;
    Tuple::InsertBefore(instr, loop);
    Tuple::MakeUnary(0xf7, ((TupleType &)tlsContext.pointerType), count, count, Tuple::InsertBefore, instr);
    Tuple *base = Tuple::MakeTmpUnary(0x13b, pointerType, start, Tuple::InsertBefore, instr)->dst;
    Tuple *index = Tuple::MakeTmpUnary(0x13b, ((TupleType &)tlsContext.pointerType), count, Tuple::InsertBefore, instr)->dst;
    Tuple *element = Tuple::MakeIndir(0x4ff, charType, 0, 0, base, index, tlsContext.optimizing && !FWvmSafe.value ? MscGetSrcPasIndex(instr) : 0, 0xff);
    element->scale = scale;
    Tuple *flags = Tuple::MakeTmpReg(g_103fa608);
    flags->reg = &tlsContext.registers[353];
    Tuple *compare = Tuple::MakeBinary(0x32, charType, flags, element, Tuple::MakeIntConst(charType, 0), Tuple::InsertBefore, instr);
    flags->sym->def = compare;
    Tuple::MakeBranch(0xff, 2, loop, compare->dst, compare, Tuple::InsertBefore, instr);
    Tuple *length = Tuple::MakeTmpUnary(0x13b, ((TupleType &)tlsContext.pointerType), count, Tuple::InsertBefore, instr);
    return LoAssignResult(instr->dst, length->dst, instr);
}
