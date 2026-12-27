// Whether an instruction uses a register or memory in a way that keeps it where it is.
#include "context.h"
struct tagSYM;
struct tagBLOCK;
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
    union { tagBLOCK *block; unsigned leafFlags; };
    unsigned short line;
    unsigned short field_22;
    union { tagSYM *sym; unsigned char size; unsigned marks; };
    union { __int64 value; struct { union { int field_28; tagSYM *reg; }; union { int field_2c; tagSYM *indirect; }; }; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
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
    int field_38;
    Tuple *last;
};
struct tagSYMBOL;
struct tagFUNC {
    char field_0[0xe8];
    unsigned char flags;
};
extern const unsigned long RegAttrib[];
tagSYM *SSGetBESym(tagSYMBOL *);
// @ 0x1007bed0 forced 0,1,2,17,18,19,20,21,44,45,46,49,50,51,52~,56,64,47,48,65,67,57,58,59,60,63,25,37,38,39,40,41,42,43,3,4,5,6,7,8,26,27,32,33,34,35,36,15,16,66,9,10,11,28,29,30,31,22,23,24/12,13,14,53,54,55,61,62
int LmdIsSpecialInstr(Tuple *t)
{
    switch ((unsigned)t->opcode) {
    case 0x18: case 0x1f: case 0x59: case 0x82:
    case 0xe7: case 0xe8: case 0xe9: case 0xea: case 0xf8: case 0xf9: case 0xfa: case 0xfc: case 0xfd:
    case 0x10e: case 0x116: case 0x135: case 0x16a: case 0x170: case 0x171: case 0x1a8:
    case 0x1d7: case 0x1d8: case 0x1d9: case 0x1da: case 0x1db: case 0x1dc:
    case 0x204: case 0x205: case 0x206: case 0x207: case 0x20a: case 0x20d: case 0x212: case 0x22f: case 0x230:
    case 0x286: case 0x29a: case 0x29b: case 0x2ae: case 0x2af: case 0x2b0: case 0x2b1:
    case 0x2c4: case 0x2c5: case 0x2c6: case 0x2c7: case 0x2c8: case 0x2c9: case 0x2ca: case 0x2cb: case 0x2cc:
    case 0x318: case 0x3db: case 0x4e8: case 0x4f0: case 0x4f2: case 0x4f3: case 0x51b:
        return 1;
    }
    int lists = 0;
    for (Tuple *leaf = t->src; leaf || lists++ == 0 && (leaf = t->dst); leaf = leaf->next) {
        if (leaf->kind == 1) {
            int number = leaf->reg->first->number;
            if (number != 0x161 && RegAttrib[number] & 2)
                return 1;
            if (tlsContext.profileMode == 1 && (number == 0xc || number == 0xb || number == 0xd))
                return 1;
        } else {
            if ((1 << leaf->kind & 6 || leaf->kind == 6) && leaf->leafFlags & 0x100)
                return 1;
            if (tlsContext.func->flags & 0x40 && leaf->kind == 2) {
                tagSYM *sym = leaf->sym;
                if (sym->first == SSGetBESym(tlsContext.argSave))
                    return 1;
            }
        }
    }
    return 0;
}
