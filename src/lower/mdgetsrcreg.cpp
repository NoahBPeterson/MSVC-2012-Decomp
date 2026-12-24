// Lowering: the machine register required at each source operand.
#include "tuple.h"

struct tagSYM { char field_0[0x64]; };
struct ThreadState {
    char field_0[0x113f4];
    tagSYM *regs;                                       // 0x113f4, the machine register table
};
extern __declspec(thread) ThreadState tls_0;
tagSYM *RegGetSubReg(tagSYM *reg, int width, int offset);

// Spelled as in LoMdGetDstRegConstraint (savant_b57.cpp).
#define SizeOf(t) ((unsigned short)(t)->type.bits & 0xfff)
static __forceinline int BitsOf(Tuple *t) { return ((unsigned short)t->type.bits & 0xfff) << 3; }
#define REG_AT(number) (&tls_0.regs[number])

// Each case returns by itself; one variable for the result gives other code.
// @ 0x1019d480 forced 0,1,2,3,4,45,46,47,48,49,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,71,27,65,66,67,68,69,70,131,132,133,134,135,136,5,6,7,8,9,10,11,94,98,100,101,76,77,54,55,56,57,82,83,84,153,154,53,93,99,28,29,30,72,73,74,75,112,113,147,148,159,117,118,119,103,87,31,32,33,34,78,124,126,120,114,79/95,96,97,125,50,51,52,127,128,121,129,130,160,161,108,122,123,109,110,111,88,89,90,91,92,171,137~,140,141,138,139,142,143,144,145,146,162,149,150,86,151,152,163,80,81,85,35,36,37,38,39,40,41,42,43,44,104,105,106,155,156,164,165,168,169,157,158,58,59,60,61,62,63,64,166,167,170,115,116,107,102; lines docs/forced/1019d480.txt
tagSYM *LoMdGetSrcRegConstraint(Tuple *t, int n)
{
    switch ((unsigned)t->opcode) {
    case 0x19:
        return REG_AT(49);
    case 0x1a:
        if (n == 0) {
            if (SizeOf(t) == 4)
                return REG_AT(17);
            return REG_AT(1);
        }
        break;
    case 0x4f: case 0x153:
        if (n == 0) return REG_AT(8);
        if (n == 1) return REG_AT(7);
        break;
    case 0x54: case 0x121:
        if (n == 2) return RegGetSubReg(REG_AT(1), BitsOf(t), 0);
        break;
    case 0x70:
        if (n == 0) return REG_AT(33);
        break;
    case 0x76: case 0xf3:
        if (SizeOf(t) == 1) {
            if (n == 1) return REG_AT(33);
        } else {
            if (n == 1) return RegGetSubReg(REG_AT(3), BitsOf(t), 0);
            if (n == 2) return RegGetSubReg(REG_AT(1), BitsOf(t), 0);
        }
        break;
    case 0xf4: case 0x163:
        if (n == 1) return RegGetSubReg(REG_AT(1), BitsOf(t), 0);
        break;
    case 0xf8:
        if (n == 0) return REG_AT(35);
        break;
    case 0x128:
        if (n == 0) return REG_AT(7);
        break;
    case 0x12f: case 0x130: case 0x319:
        if (n == 2) return REG_AT(8);
        break;
    case 0x13a:
        if (n == 0) return REG_AT(1);
        if (n == 1) return REG_AT(18);
        if (n == 2) return REG_AT(19);
        break;
    case 0x168:
        if (n == 0) return REG_AT(18);
        if (n == 1) return REG_AT(17);
        break;
    case 0x170:
        if (n == 0) return REG_AT(35);
        if (n == 1) return RegGetSubReg(REG_AT(1), BitsOf(t), 0);
        break;
    case 0x200: case 0x203: case 0x215: case 0x216:
    case 0x21a: case 0x21b: case 0x288: case 0x28a:
        if (n == 1) return REG_AT(50);
        break;
    case 0x204: case 0x205: case 0x2cb:
        if (n == 0) return REG_AT(18);
        break;
    case 0x209:
        if (n == 0) return REG_AT(7);
        if (n == 1) return REG_AT(8);
        if (n == 2) return REG_AT(2);
        break;
    case 0x20a:
        if (n == 0) return REG_AT(35);
        if (n == 1) return REG_AT(8);
        if (n == 2) return REG_AT(2);
        break;
    case 0x20b:
        if (n == 0) return REG_AT(7);
        if (n == 1) return REG_AT(2);
        break;
    case 0x20c:
        if (n == 0) return REG_AT(8);
        if (n == 1) return REG_AT(7);
        if (n == 2) return REG_AT(2);
        break;
    case 0x20d:
        if (n == 0) return REG_AT(35);
        if (n == 1) return REG_AT(7);
        if (n == 2) return REG_AT(2);
        break;
    case 0x20e:
        if (n == 0) return REG_AT(1);
        if (n == 1) return REG_AT(8);
        if (n == 2) return REG_AT(2);
        break;
    case 0x20f:
        if (n == 0) return REG_AT(8);
        if (n == 1) return RegGetSubReg(REG_AT(1), BitsOf(t->src->next), 0);
        if (n == 2) return REG_AT(2);
        break;
    case 0x21c:
        if (n == 0) return REG_AT(1);
        if (n == 1) return REG_AT(8);
        break;
    case 0x220:
        if (n == 0) return REG_AT(1);
        if (n == 1) return REG_AT(18);
        break;
    case 0x221:
        if (n == 0) return REG_AT(17);
        break;
    case 0x223: case 0x224: case 0x225:
        if (n == 0) return REG_AT(1);
        break;
    case 0x289: case 0x28b:
        if (n == 2) return REG_AT(50);
        break;
    case 0x29c:
        if (n == 0) return REG_AT(8);
        if (n == 1) return RegGetSubReg(REG_AT(1), BitsOf(t->src->next), 0);
        break;
    case 0x2b0: case 0x2cc:
        if (n == 0) return REG_AT(18);
        if (n == 1) return REG_AT(17);
        if (n == 2) return REG_AT(19);
        break;
    case 0x2b1:
        if (n == 0) return REG_AT(18);
        if (n == 1) return REG_AT(1);
        if (n == 2) return REG_AT(3);
        break;
    case 0x2c5: case 0x2c8:
        if (n == 1) return REG_AT(17);
        if (n == 2) return REG_AT(19);
        break;
    case 0x2c6: case 0x2c7: case 0x2c9: case 0x2ca:
        if (n == 0) return REG_AT(17);
        if (n == 1) return REG_AT(19);
        break;
    case 0x4e1:
        if (n == 1) return RegGetSubReg(REG_AT(3), BitsOf(t), 0);
        break;
    }
    return 0;
}
