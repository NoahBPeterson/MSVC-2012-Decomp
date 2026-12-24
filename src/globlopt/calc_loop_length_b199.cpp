// build: ltcg
// How often a counted loop runs, as a tuple (globlopt.obj): the count is built on the calculation list from the
// loop's initial value, limit and step, folded there, and checked against overflow.

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct tagLOOP;
struct tagSYM;
enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };
enum TyBaseType { TY_INT = 1 };
enum TyFEAlign { TY_ALIGN_DEFAULT = 0 };

class TupleType {
public:
    union {
        unsigned bits;                          // bits 0..11: the size, bits 12..16: the base type
        struct { unsigned size : 12; };
    };
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline TupleType(TyBaseType base, unsigned short bytes) { Init(base, bytes, TY_ALIGN_DEFAULT); }
    unsigned Base() const { return bits & 0x1f000; }
    __int64 MaxInt() const;
    __int64 MinInt() const;
private:
    void Init(TyBaseType base, unsigned short bytes, TyFEAlign align);
};

enum { KIND_REG = 2, KIND_ADDRESS = 3, KIND_INT = 7 };
enum { OP_ASSIGN = 0x510 };

class Tuple {
public:
    void *vtable;
    Tuple *next;                                // 0x04
    int opcode;                                 // 0x08
    unsigned char kind;                         // 0x0c
    unsigned char flags_0 : 7;                  // 0x0d
    unsigned char isSigned : 1;
    unsigned char field_e;
    unsigned char condition : 5;                // 0x0f
    unsigned char field_f_5 : 3;
    TupleType type;                             // 0x10
    int field_14;
    Tuple *prev;                                // 0x18
    int field_1c, field_20;
    tagSYM *sym;                                // 0x24
    union {
        __int64 value;                          // 0x28
        struct { int field_28, field_2c; };
    };
    Tuple *src;                                 // 0x30
    Tuple *dst;                                 // 0x34

    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static void Free(Tuple *t);
    static void Remove(Tuple *t, int);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static __int64 FixIval(__int64 value, TupleType type);
    static Tuple *ChangeLeafType(Tuple *leaf, TupleType type);
};

struct tagSYM {
    char field_0[0xc];
    tagSYM *root;                               // 0x0c
    char field_10[0x18];
    int offset;                                 // 0x28
};

// The start of the thread's block.
struct ThreadBlock {
    char field_0[0xdde4];
    Tuple *calcBegin;                           // 0xdde4: the block tuples around the calculation list
    Tuple *calcEnd;                             // 0xdde8
};
__declspec(thread) ThreadBlock tls_0;

extern const unsigned char TupCCReverse[];

TupleType type_aryth(TupleType a, TupleType b);
void LoptCalcClear();
Tuple *LoptFoldCmp(Tuple *a, Tuple *b, unsigned char condition);
Tuple *LoptCountCalculator(Tuple *init, Tuple *limit, Tuple *step, Tuple *adjust, TupleType type,
                           unsigned char exact, unsigned char postTest, unsigned char constant,
                           unsigned char isUnsigned);
Tuple *LoptCountLimitCalculator(Tuple *init, Tuple *step, Tuple *count, TupleType type, unsigned char exact,
                                unsigned char postTest, unsigned char constant, unsigned char swapped);
void GoptRehashLexicalHelper(Tuple *t, unsigned char, unsigned char, unsigned char, unsigned char);

// These stand here for the whole-program link: it drops the arguments that Init and Remove do not read, sees that
// FixIval writes no memory, so that `after` below is the value read for the sum, and that
// MinInt and MaxInt (src/tupleType/maxint.cpp) do not keep the address they get, so that the slot can be used again.
__declspec(noinline) __int64 Tuple::FixIval(__int64 value, TupleType type)
{
    unsigned shift = (8 - (type.bits & 0xfff)) * 8;
    unsigned base = (type.bits >> 12) & 31;
    if (base == 2 || base == 4)
        value &= ~0ui64 >> shift;
    else
        value = (value << shift) >> shift;
    return value;
}
__declspec(noinline) __int64 TupleType::MinInt() const
{
    if ((bits & 0x1f000) == 0x1000)
        return Tuple::FixIval((__int64)1 << ((bits & 0xfff) * 8 - 1), *this);
    return 0;
}
__declspec(noinline) __int64 TupleType::MaxInt() const
{
    if ((bits & 0x1f000) == 0x1000)
        return Tuple::FixIval(MinInt() - 1, *this);
    return Tuple::FixIval(-1, *this);
}
__declspec(noinline) void TupleType::Init(TyBaseType base, unsigned short bytes, TyFEAlign)
{
    bits = (base & 0x1f) << 12 | (bytes & 0xfff);
}
// Another caller, with another base type: without one the link knows the argument and passes none.
unsigned OtherType(TyBaseType base, unsigned short bytes) { return TupleType(base, bytes).bits; }
__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

// The kind as a value of its own (docs/codegen.md, "Accessors").
static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

static __forceinline int IsInt(Tuple *t, __int64 value) { return t->kind == KIND_INT && t->value == value; }

