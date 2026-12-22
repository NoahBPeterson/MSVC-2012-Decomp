// Takes a conversion off an operand and puts it on the result of the instruction.
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    static bool EquivType(const TupleType &a, const TupleType &b);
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
    static void DetachInstrMemRefRegs(Tuple *);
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
#include "accessors.h"
CHECKED_READ(src)
CHECKED_READ(dst)
extern __declspec(thread) int tls_f6ec;
Tuple *OptLiftSrc(Tuple *, Tuple *);
Tuple *OptInsertConvert(Tuple *, Tuple *, TupleType);
void OptChangeDstType(Tuple *, TupleType);
void SymFree(tagSYM *);
tagSYM *SymMakeTmpReg(TupleType);
void SymSetSyDef(tagSYM *, Tuple *);
Tuple *OptPushShortConvertWayDown(Tuple *, Tuple *);
static __forceinline void SetDef(tagSYM *sym, Tuple *def)
{
    if (sym->owner->field_10)
        SymSetSyDef(sym, def);
    else
        sym->def = def;
}
// @ 0x1004c100 forced 0,1,6,8,9,10,7,2,4,5,3
Tuple *OptPopCvt(Tuple *t, Tuple *convert, TupleType type, Tuple *parent)
{
    TupleType wide = convert->type;
    if (TupleType::EquivType(type, Read_src(convert)->type))
        OptLiftSrc(convert, t);
    else {
        convert->type = type;
        Tuple *dst = convert->dst;
        SymFree((tagSYM *)dst->sym->owner);
        dst->sym = SymMakeTmpReg(type);
        dst->type = type;
        SetDef(dst->sym, convert);
        OptPushShortConvertWayDown(convert, t);
    }
    t->type = type;
    if (t->opcode != 0x53d) {
        Tuple *dst = t->dst;
        OptChangeDstType(dst, type);
    }
    Tuple *result = OptInsertConvert(t, parent, wide);
    if (!(1 << result->kind & 0xffe)) {
        Tuple::DetachInstrMemRefRegs(result);
        result->size = 2;
    }
    tls_f6ec = 1;
    return result;
}
