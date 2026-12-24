// Whether a register candidate of one instruction may be replaced by its place in memory: no operand may refuse it, the
// instruction needs an encoding with memory there, and at most one operand of an instruction can be in memory.
// build: ltcg
#include "tuple.h"

struct tagSYM {
    char field_0[12];
    tagSYM *base; // the symbol whose storage this one shares
    char field_10[0x14];
    int size;
    int offset;
};
extern const TupleType g_103e7370, g_103e736c, g_103e7368;
extern const __int64 Opcode_dope[];
extern const char Opcode_oprnum[];

// The base type and the size, read in place: with a profile the member functions of the class would be called.
static __forceinline unsigned BaseTypeOf(const TupleType &type)
{
    return (type.bits >> 12) & 0x1f;
}

static __forceinline unsigned short SizeOf(const TupleType &type)
{
    return (unsigned short)type.bits & 0xfff;
}

// The value of an integer constant (kind 7).
static __forceinline const __int64 &ValueOf(Tuple *constant)
{
    return *(const __int64 *)&constant->field_28;
}

// Tests that stand in several places. They are macros because the profile has numbers of its own for each place.
// Kind 2 is a direct reference. Kinds 5 and 6 are operands with an address.
#define IS_MEMORY(op) ((op)->kind == 2 || ((1u << (op)->kind) & 0x60))
#define IS_CANDIDATE(op) ((op)->kind == KIND_REG && (op)->sym->base == candidate)
#define IS_INTEGER(op) ((1u << BaseTypeOf((op)->type)) & 0x1e)
// A vector of at most 16 bytes.
#define IS_VECTOR_TYPE(type)                                                                                          \
    (TupleType::EquivType(type, g_103e7370) || TupleType::EquivType(type, g_103e736c) ||                              \
     TupleType::EquivType(type, g_103e7368) || (BaseTypeOf(type) == 12 && SizeOf(type) <= 16) ||                      \
     (BaseTypeOf(type) == 13 && SizeOf(type) <= 16) || (BaseTypeOf(type) == 14 && SizeOf(type) <= 16))
// One of two neighbouring operands may be in memory when the other one is a register.
#define CAN_PAIR(first, op)                                                                                            \
    ((op == (first) && (first)->next->kind == KIND_REG) || (op == (first)->next && (first)->kind == KIND_REG))

// Two callees with bodies, for the link. FindSrcSym (its own file is src/tuple/findsrcsym.cpp) leaves edx alone, and the
// original keeps `candidate` there over the call. For EquivType the original knew that it writes no memory, but not that
// ecx survives: this stand-in says the same as src/fgopt/equivtype.cpp in a way that uses ecx.
__declspec(noinline) Tuple *Tuple::FindSrcSym(Tuple *t, tagSYM *sym)
{
    Tuple *leaf;
    for (leaf = t->src; leaf; leaf = leaf->next)
        if ((1 << leaf->kind) & 6) {
            tagSYM *s = leaf->sym;
            if (s == sym || (s->base == sym->base &&
                             (s->offset < sym->size + sym->offset && sym->offset < s->size + s->offset)))
                break;
        }
    return leaf;
}

__declspec(noinline) bool TupleType::EquivType(const TupleType &a, const TupleType &b)
{
    unsigned different = a.bits ^ b.bits;
    return ((different & 0xfff) | (different >> 12)) == 0;
}

// The bit of the operand's kind when the set has it, else 0. (`return mask` alone tests without the `and`.)
static __forceinline unsigned KindMask(Tuple *op, unsigned set)
{
    unsigned mask = (1u << op->kind) & set;
    return mask ? mask : 0;
}

