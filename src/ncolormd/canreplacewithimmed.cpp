// Whether a use of a candidate in an instruction may be replaced by the constant the candidate is known to hold:
// refuses special instructions and operands that have to stay in a register.
#include "tuple.h"
#include "sym.h"

extern const __int64 Opcode_dope[];

// The base type, read in place: with a profile the member function of the class would be called.
static __forceinline unsigned BaseTypeOf(const TupleType &type)
{
    return (type.bits >> 12) & 0x1f;
}

static __forceinline bool IsCandidate(Tuple *leaf, tagSYM *candidate)
{
    return leaf->kind == KIND_REG && leaf->sym->root == candidate;
}

// The refused opcodes are three lists: the original tests 0x11 and 0x15, and 0x162 and 0x163, one after the other,
// which the compiler does only for neighbouring cases with bodies of their own.
// @ 0x100caee0 forced speed off; counts entry=35386 fill L2#1=0/1 L2#2=1/0 L4#1=35386/8000 L6#1=35386/8000 v@1=1:100,2:100,5:100,6:100,12:5000,19:5000,20:111,52:2600,112:100,129:100,139:19140,185:246,223:524,224:726,227:100 bi@45.0=0:0:0 L38#1=1/0 L48#1=1/0 L51#1=1/2 L52#2=1/0 L58#1=1/6
int __fastcall NColCanReplaceCandWithImmed(Tuple *t, tagSYM *candidate)
{
    if (!t->opcode || (unsigned)t->opcode >= 0x4f5)
        return 0;
    if (BaseTypeOf(t->type) == 5)
        return 0;
    if (t->kind == 0xe)
        return 0;

    switch ((unsigned)t->opcode) {
    case 0x8: case 0x9: case 0xf: case 0x10: case 0x11:
        return 0;
    case 0x12: case 0x13: case 0x14: case 0x15: case 0x22: case 0x23: case 0x24: case 0x25: case 0x26:
    case 0x27: case 0x28: case 0x29: case 0x2a: case 0x2b: case 0x2c: case 0x2d: case 0x2e: case 0x2f:
    case 0x30: case 0x31: case 0x54: case 0x56: case 0x5a: case 0x5b: case 0x5c: case 0x5d: case 0x5e:
    case 0x5f: case 0x60: case 0x61: case 0x62: case 0x63: case 0x64: case 0x65: case 0x66: case 0x67:
    case 0x68: case 0x69: case 0x6a: case 0x6b: case 0x6c: case 0x6d: case 0x6e: case 0x6f: case 0x76:
    case 0xee: case 0xef: case 0xf0: case 0xf1: case 0xf3: case 0xf4: case 0xf5: case 0xf6: case 0x10d:
    case 0x110: case 0x111: case 0x112: case 0x113: case 0x121: case 0x122: case 0x126: case 0x12c: case 0x13a:
    case 0x13c: case 0x13d: case 0x13e: case 0x13f: case 0x145: case 0x148: case 0x14d: case 0x151: case 0x154:
    case 0x156: case 0x157: case 0x158: case 0x159: case 0x15b: case 0x15c: case 0x15d: case 0x15e: case 0x15f:
    case 0x160: case 0x161: case 0x162:
        return 0;
    case 0x163: case 0x168: case 0x1c8: case 0x220: case 0x221: case 0x223: case 0x224: case 0x225: case 0x226:
    case 0x227: case 0x228: case 0x229: case 0x22d: case 0x22e: case 0x22f: case 0x230: case 0x254: case 0x255:
    case 0x256: case 0x2b2: case 0x2bd: case 0x2be: case 0x2bf: case 0x2c0: case 0x2c1: case 0x2cd: case 0x2ce:
    case 0x2e6: case 0x2e7: case 0x2ed: case 0x2ee: case 0x2ef: case 0x2f0: case 0x2ff: case 0x300: case 0x30d:
    case 0x30e: case 0x30f: case 0x315: case 0x316: case 0x317: case 0x31a: case 0x31b: case 0x31c: case 0x31d:
    case 0x326: case 0x327: case 0x328: case 0x329: case 0x32a: case 0x32b: case 0x33c: case 0x33e: case 0x33f:
    case 0x340: case 0x341: case 0x342: case 0x343: case 0x370: case 0x371: case 0x373: case 0x381: case 0x382:
    case 0x383: case 0x384: case 0x415: case 0x416: case 0x46f: case 0x470: case 0x472: case 0x473: case 0x474:
    case 0x475: case 0x476: case 0x477: case 0x478: case 0x479: case 0x47a: case 0x47b: case 0x47d: case 0x47e:
    case 0x47f: case 0x480: case 0x481: case 0x482: case 0x483: case 0x484: case 0x485: case 0x4c2: case 0x4c3:
    case 0x4cb: case 0x4cc: case 0x4ce: case 0x4cf: case 0x4d0: case 0x4d1: case 0x4d2: case 0x4e1: case 0x4ea:
    case 0x4eb: case 0x4ed: case 0x4ee: case 0x4ef:
        return 0;
    case 0x32:
    case 0x2a4:
        if (IsCandidate(t->src, candidate))
            return 0;
        break;
    case 0x289:
    case 0x28b:
        if (IsCandidate(t->src->next, candidate))
            return 0;
        break;
    }

    if (Opcode_dope[t->opcode] & 0x100000000LL)
        return 0;

    for (Tuple *s = t->src; s; s = s->next) {
        if (IsCandidate(s, candidate) && (s->operandFlags & 0x80))
            return 0;
    }
    return 1;
}
