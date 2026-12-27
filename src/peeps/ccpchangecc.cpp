// build: ltcg
// Changes the condition code that an instruction tests.
#include "context.h"
struct tagSYM;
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
    unsigned opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition : 5;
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
    union { int field_3c; unsigned char mark; };
    int field_40;
    int field_44;
    unsigned short intrinNum;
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
    Tuple *writer;                  // 0x38
    Tuple *last;
    int writes;                     // 0x40
    int uses;                       // 0x44
};
extern const int TupCCEncode[];
extern const unsigned long MdCCToSetccInstr[];
extern const unsigned long MdCCToCMovccInstr[];
void LoCorrectCBranch(Tuple *t, unsigned char condition);
void PogoFixCBranch(Tuple *t, unsigned char condition);
unsigned long MapOpcode(unsigned long opcode);
// The condition code that an instruction tests; the real body, which leaves ecx alone.
__declspec(noinline) unsigned char __fastcall CCPTupCondcode(Tuple *t)
{
    unsigned long op = (unsigned long)t->opcode;
    if (op > 0x100) {
        if (op > 0x546) {
            if (op == 0x552)
                return t->mark;
            return 0;
        }
        if (op == 0x546)
            return t->condition;
        switch (op - 0x276) {
        case 0:  return 1;
        case 1:  return 0xb;
        case 2:  return 3;
        case 3:  return 4;
        case 4:  return 9;
        case 5:  return 7;
        case 6:  return 8;
        case 7:  return 0xa;
        case 8:  return 6;
        case 9:  return 5;
        case 10: return 0xc;
        case 11: return 0;
        case 12: return 0xd;
        case 13: return 0xe;
        case 14: return 0xf;
        case 15: return 0x10;
        default: return 0;
        }
    }
    if (op < 0xff) {
        switch (op - 0x22) {
        case 0:  return 2;
        case 1:  return 1;
        case 2:  return 0xb;
        case 3:  return 3;
        case 4:  return 4;
        case 5:  return 9;
        case 6:  return 7;
        case 7:  return 8;
        case 8:  return 0xa;
        case 9:  return 6;
        case 10: return 5;
        case 11: return 0xc;
        case 12: return 0;
        case 13: return 0xd;
        case 14: return 0xe;
        case 15: return 0xf;
        default: return 0;
        }
    }
    return t->condition;
}

// @ 0x10081650 forced 0,1,2,3,4,5,10,12,14,6,7,9,8,11,13
void CCPChangeCC(Tuple *t, unsigned char condition)
{
    if (condition == CCPTupCondcode(t))
        return;
    if (t->opcode > 0 && t->opcode < 0x4f5)
        LoCorrectCBranch(t, condition);
    switch (t->kind) {
    case 0x10:
        t->mark = condition;
        break;
    case 0x11:
        if (tlsContext.profileMode)
            PogoFixCBranch(t, condition);
        t->condition = condition;
        break;
    default:
        if (t->opcode <= 0x31)
            t->opcode = MapOpcode(MdCCToCMovccInstr[TupCCEncode[condition]]);
        else
            t->opcode = MapOpcode(MdCCToSetccInstr[TupCCEncode[condition]]);
        break;
    }
}
