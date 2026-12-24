// build: ltcg /GS
// Whether a loop's test on an induction variable can overflow once it is moved to another variable.
struct tagLOOP;
struct tagBLOCK;
class Tuple;

class TupleType {
public:
    union {
        unsigned bits;
        unsigned short size : 12;
    };
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline int IsUnsigned() const { return Base() == 0x1000 ? 1 : 0; }
    __forceinline unsigned Base() const { return bits & 0x1f000; }
};

struct tagBLOCK {
    char field_0[0xac];
    tagLOOP *loop;                // 0xac
};

#pragma pack(push, 1)
struct SymDef {
    char field_0[0x28];
    tagBLOCK *block;              // 0x28
};

struct tagSYM {
    char field_0[0x37];
    SymDef *def;                  // 0x37
};
#pragma pack(pop)

class Tuple {
public:
    int field_0;
    Tuple *next;                  // 0x04
    unsigned long opcode;         // 0x08
    unsigned char kind;           // 0x0c
    unsigned char flags;          // 0x0d
    unsigned char field_e;
    unsigned char condition;      // 0x0f
    TupleType type;               // 0x10
    int field_14;
    Tuple *prev;                  // 0x18
    unsigned operandFlags;        // 0x1c
    int field_20;
    tagSYM *sym;                  // 0x24
    __int64 value;                // 0x28
    Tuple *src;                   // 0x30
    Tuple *dst;                   // 0x34
    static Tuple *FindUse(Tuple *t, Tuple **out);
};

unsigned char LoptIsInductionVariable(Tuple *t);
Tuple *LoptGetIVInitialValue(Tuple *t, tagLOOP *loop);
unsigned char LoptIsRegionConstant(Tuple *t);
Tuple *LoptCalcRegionConstantValue(Tuple *t, tagLOOP *loop);
int GoptIntCmpEval(__int64 a, __int64 b, int isUnsigned, unsigned size, unsigned char condition);

// Written out by halves: `value != -1` compares the two halves and'ed together, the original compares each.
static __forceinline bool IsMinusOne(__int64 value)
{
    return (int)value == -1 && (int)((unsigned __int64)value >> 32) == -1;
}

// @ 0x1015b100 forced 0,1,2,5,7,9,10,11,12,15,16,4,36,17,18,19,35,3,13,14~,20,21,22,23,24,25,26,30,31,32,33,34,8,6/27,28,29; frame align pad; reg _loop$GSCopy$1#1 eax
int LoptOverflowIV(Tuple *compare, Tuple *iv, Tuple *bound, tagLOOP *loop, unsigned char up, unsigned char down,
                   Tuple *step)
{
    unsigned char swapped[] = { 0, 1, 2, 4, 3, 6, 5 };
    unsigned char negated[] = { 0, 2, 1, 6, 5, 4, 3 };
    // The tables turn a condition around: for exchanged operands, and for the opposite test.
    if (up) {
        if (down)
            return 1;
    } else if (!down) {
        return 0;
    }
    unsigned char isSwapped = LoptIsInductionVariable(compare->src->next);
    Tuple *use = Tuple::FindUse(compare, 0);
    unsigned char condition = use->condition & 0x1f;
    unsigned char leaves = use->src->sym->def->block->loop != loop;
    if (isSwapped)
        condition = swapped[condition];
    if (leaves)
        condition = negated[condition];
    if (up && (condition == 6 || condition == 4))
        return 1;
    if (down && (condition == 3 || condition == 5))
        return 1;
    if (condition != 2 && condition != 1)
        return 0;
    // One local for the step and the initial value: step is copied at the entry (its $GSCopy) only when
    // a variable that takes its value is passed to a call.
    Tuple *t = step;
    if (!t || t->kind != 7)
        return 1;
    __int64 stepValue = t->value;
    t = LoptGetIVInitialValue(iv, loop);
    if (!LoptIsRegionConstant(t) || !LoptIsRegionConstant(bound))
        return 1;
    t = LoptCalcRegionConstantValue(t, loop);
    if (t->kind != 7)
        return 1;
    __int64 first = t->value;
    bound = LoptCalcRegionConstantValue(bound, loop);
    if (bound->kind != 7)
        return 1;
    __int64 last = bound->value;
    if (!IsMinusOne(stepValue) && stepValue != 1 && first % stepValue != last % stepValue)
        return 1;
    if (up && GoptIntCmpEval(first, last, compare->type.IsUnsigned(), compare->type.size, 3))
        return 0;
    if (down && GoptIntCmpEval(first, last, compare->type.IsUnsigned(), compare->type.size, 4))
        return 0;
    return 1;
}