static __forceinline __int64 ValueOf(Tuple *t)
{
    __int64 value = t->value;
    __assume(t != 0);
    return value;
}

static __forceinline tagSYM *SymOf(Tuple *t)
{
    tagSYM *sym = t->sym;
    __assume(t != 0);
    return sym;
}
static __forceinline int IsOperand(Tuple *t)
{
    unsigned char kind = KindOf(t);
    return kind == KIND_INT || kind == KIND_REG || kind == KIND_ADDRESS;
}

// @ 0x10162900 forced 0,16,17,18,22,24,25,26,27,28,34,37,38,40,41,44,45,46,71,72,73,74,75~,77,78,84,85,86,87,88,90,91,93,94,95,97,98,99,100,101,102,103,105,110,116,115,117,123,124,125,126,138,140,141,39,35,36,42,43,92,139,29,30,31,33,104~,107,108,109,111,112,114~,83,118,119,120,136,76,137,47,48,49,50,51,52,53,89,127,128,129,131,132,133,134,135,58,59,60,61,62,63,32,113~,54,55,56,57,106,64,65,130,1,15,19,23,121,122/2,3,4,5,6,7,8,9,10,11,12,13,14,20,21,66,67,68,69,81,82,70,79,80,96; frame align pad; reg _limit$1#2 ecx; reg _init$1#1 ecx; reg _isDown$1#2 ecx
Tuple *LoptCalcLoopLength(tagLOOP *, Tuple *init, Tuple *limit, Tuple *step, unsigned char postTest, Tuple *branch)
{
    TupleType stepType = step->type;
    unsigned char condition = branch->condition;
    unsigned char isUnsigned = !branch->isSigned;
    unsigned char swapped = 0;
    unsigned char fitsOnce = 0;
    TupleType type;
    type = type_aryth(init->type, limit->type);
    type = type_aryth(type, step->type);

    // Two addresses in the same symbol: count with their offsets.
    Tuple *first;
    if (KindOf(init) != KIND_ADDRESS)
        first = Tuple::Copy(init, MEMPOOL_DEFAULT);
    else if (limit->kind == KIND_ADDRESS && SymOf(init)->root == limit->sym->root) {
        first = Tuple::MakeIntConst(init->type, init->sym->offset);
        __int64 before = first->value;
        Tuple::FixIval(ValueOf(step) + first->value, type);
        __int64 after = first->value;
        if (type.Base() == 0x2000 && (before <= after) != (step->value >= 0)) {
            Tuple::Free(first);
            return 0;
        }
    } else
        first = Tuple::Copy(init, MEMPOOL_DEFAULT);
    Tuple *last;
    if (limit->kind != KIND_ADDRESS)
        last = Tuple::Copy(limit, MEMPOOL_DEFAULT);
    else if (init->kind == KIND_ADDRESS && SymOf(init)->root == limit->sym->root)
        last = Tuple::MakeIntConst(limit->type, limit->sym->offset);
    else
        last = Tuple::Copy(limit, MEMPOOL_DEFAULT);

    unsigned char constant = KindOf(first) == KIND_INT && KindOf(last) == KIND_INT;
    LoptCalcClear();
    if (!postTest && constant)
        first->value = Tuple::FixIval(ValueOf(step) + first->value, type);
    if (postTest || constant) {
        Tuple *enters = LoptFoldCmp(Tuple::Copy(first, MEMPOOL_DEFAULT), Tuple::Copy(last, MEMPOOL_DEFAULT), condition);
        if (enters) {
            if (enters->value == 0) {
                Tuple::Free(last);
                last = Tuple::Copy(first, MEMPOOL_DEFAULT);
                condition = 2;
                postTest = 1;
            }
            Tuple::Free(enters);
        }
    }

    Tuple *isAbove = LoptFoldCmp(Tuple::Copy(last, MEMPOOL_DEFAULT), Tuple::Copy(first, MEMPOOL_DEFAULT), condition == 3 || condition == 6 ? 5 : 3);
    Tuple *isDown;
    if (type.Base() == 0x1000)
        isDown = LoptFoldCmp(Tuple::Copy(step, MEMPOOL_DEFAULT), Tuple::MakeIntConst(type, 0), 3);
    else
        isDown = LoptFoldCmp(Tuple::Copy(step, MEMPOOL_DEFAULT), Tuple::MakeIntConst(type, TupleType(TY_INT, type.size).MaxInt()), 4);
    Tuple *wraps = isAbove && isDown ? LoptFoldCmp(Tuple::Copy(isAbove, MEMPOOL_DEFAULT),
                                                   Tuple::Copy(isDown, MEMPOOL_DEFAULT), 2)
                                     : 0;

    Tuple *result;
    unsigned char exact = 0;
    do {        // left with `continue` where the length is not known
        switch (condition) {
        case 2:
            exact = 1;
            break;
        case 3:
            exact = 1;
            if (0) {        // cases 3 and 5 differ in how they start only
        case 5:
                if (last->kind == KIND_INT && ValueOf(last) == stepType.MaxInt()) {
                    result = 0;
                    continue;
                }
            }
            if (!constant) {
                if (step->value > 0)
                    break;
                result = 0;
                continue;
            } else if (wraps->value == 1) {
                __int64 bound = stepType.MinInt();
                __int64 left = Tuple::FixIval(last->value - bound, type);
                Tuple *room = LoptFoldCmp(Tuple::MakeIntConst(type, left), Tuple::Copy(step, MEMPOOL_DEFAULT),
                                          condition);
                if (room->value == 1)
                    fitsOnce = 1;
                Tuple::Free(room);
                last->value = bound;
                condition = 6;
                exact = 0;
            }
            break;
        case 4:
            exact = 1;
            if (0) {
        case 6:
                if (last->kind == KIND_INT && last->value == stepType.MinInt()) {
                    result = 0;
                    continue;
                }
            }
            if (!constant) {
                if (step->value < 0)
                    break;
                result = 0;
                continue;
            } else if (wraps->value == 1) {
                __int64 bound = stepType.MaxInt();
                __int64 left = Tuple::FixIval(bound - last->value, type);
                Tuple *room = LoptFoldCmp(Tuple::MakeIntConst(type, left), Tuple::Copy(step, MEMPOOL_DEFAULT),
                                          condition);
                if (room->value == 1)
                    fitsOnce = 1;
                Tuple::Free(room);
                last->value = bound;
                condition = 5;
                exact = 0;
            }
            break;
        default:
            result = 0;
            continue;
        }

        if (isDown) {
            if (IsInt(isDown, 1)) {
                step->value = Tuple::FixIval(-step->value, type);
                Tuple *t = first;
                first = last;
                last = t;
                condition = TupCCReverse[condition];
                swapped = 1;
            }
            Tuple::Free(isDown);
        }
        if (isAbove)
            Tuple::Free(isAbove);

        __int64 increment = step->value;
        Tuple::ChangeLeafType(first, type);
        Tuple::ChangeLeafType(last, type);
        Tuple::ChangeLeafType(step, type);
        Tuple *instr = LoptCountCalculator(Tuple::Copy(first, MEMPOOL_DEFAULT), Tuple::Copy(last, MEMPOOL_DEFAULT), Tuple::Copy(step, MEMPOOL_DEFAULT), 0, type, exact, postTest, constant,
                                           isUnsigned);
        Tuple *next = instr->next;
        Tuple *count;
        if (instr->opcode == OP_ASSIGN && IsOperand(instr->src)) {
            count = instr->src;
        } else {
            for (Tuple *t = tls_0.calcBegin->next; t != tls_0.calcEnd; t = t->next)
                if (t->opcode != OP_ASSIGN)
                    GoptRehashLexicalHelper(t, 1, 0, 0, 0);
            Tuple::Remove(next->prev, 0);
            count = next->prev->dst;
        }
        result = Tuple::Copy(count, MEMPOOL_DEFAULT);

        if ((result->kind == KIND_INT && !wraps) ||
            (isUnsigned && (KindOf(result) != KIND_INT || result->value == 0 || KindOf(result) != KIND_INT))) {
            Tuple::Free(result);
            result = 0;
            continue;
        }
        if (result->kind == KIND_INT && ((result->value == 1 && isUnsigned) || result->value == 0))
            continue;
        if (condition == 2 && increment != 1) {
            if (result->kind == KIND_INT) {
                Tuple *adjust = Tuple::MakeIntConst(type, 1 - step->value);
                Tuple *other = LoptCountCalculator(first, last, step, adjust, type, exact, postTest, constant,
                                                   isUnsigned);
                if (ValueOf(other->src) == result->value)
                    continue;
            }
            Tuple::Free(result);
            result = 0;
            continue;
        }
        if (fitsOnce || ((unsigned)increment == 1 && exact && (unsigned)((unsigned __int64)increment >> 32) == 0))
            continue;
        if (result->kind != KIND_INT || last->kind == KIND_ADDRESS)
            continue;

        // One round more has to leave the loop.
        if (swapped) {
            step->value = Tuple::FixIval(-step->value, type);
            Tuple *t = first;
            first = last;
            last = t;
            condition = TupCCReverse[condition];
        }
        Tuple *limitInstr = LoptCountLimitCalculator(Tuple::Copy(first, MEMPOOL_DEFAULT), Tuple::Copy(step, MEMPOOL_DEFAULT),
                                                     Tuple::MakeIntConst(type, result->value + 1), type, exact,
                                                     postTest, constant, swapped);
        if (limitInstr->opcode != OP_ASSIGN || limitInstr->src->kind != KIND_INT ||
            LoptFoldCmp(Tuple::Copy(last, MEMPOOL_DEFAULT), Tuple::Copy(limitInstr->src, MEMPOOL_DEFAULT), condition)->value != 1) {
            Tuple::Free(result);
            result = 0;
        }
    } while (0);

    LoptCalcClear();
    if (wraps)
        Tuple::Free(wraps);
    return result;
}