// @ 0x100cb900 forced speed off; counts entry=121303 fill L5#1=50044/39014 L17#1=0/32245 L17#2=0/32245 L17#3=32245/0 L11#1=0/49126 L11#2=11791/37335 L12#6=1758/0 L12#8=1758/0 L12#10=1758/0 L189#3=15917/0 L139#3=18917/0 L144#1=5457/56540 L213#2=6605/2172 L206#1=40000/20000 L205#1=3000/62354 L4#1=5000/89058 L7#1=49126/12000 L8#1=2000/10000 L19#1=4900/100 L134#2=90/0 L144#2=39920/80 L141#1=39900/100 L209#1=2003/38000 L127#1=5000/20000 L11#3=35577/150 L212#1=2000/1000 L19#3=10/40 v@1=2:800,13:8000,22:600,26:100,28:70,36:400,40:60,106:25000,170:100,172:90,216:40000,228:200,484:50,726:100; cse L144#6 off; cse L144#14 off; cse L193#6 off; prio t713 first; prio t699 32; reg t705 ecx; reg t449 edx
int NColMdCanReplaceCandWithMem(Tuple *t, tagSYM *candidate)
{
    Tuple *op = Tuple::FindSrcSym(t, candidate);
    Tuple *other; // the destination beside another operand; not set when the operand is the destination itself
    if (op) {
        if (op->operandFlags & 0x80)
            return 0;
        for (Tuple *s = op->next; s; s = s->next)
            if (IS_CANDIDATE(s))
                return 0;
        other = t->dst;
        if (other && IS_CANDIDATE(other)) {
            if (op != t->src || !(Opcode_dope[t->opcode] & 0x40) || IS_VECTOR_TYPE(op->type))
                return 0;
        }
    } else {
        op = t->dst;
        if (!op || !IS_CANDIDATE(op))
            return 0;
        if (BaseTypeOf(op->type) == 5 && t->opcode != 0x154 && t->opcode != 0x159)
            return 0;
    }

    // Each family either answers directly or restricts one operand and then falls back to the shared encoding checks
    // below. (The order of the last three families decides where the compiler puts the code that never ran.)
    switch (t->opcode) {
    case 0x4: case 0x5: case 0x6: case 0x7: case 0x8: case 0x9:
    case 0xb: case 0xc: case 0xd: case 0xe: case 0x33: case 0x34:
    case 0x35: case 0x36: case 0x37: case 0x38: case 0x39: case 0x3a:
    case 0x3b: case 0x3c: case 0x3d: case 0x3e: case 0x3f: case 0x40:
    case 0x41: case 0x42: case 0x43: case 0x44: case 0x45: case 0x46:
    case 0x47: case 0x48: case 0x49: case 0x4a: case 0x4b: case 0x4c:
    case 0x4d: case 0x4e: case 0x50: case 0x51: case 0x52: case 0x53:
    case 0x77: case 0x78: case 0x79: case 0x7a: case 0xee: case 0xef:
    case 0xf0: case 0xf1: case 0x131: case 0x132: case 0x133: case 0x134:
    case 0x136: case 0x137: case 0x138: case 0x139: case 0x164: case 0x165:
    case 0x166: case 0x167: case 0x16e: case 0x16f: case 0x19b: case 0x19c:
    case 0x19d: case 0x19e: case 0x19f: case 0x1a0: case 0x1a1: case 0x1a2:
    case 0x1a3: case 0x1a4: case 0x1a5: case 0x1a6: case 0x1a7: case 0x1a9:
    case 0x1aa: case 0x1ab: case 0x1ac: case 0x1ad: case 0x1ae: case 0x1af:
    case 0x1b0: case 0x1b1: case 0x1b3: case 0x1b4: case 0x1b5: case 0x1b6:
    case 0x1b7: case 0x1b8: case 0x1ba: case 0x1bb: case 0x1bc: case 0x1bd:
    case 0x1be: case 0x1bf: case 0x1c0: case 0x1c1: case 0x1c2: case 0x1c3:
    case 0x1c4: case 0x1c5: case 0x1c6: case 0x1c7: case 0x1c8: case 0x1c9:
    case 0x1ca: case 0x1cb: case 0x1cc: case 0x1cd: case 0x1cf: case 0x1d0:
    case 0x1d1: case 0x1d2: case 0x1d3: case 0x1dd: case 0x1e2: case 0x1e4:
    case 0x1e5: case 0x1e6: case 0x1e7: case 0x1e8: case 0x1ea: case 0x1eb:
    case 0x1ec: case 0x1ed: case 0x1ee: case 0x1ef: case 0x1f0: case 0x1f1:
    case 0x1f2: case 0x1f3: case 0x1f5: case 0x1f6: case 0x1f7: case 0x1f8:
    case 0x1f9: case 0x1fa: case 0x1fb: case 0x1fc: case 0x22e: case 0x28c:
    case 0x28d: case 0x29f: case 0x2a0: case 0x2a1: case 0x2a2: case 0x2a8:
    case 0x2a9: case 0x2aa: case 0x2ab: case 0x2b6: case 0x2b7: case 0x2b8:
    case 0x2b9: case 0x2ba: case 0x2bb: case 0x2f1: case 0x2f2: case 0x368:
    case 0x369: case 0x36e: case 0x36f: case 0x3c3: case 0x3e0: case 0x3e1:
    case 0x3e2: case 0x3e3: case 0x432: case 0x433: case 0x434: case 0x435:
    case 0x436: case 0x437: case 0x438: case 0x439: case 0x43c: case 0x43d:
    case 0x43e: case 0x43f: case 0x440: case 0x441: case 0x442: case 0x443:
    case 0x444: case 0x445: case 0x446: case 0x447: case 0x45a: case 0x45b:
    case 0x46d: case 0x46e: case 0x477:
        return op == t->src->next;

    case 0xf: case 0x10: case 0x5a: case 0x5b: case 0x5c: case 0x5d:
    case 0x5e: case 0x5f: case 0x60: case 0x61: case 0x62: case 0x63:
    case 0x64: case 0x65: case 0x66: case 0x67: case 0x68: case 0x69:
    case 0x6a: case 0x6b: case 0x6c: case 0x6d: case 0x6e: case 0x6f:
    case 0xf6: case 0x10d: case 0x13f: case 0x156: case 0x157: case 0x15b:
    case 0x15c: case 0x15d: case 0x160: case 0x161: case 0x162: case 0x1d6:
    case 0x1de: case 0x1df: case 0x1e0: case 0x1e1: case 0x1f4: case 0x1ff:
    case 0x201: case 0x202: case 0x218: case 0x219: case 0x231: case 0x232:
    case 0x233: case 0x234: case 0x235: case 0x236: case 0x237: case 0x238:
    case 0x239: case 0x23a: case 0x23b: case 0x23c: case 0x23d: case 0x23e:
    case 0x23f: case 0x240: case 0x241: case 0x242: case 0x243: case 0x244:
    case 0x245: case 0x246: case 0x24a: case 0x24b: case 0x24c: case 0x24d:
    case 0x24e: case 0x24f: case 0x253: case 0x254: case 0x255: case 0x256:
    case 0x257: case 0x258: case 0x259: case 0x25a: case 0x25b: case 0x25c:
    case 0x25d: case 0x25e: case 0x25f: case 0x260: case 0x261: case 0x262:
    case 0x263: case 0x264: case 0x265: case 0x266: case 0x267: case 0x268:
    case 0x269: case 0x26a: case 0x26b: case 0x26c: case 0x26e: case 0x26f:
    case 0x270: case 0x271: case 0x294: case 0x295: case 0x296: case 0x297:
    case 0x2c1: case 0x2cd: case 0x2ce: case 0x2d5: case 0x317:
        if (op == t->dst || (other && IS_CANDIDATE(other)))
            return 0;
        return 1;

    case 0x11: case 0x10a: case 0x10b: case 0x10c: case 0x110: case 0x111:
    case 0x112: case 0x113: case 0x114: case 0x12f: case 0x130: case 0x13a:
    case 0x13c: case 0x13d: case 0x140: case 0x144: case 0x145: case 0x146:
    case 0x147: case 0x148: case 0x149: case 0x14a: case 0x14b: case 0x152:
    case 0x155: case 0x158: case 0x15a: case 0x168: case 0x1b2: case 0x1ce:
    case 0x1e3: case 0x1e9: case 0x220: case 0x221: case 0x223: case 0x224:
    case 0x225: case 0x22f: case 0x230: case 0x248: case 0x250: case 0x251:
    case 0x252: case 0x2bd: case 0x2be: case 0x2bf: case 0x2c0: case 0x310:
    case 0x316: case 0x318: case 0x319: case 0x31a: case 0x31b: case 0x31c:
    case 0x31d: case 0x326: case 0x327: case 0x32a: case 0x32c: case 0x32d:
    case 0x32e: case 0x32f: case 0x330: case 0x331: case 0x332: case 0x333:
    case 0x334: case 0x335: case 0x336: case 0x337: case 0x338: case 0x339:
    case 0x33a: case 0x33b: case 0x33f: case 0x343: case 0x375: case 0x376:
    case 0x377: case 0x378: case 0x379: case 0x381: case 0x382: case 0x383:
    case 0x384: case 0x393: case 0x394: case 0x396: case 0x39a: case 0x39c:
    case 0x3b2: case 0x3b8: case 0x3db: case 0x46b: case 0x46c: case 0x46f:
    case 0x470: case 0x471: case 0x472: case 0x473: case 0x4cf: case 0x4d0:
    case 0x4d1: case 0x4d2: case 0x4f2: case 0x51b: case 0x550: case 0x577:
    case 0x58f:
        return 0;

    case 0x12: case 0x13: case 0x14: case 0x15:
        if (t->src->next->kind != 7)
            return 0;
        // Fall through: the second source cannot be replaced.
    case 0x16: case 0x17: case 0x289: case 0x28b: case 0x2a4:
        if (op == t->src->next || IS_MEMORY(t->src->next))
            return 0;
        return 1;

    case 0x18: case 0x371: case 0x373: case 0x3ab: case 0x3ac: case 0x3ad:
    case 0x3cf: case 0x3d0: case 0x448: case 0x449: case 0x44a: case 0x44b:
    case 0x458: case 0x459: case 0x45c: case 0x45d: case 0x45e: case 0x45f:
    case 0x460: case 0x461: case 0x462: case 0x463: case 0x464: case 0x465:
    case 0x466: case 0x467: case 0x468: case 0x469: case 0x46a: case 0x474:
    case 0x476: case 0x478: case 0x479: case 0x47a: case 0x47b: case 0x47c:
    case 0x47d: case 0x47e: case 0x47f: case 0x480: case 0x481: case 0x482:
    case 0x483: case 0x484: case 0x485: case 0x4e4: case 0x4e5: case 0x4e6:
    case 0x4e7:
        return op == t->src;

    case 0x57: case 0x58: case 0x26d: case 0x272: case 0x273: case 0x274:
    case 0x275: case 0x2a5: case 0x2a6:
        if (op == t->src)
            return 0;
        break;

    case 0xf4:
        return 1;
    case 0xf5:
        if (op == t->dst || op == t->src)
            return 0;
        return 1;

    case 0x13b:
        if (op == t->src && IS_CANDIDATE(t->dst))
            return 0;
        if (KindMask(t->src, 0x18))
            return 0;
        if (SizeOf(t->type) == 8 && t->src->kind == 7 &&
            (ValueOf(t->src) > 0x7fffffff || ValueOf(t->src) < -0x80000000LL))
            return 0;
        break;

    case 0x13e: case 0x151: case 0x328: case 0x33c:
        if (op == t->src && IS_INTEGER(t->dst) && t->dst->kind == KIND_REG)
            return 0;
        if (op == t->dst) {
            if (IS_INTEGER(t->src) && t->src->kind == KIND_REG)
                return 0;
            if (SizeOf(t->type) > 8)
                return 0;
        }
        break;

    case 0x142: case 0x143:
        if (op == t->src && IS_CANDIDATE(t->dst))
            return 0;
        break;
    case 0x22d: case 0x247: case 0x30f: case 0x4c2:
        return op == t->dst;
    case 0x32b: case 0x33e: case 0x342: case 0x344: case 0x345:
        break;

    case 0x475:
        if (op != t->dst || SizeOf(t->src->type) != 32)
            return 0;
        return 1;

    case 0x44c: case 0x44d: case 0x44e: case 0x44f: case 0x450: case 0x451:
    case 0x452: case 0x453: case 0x454: case 0x455: case 0x456: case 0x457:
        if (!CAN_PAIR(t->src, op))
            return 0;
        return 1;
    case 0x41c: case 0x41d: case 0x41e: case 0x41f: case 0x420: case 0x421:
    case 0x422: case 0x423: case 0x424: case 0x425: case 0x426: case 0x427:
    case 0x428: case 0x429: case 0x42a: case 0x42b: case 0x42c: case 0x42d:
    case 0x42e: case 0x42f: case 0x430: case 0x431: case 0x43a: case 0x43b:
        if (!CAN_PAIR(t->src->next, op))
            return 0;
        return 1;
    default:
        // These opcodes use the operand count and the high descriptor word
        // to identify the one eligible source.
        if ((unsigned)t->opcode > 0 && (unsigned)t->opcode < 0x4f5 &&
            (Opcode_dope[t->opcode] & 0x4000000)) {
            if (Opcode_oprnum[t->opcode] == 2) {
                if (op != t->src)
                    return 0;
            } else if (Opcode_dope[t->opcode] & 0x8000000000LL) {
                if (op != t->src->next->next)
                    return 0;
            } else if (op != t->src->next) {
                return 0;
            }
            return 1;
        }
        break;
    }

    // For the remaining encodings a different operand cannot already be memory.
    if (Opcode_dope[t->opcode] & 0x800) {
        if (op == t->dst) {
            if (IS_MEMORY(t->src))
                return 0;
        } else if (IS_MEMORY(t->dst) || op == t->src->next) {
            return 0;
        }
    } else if (op == t->src->next) {
        if (IS_MEMORY(t->src))
            return 0;
    } else if (t->src->next && IS_MEMORY(t->src->next)) {
        return 0;
    } else {
        return 1; // not left to the last line: the compiler then merges the three tests of a memory operand otherwise
    }
    return 1;
}
