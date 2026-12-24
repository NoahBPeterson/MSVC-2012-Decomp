// build: ltcg
// What the assertions that reach a point say about a condition.
class Tuple;
struct tagSYM;

class TupleType {
public:
    unsigned bits;                  // 0..11: size, 12..16: base type
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    unsigned __int64 bits;          // +4
    tagSBV *next;                   // +0xc
};
#pragma pack(pop)
struct tagBV {
    tagSBV *head;
};
class Tuple {
public:
    char pad_0[4];
    Tuple *next;                    // +4
    char pad_8[4];
    unsigned char kind;             // +0xc
    char pad_d[0x17];
    tagSYM *sym;                    // +0x24
    __int64 value;                  // +0x28
};
struct tagHSH {
    char pad_0[4];
    unsigned long opcode;           // +4
    TupleType type;                 // +8
    Tuple *srcs;                    // +0xc
};
struct tagSYM {
    char pad_0[0x1c];
    tagHSH *hsh;                    // +0x1c
    unsigned long id;               // +0x20
    char pad_24[4];
    unsigned offset;                // +0x28
};
struct tagHASHENTRY {
    char pad_0[0x10];
    tagSYM *sym;                    // +0x10
};

// The compiler's state in the thread's block.
struct ThreadState {
    char pad_0[0xe2ac];
    Tuple *sources[0x200];          // +0xe2ac: the source operands of the key being made
};
__declspec(thread) struct {
    char field_0[8];
    ThreadState state;
} tls_0;

extern const unsigned __int64 BIT_masks[];

extern const unsigned long g_100168f4[], g_10016904[], g_10016914[], g_1001691c[], g_1001692c[], g_10016934[];

// These two are matched in hash.cpp. They stand here because the function below counts on the registers that they
// leave alone.
__declspec(noinline) const unsigned long *HshGetTrueAssertionOpcodeTable(unsigned long opcode)
{
    switch (opcode) {
        case 0x543: return g_100168f4;
        case 0x542: return g_1001692c;
        case 0x541: return g_10016914;
        case 0x540: return g_1001691c;
        case 0x53f: return g_10016934;
        default: return g_10016904;
    }
}
__declspec(noinline) const unsigned long *HshGetFalseAssertionOpcodeTable(unsigned long opcode)
{
    switch (opcode) {
        case 0x543: return g_1001692c;
        case 0x542: return g_100168f4;
        case 0x541: return g_10016904;
        case 0x540: return g_10016934;
        case 0x53f: return g_1001691c;
        default: return g_10016914;
    }
}
void __cdecl HshMakeSrcList(unsigned count, ...);
tagHASHENTRY *HshFindEntry(unsigned hash, unsigned long opcode, TupleType type);

static __forceinline tagSBV *GetNode(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    for (tagSBV *node = bv->head; node; node = node->next)
        if (node->firstBit >= first) {
            if (node->firstBit != first)
                return 0;
            return node;
        }
    return 0;
}

unsigned char SbvTestBit(tagBV *bv, unsigned long bit);

static __forceinline unsigned char TestBit(tagBV *bv, unsigned long bit)
{
    tagSBV *node = GetNode(bv, bit);
    if (!node)
        return 0;
    return (node->bits & BIT_masks[bit & 63]) != 0;
}

// A constant of any type; its first byte takes part in the key.
union ConstantValue {
    __int64 integer;
    unsigned char bytes[8];
};

// What an operand adds to the key of its entry (HshGetLeafVal, inlined).
static __forceinline unsigned LeafValue(Tuple *t)
{
    if (!t)
        return 0;
    switch (t->kind) {
    case 1:
    case 2:
    case 3:
        return t->sym->id;
    case 4:
        return t->sym->offset;
    case 5:
    case 6:
        return t->sym->id;
    case 7: {
        ConstantValue value;
        value.integer = t->value;
        return value.bytes[0];
    }
    // Kinds 8 and 11 have no symbol: the word that is there itself, a case for each as in the original.
    case 8:
        return (unsigned)t->sym;
    case 11:
        return (unsigned)t->sym;
    default:
        __assume(0);
    }
}

// The source operands of the key are in the thread's block; the checked address keeps the test and the use two reads.
static __forceinline ThreadState *State()
{
    ThreadState *state = &tls_0.state;
    __assume(state != 0);
    return state;
}

static __forceinline unsigned Key(unsigned long opcode, TupleType type)
{
    unsigned sum = opcode + (type.bits & 0xfff);
    for (int i = 0; State()->sources[i]; ++i)
        sum += LeafValue(State()->sources[i]);
    return sum % 101;
}

static __forceinline tagSYM *FindSym(unsigned long opcode, TupleType type)
{
    unsigned hash = Key(opcode, type);
    tagHASHENTRY *entry = HshFindEntry(hash, opcode, type);
    return entry ? entry->sym : 0;
}

// Whether one of the assertions in `avail` decides the condition: 1 it is true, 2 it is false, 3 nothing is known. The
// two tables give the comparisons that follow from the condition and those that rule it out; each is looked up as an
// expression with the same operands.
// @ 0x100a3fc0 forced 0,1,2,46,3,4,5,6,7,8,9,28,29,30,10,11,12,13,45,15,16,17,18,62,19,20,21,22,23,24,25,26,27,33,34,35,36,37,38,39,40,41,42,43,44,47,48,49,63,68,31,58,59,60,67,50,51,52,54,53,55,56,73,14,69,65,66,64,70,32,57,61,71,72; speed off; frame align pad; swap 140; swap 170; counts entry=10000000 fill @19=19962 @20=9961285 L14#1=9227114/10073853 @17=9942411 @18=9339682 @51=19925 @52=9942448 L22#1=11661822/8773559 @49=9907776 @50=10492933 L22#2=8738887/34672 L35#1=1064271/26044558 L36#1=7034976/19009582 L37#1=18813301/196281 L29#1=18813301/1064271 L31#1=18775674/37627 L34#1=39656875/39656876 L39#1=79155124/158627 L30#1=20888936/18847412
int GoptDetermineCondition(tagBV *avail, tagSYM *condition)
{
    if (TestBit(avail, condition->id))
        return 1;
    tagHSH *hash = condition->hsh;
    TupleType type = hash->type;
    Tuple *a = hash->srcs;
    Tuple *b = a->next;
    const unsigned long *opcodes = HshGetTrueAssertionOpcodeTable(hash->opcode);
    unsigned long opcode;
    while ((opcode = *opcodes) != 0) {
        opcodes++;
        HshMakeSrcList(2, a, b);
        tagSYM *assertion = FindSym(opcode, type);
        if (assertion && TestBit(avail, assertion->id))
            return 1;
    }
    opcodes = HshGetFalseAssertionOpcodeTable(hash->opcode);
    while ((opcode = *opcodes) != 0) {
        opcodes++;
        HshMakeSrcList(2, a, b);
        tagSYM *assertion = FindSym(opcode, type);
        if (assertion && SbvTestBit(avail, assertion->id))
            return 2;
    }
    return 3;
}
