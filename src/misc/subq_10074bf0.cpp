// Whether a memory operand may be replaced by the register it is copied from. From misc.obj.
#include "tuple.h"

// What this function reads of a register's symbol: its number.
struct RegInfo {
    char field_0[0x20];
    unsigned number;        // 0x20
};
struct RegSymbol {
    char field_0[0xc];
    RegInfo *info;          // 0x0c
};

extern const long long Opcode_dope[];

static __forceinline unsigned RegNumber(tagSYM *sym)
{
    return ((RegSymbol *)sym)->info->number;
}

// @ 0x10074bf0 open 95% layout: with t in edi and result in ecx only the block order is left, and one test: below opcode 0x14c the original compares with 0x13e before 0x118 and 0x11a, which no order of the cases, counts or ltcg gave; switch counts and value histograms in the forced profile do not change the order in which 0x13e is tested
int __fastcall MscCanReplaceMemWithReg(Tuple *t, Tuple *use, tagSYM *reg, int isReg)
{
    if (t->opcode == 0 || (unsigned)t->opcode >= 0x4f5)
        return 1;
    int result = 1;
    switch ((unsigned)t->opcode) {
    case 0x1e: case 0xe7: case 0xe8: case 0xe9: case 0xea: case 0x10d: case 0x10e: case 0x118: case 0x11a:
    case 0x145: case 0x146: case 0x148: case 0x149: case 0x14c: case 0x14d: case 0x14e: case 0x14f: case 0x150:
    case 0x1d7: case 0x1d8: case 0x1d9: case 0x1da: case 0x1db: case 0x1dc: case 0x226: case 0x227: case 0x228:
    case 0x229: case 0x22f: case 0x230: case 0x249: case 0x287: case 0x28e: case 0x2c2: case 0x2c3: case 0x2c5:
    case 0x2c6: case 0x2c7: case 0x2c8: case 0x2c9: case 0x2ca: case 0x2ea: case 0x2eb: case 0x2ec: case 0x317:
    case 0x31a: case 0x31b: case 0x31c: case 0x31d: case 0x32d: case 0x32e: case 0x32f: case 0x330: case 0x332:
    case 0x333: case 0x334: case 0x335: case 0x338: case 0x339: case 0x33a: case 0x33b: case 0x33f: case 0x343:
    case 0x3db: case 0x4c5: case 0x4c6: case 0x4c7: case 0x4c8: case 0x4c9: case 0x4cf: case 0x4d0: case 0x4d1:
    case 0x4d2: case 0x4e8: case 0x4ef:
        return 0;
    case 0x66: case 0x67: case 0x13e: case 0x1b2: case 0x1c8: case 0x247: case 0x250: case 0x251: case 0x252:
    case 0x254: case 0x255: case 0x256: case 0x2ff: case 0x300: case 0x310: case 0x328: case 0x375: case 0x376:
    case 0x377: case 0x379: case 0x381: case 0x382: case 0x383: case 0x384: case 0x415: case 0x416:
        if (isReg) {
            if (!reg || RegNumber(reg) < 1 || RegNumber(reg) > 0x10)
                return 0;
        }
        break;
    case 0x64: case 0x69: case 0x6e: case 0x6f: case 0x2fd: case 0x302: case 0x307: case 0x308:
        if (isReg) {
            if (!reg)
                return 0;
            unsigned number = RegNumber(reg);
            if (!(number >= 0x70 && number <= 0x7f) && !(number >= 0x90 && number <= 0x15f))
                return 0;
        }
        break;
    }
    if (isReg && (Opcode_dope[t->opcode] & 0x40)) {
        unsigned op = t->opcode;
        switch (op) {
        case 0x22: case 0x23: case 0x24: case 0x25: case 0x26: case 0x27: case 0x28: case 0x29: case 0x2a: case 0x2b:
        case 0x2c: case 0x2d: case 0x2e: case 0x2f: case 0x30: case 0x31:
            return use != t->src->next->next;
        case 0x126:
            if (use == t->src || use == t->src->next)
                result = 0;
            return result;
        default:
            // 0x2b2 and 0x2b3 are handled as 0x126; as cases of the switch they become one range test
            if (op <= 0x2b1)
                return use != t->src;
            if (op > 0x2b3)
                return use != t->src;
            if (use == t->src || use == t->src->next)
                result = 0;
            return result;
        }
    }
    return result;
}
