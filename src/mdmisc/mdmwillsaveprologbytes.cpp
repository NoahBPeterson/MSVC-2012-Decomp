// Bytes saved in one operand when a register holds the frame address moved by `base`.
#include "context.h"
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    union { unsigned bits; unsigned short size : 12; };
    unsigned BaseType() const { return bits >> 12 & 0x1f; }
    unsigned short Size() const { return bits & 0xfff; }
    TupleType() {}
    explicit TupleType(unsigned b) : bits(b) {}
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
    static Tuple *MakeTmpIntrinsic(unsigned short, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpIntrinsic(unsigned short, TupleType, Tuple *, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIntrinsic(unsigned short, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIntrinsic(unsigned short, TupleType, Tuple *, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIntrinsic(unsigned short, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
};
struct tagSYMBOL { char field_0[0x18]; int offset; };
struct tagSYM {
    TupleType type;
    tagSYMBOL *symbol;                      // 0x04
    unsigned char kind;                     // 0x08
    unsigned char flags;                    // 0x09
    char field_a[2];
    tagSYM *owner;                          // 0x0c
    char field_10[0x10];
    unsigned number;                        // 0x20: a register's number
    int field_24;
    int offset;                             // 0x28
    int field_2c;
    char field_30[0x34];
};
struct tagBLOCK { char field_0[0x1c]; Tuple *first; };
struct tagFLOWGRAPH { tagBLOCK *first; };

struct tagFUNC { char field_0[0x58]; int field_58; char field_5c[0x18]; tagSYM *frame; };
unsigned SSGetPASIndex(tagSYMBOL *);
tagSYM *MscGetCorrespondingXMMRegister(tagSYM *, int);
// Whether an instruction names none of the registers that need a longer encoding.
__forceinline int UsesNoExtendedRegister(Tuple *t)
{
    int list = 0;
    for (Tuple *operand = t->src; operand || (!list++ && (operand = t->dst)); operand = operand->next) {
        if (operand->kind == 1) {
            tagSYM *reg = operand->reg;
            if (reg && reg->kind == 1) {
                unsigned number = MscGetCorrespondingXMMRegister(reg, 0)->number;
                if ((number >= 9 && number <= 0x10) || (number >= 0x98 && number <= 0x9f))
                    return 0;
            }
        }
    }
    return 1;
}
// @ 0x100b27d0 forced 0,7,46,47,1,2,3,4,5,6,8,9,10,11,12,13,14,16,17,20,23,24,25,26,45,27,28,29,30,31,32,33,42,15,39,43,44,18,19,34,35,36,37,38,40,41,21,22
int MdmWillSavePrologBytes(tagFUNC *func, Tuple *t, Tuple *operand, unsigned long reg, long base, long *newOffset)
{
    long offset;
    if ((1 << operand->kind) & 0x60) {
        Tuple *address = operand->src;
        if (!address || address->kind != 1)
            return 0;
        tagSYM *addressReg = address->reg;
        if (!addressReg || addressReg->kind != 1 || addressReg->number != 5)
            return 0;
        offset = operand->field_38;
    } else {
        if (operand->opcode != 0x4fc)
            return 0;
        if (func->field_58 || func->frame != &tlsContext.registers[5])
            return 0;
        tagSYMBOL *symbol = operand->sym->owner->symbol;
        if (!symbol || !SSGetPASIndex(symbol) || !(operand->sym->flags & 2))
            return 0;
        offset = operand->sym->offset + symbol->offset;
    }
    int saved;
    if (base == 0) {
        saved = 1;
    } else {
        if (!offset)
            return 0;
        int before = (unsigned)(offset + 0x80) > 0xff;
        offset -= base;
        int after = (unsigned)(offset + 0x80) > 0xff;
        saved = ((before && !after) - (after && !before)) * 3 + 1;
    }
    *newOffset = offset;
    if (saved > 0 && reg >= 9) {
        if (8 != t->type.Size() || !((1 << t->type.BaseType()) & 0x1e))
            saved -= UsesNoExtendedRegister(t);
    }
    return saved;
}
