// build: ltcg
// Whether two leafs have the same value: the same definition, or definitions of the same value (ssa_alias.obj).
struct tagSYM {
    unsigned char field_0[8];
    unsigned char kind;             // 0x08: 1 a machine register
    unsigned char field_9[0x20 - 9];
    unsigned number;                // 0x20: its attribute in RegAttrib
};

class Tuple {
public:
    unsigned char field_0[8];
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    unsigned char field_d[7];
    union {
        struct { unsigned tag : 2; unsigned valueNumber : 30; };
        Tuple *instruction;        // 0x14: a pointer when both tag bits are clear
    };
    Tuple *udLink;                  // 0x18
    unsigned char field_1c[0x28 - 0x1c];
    tagSYM *reg;                    // 0x28
    unsigned char field_2c[4];
    Tuple *src;                     // 0x30

    static int CmpLeafs(Tuple *a, Tuple *b);
};

extern const unsigned long RegAttrib[];

// The bodies of the callees are here (they match in ssa_t152.cpp and peepholes.cpp) because the original knows that
// they leave edx alone.
__declspec(noinline) Tuple *SsaDeriveInstrDef(Tuple *t)
{
    return t->tag ? t : t->instruction;
}

__declspec(noinline) Tuple *SsaRipThroughLoad(Tuple *t)
{
    Tuple *address = t->src;
    return address->valueNumber ? address : address->udLink;
}

__declspec(noinline) Tuple *SsaDeriveLvalDef(Tuple *t)
{
    Tuple *p = t->udLink;
    if (!p || p->opcode != 0x529) {
        if (p->valueNumber) {
            if (p->opcode == 0x512)
                return SsaRipThroughLoad(p);
            return SsaDeriveInstrDef(p);
        }
    }
    return t;
}

// A leaf that can have a definition: not a machine register that has none.
static __forceinline int CanHaveDefinition(Tuple *t)
{
    // volatile: the original reads the kinds again when it compares them.
    unsigned char kind = *(volatile unsigned char *)&t->kind;
    if (!((1 << kind) & 0x66))
        return 0;
    if (kind == 1 && t->reg && t->reg->kind == 1 && (RegAttrib[t->reg->number] & 4))
        return 0;
    return 1;
}

// A constant can have the value number of a variable.
static __forceinline int KindsAgree(unsigned char a, unsigned char b)
{
    return a == b || b == 7 || a == 7;
}

// @ 0x1017c150 forced 0,1,5,6,10,12,13,14,15,21,22,23,26,34,11,37,36,35,27,28,16,17,20,29,30,33,18,19,31,32/2,3,4,7,8,9,24,25; reg _a$1 edi; frame align pad-callee; cwidth _defA$1 8; reg s486 dh
int SsaCmpOpLeafs(Tuple *a, Tuple *b)
{
    if (!CanHaveDefinition(a) || !CanHaveDefinition(b))
        return Tuple::CmpLeafs(a, b) == 0;
    Tuple *defB = b->udLink;
    if (defB == a)
        return 1;
    Tuple *defA = a->udLink;
    if (defA == b)
        return 1;
    int same = 1;
    if (!defA || !defB) {
        unsigned numberA = a->valueNumber;
        if (!numberA)
            return 0;
        unsigned numberB = b->valueNumber;
        if (!numberB)
            return 0;
        if (!KindsAgree(a->kind, b->kind) || numberA != numberB)
            same = 0;
        return same;
    }
    if (defA->tag == 1 && defB->tag == 1) {
        if (!KindsAgree(defA->kind, defB->kind) || defB->valueNumber != defA->valueNumber)
            same = 0;
        return same;
    }
    if (defA->tag == 2 && defB->tag == 2) {
        Tuple *valueA = SsaDeriveLvalDef(defA);
        Tuple *valueB = SsaDeriveLvalDef(defB);
        unsigned numberA = valueA->valueNumber;
        unsigned numberB = valueB->valueNumber;
        unsigned char kindA = valueA->kind;
        unsigned char kindB = valueB->kind;
        if (!KindsAgree(kindA, kindB) || numberA != numberB)
            same = 0;
        return same;
    }
    return 0;
}
