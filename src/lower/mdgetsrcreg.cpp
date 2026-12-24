// Lowering: the machine register required at each source operand.
#include "tuple.h"

struct tagSYM { char field_0[0x64]; };
extern __declspec(thread) tagSYM *tls_113f4;
tagSYM *RegGetSubReg(tagSYM *reg, int width, int offset);

static __forceinline unsigned short Size(Tuple *t)
{
    return (unsigned short)t->type.bits & 0xfff;
}

static __forceinline tagSYM *regAt(int number)
{
    return &tls_113f4[number];
}

// @ 0x1019d480 open 82% layout: the root comparison is 0x20d but the case order, shared register returns and cold branches differ
tagSYM *LoMdGetSrcRegConstraint(Tuple *t, int n)
{
    tagSYM *reg = 0;
    switch ((unsigned)t->opcode) {
    case 0x19:
        reg = regAt(49);
        break;
    case 0x1a:
        if (n == 0) reg = Size(t) == 4 ? regAt(17) : regAt(1);
        break;
    case 0x4f: case 0x153:
        if (n == 0) reg = regAt(8);
        else if (n == 1) reg = regAt(7);
        break;
    case 0x54: case 0x121:
        if (n == 2) reg = RegGetSubReg(regAt(1), Size(t) * 8, 0);
        break;
    case 0x70:
        if (n == 0) reg = regAt(33);
        break;
    case 0x76: case 0xf3:
        if (Size(t) == 1) {
            if (n == 1) reg = regAt(33);
        } else {
            if (n == 1) reg = RegGetSubReg(regAt(3), Size(t) * 8, 0);
            else if (n == 2) reg = RegGetSubReg(regAt(1), Size(t) * 8, 0);
        }
        break;
    case 0xf4: case 0x163:
        if (n == 1) reg = RegGetSubReg(regAt(1), Size(t) * 8, 0);
        break;
    case 0xf8:
        if (n == 0) reg = regAt(35);
        break;
    case 0x128:
        if (n == 0) reg = regAt(7);
        break;
    case 0x12f: case 0x130: case 0x319:
        if (n == 2) reg = regAt(8);
        break;
    case 0x13a:
        if (n == 0) reg = regAt(1);
        else if (n == 1) reg = regAt(18);
        else if (n == 2) reg = regAt(19);
        break;
    case 0x168:
        if (n == 0) reg = regAt(18);
        else if (n == 1) reg = regAt(17);
        break;
    case 0x170:
        if (n == 0) reg = regAt(35);
        else if (n == 1) reg = RegGetSubReg(regAt(1), Size(t) * 8, 0);
        break;
    case 0x200: case 0x203: case 0x215: case 0x216:
    case 0x21a: case 0x21b: case 0x288: case 0x28a:
        if (n == 1) reg = regAt(50);
        break;
    case 0x204: case 0x205: case 0x2cb:
        if (n == 0) reg = regAt(18);
        break;
    case 0x209:
        if (n == 0) reg = regAt(7);
        else if (n == 1) reg = regAt(8);
        else if (n == 2) reg = regAt(2);
        break;
    case 0x20a:
        if (n == 0) reg = regAt(35);
        else if (n == 1) reg = regAt(8);
        else if (n == 2) reg = regAt(2);
        break;
    case 0x20b:
        if (n == 0) reg = regAt(7);
        else if (n == 1) reg = regAt(2);
        break;
    case 0x20c:
        if (n == 0) reg = regAt(8);
        else if (n == 1) reg = regAt(7);
        else if (n == 2) reg = regAt(2);
        break;
    case 0x20d:
        if (n == 0) reg = regAt(35);
        else if (n == 1) reg = regAt(7);
        else if (n == 2) reg = regAt(2);
        break;
    case 0x20e:
        if (n == 0) reg = regAt(1);
        else if (n == 1) reg = regAt(8);
        else if (n == 2) reg = regAt(2);
        break;
    case 0x20f:
        if (n == 0) reg = regAt(8);
        else if (n == 1) reg = RegGetSubReg(regAt(1), Size(t->src->next) * 8, 0);
        else if (n == 2) reg = regAt(2);
        break;
    case 0x21c:
        if (n == 0) reg = regAt(1);
        else if (n == 1) reg = regAt(8);
        break;
    case 0x220:
        if (n == 0) reg = regAt(1);
        else if (n == 1) reg = regAt(18);
        break;
    case 0x221:
        if (n == 0) reg = regAt(17);
        break;
    case 0x223: case 0x224: case 0x225:
        if (n == 0) reg = regAt(1);
        break;
    case 0x289: case 0x28b:
        if (n == 2) reg = regAt(50);
        break;
    case 0x29c:
        if (n == 0) reg = regAt(8);
        else if (n == 1) reg = RegGetSubReg(regAt(1), Size(t->src->next) * 8, 0);
        break;
    case 0x2b0: case 0x2cc:
        if (n == 0) reg = regAt(18);
        else if (n == 1) reg = regAt(17);
        else if (n == 2) reg = regAt(19);
        break;
    case 0x2b1:
        if (n == 0) reg = regAt(18);
        else if (n == 1) reg = regAt(1);
        else if (n == 2) reg = regAt(3);
        break;
    case 0x2c5: case 0x2c8:
        if (n == 1) reg = regAt(17);
        else if (n == 2) reg = regAt(19);
        break;
    case 0x2c6: case 0x2c7: case 0x2c9: case 0x2ca:
        if (n == 0) reg = regAt(17);
        else if (n == 1) reg = regAt(19);
        break;
    case 0x4e1:
        if (n == 1) reg = RegGetSubReg(regAt(3), Size(t) * 8, 0);
        break;
    }
    return reg;
}
