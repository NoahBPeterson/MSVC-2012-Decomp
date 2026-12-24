// The sbb form of a ?: (question.obj): `c ? a : b` from the carry flag of the compare, without a branch.
struct tagSYM;
class Tuple;

class TupleType {
public:
    unsigned bits;                                  // bits 0..11: the size in bytes, bits 12..16: the base type
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    unsigned short Size() const { return bits & 0xfff; }
};

enum tagMEMPOOL { POOL_0 = 0 };

class Tuple {
public:
    typedef void (__fastcall *Insert)(Tuple *, Tuple *);
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    unsigned opcode;                                // 0x08
    unsigned char kind;                             // 0x0c
    char field_d[3];
    TupleType type;                                 // 0x10
    int field_14[4];
    tagSYM *sym;                                    // 0x24
    union {
        __int64 value;                              // 0x28: of an integer constant
        void *reg;                                  // 0x28
    };
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    int field_38;
    unsigned char condition;                        // 0x3c

    static Tuple *__fastcall MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src, Insert insert,
                                       Tuple *place);
    static Tuple *__fastcall MakeBinary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *a, Tuple *b,
                                        Insert insert, Tuple *place);
    static Tuple *__fastcall MakeIntConst(TupleType type, __int64 value);
    static Tuple *__fastcall Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *__fastcall AppendDst(Tuple *t, Tuple *dst);
    static void __fastcall InsertBefore(Tuple *place, Tuple *t);
    static void __fastcall Remove(Tuple *t, int);
    static void __fastcall SwapSrcs(Tuple *t);
};

struct tagSYM {
    char field_0[0x18];
    Tuple *definition;                              // 0x18
};

struct ThreadState {
    char field_0[0xdd00];
    int forSpeed;
    char field_dd04[0x113ec - 0xdd04];
    char *registers;                                // 0x113ec: the symbols of the registers
};

struct ThreadBlock {
    int field_0[2];
    ThreadState state;
};

extern __declspec(thread) ThreadBlock tls_0;

// Costs; the second of each pair is for forSpeed == 0.
extern const unsigned char g_10006114[][2];         // the instructions of each pattern
extern const unsigned char g_1000613a[2];
extern const unsigned char g_10006142[2];
extern const unsigned char g_10006146[2];
extern const unsigned char g_10006148[2];
extern const unsigned long g_10012710[];            // the opcode a pattern ends with

Tuple *LoMakeTmpVarReg(TupleType type);
void LoRemoveSDSU(Tuple *t);

// The column of the cost tables. The original reads the variable again for every table.
static __forceinline int ForSize()
{
    ThreadBlock *thread = &tls_0;
    __assume(thread != 0);
    return thread->state.forSpeed == 0;
}

// These are read again for every test, as the original does.
static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(kind < 32);
    return kind;
}

static __forceinline Tuple *NextOf(Tuple *t)
{
    Tuple *next = t->next;
    __assume(next != 0);
    return next;
}

static __forceinline Tuple *SrcOf(Tuple *t)
{
    Tuple *src = t->src;
    __assume(src != 0);
    return src;
}

static __forceinline int IsIntConst(Tuple *t)
{
    return KindOf(t) == 7;
}

static __forceinline ThreadState *State()
{
    ThreadState *state = &tls_0.state;
    __assume(state != 0);
    return state;
}

// With `emit` the instructions are made and the last one is returned, without it only `*cost` is set.
// @ 0x10045180 forced 0,2,13,14,15,16,18,19,20,21,22,23,29,30,32,33,34,50,61,62,63,64,65,66,74,87,112,113,3,4,1,17,46,111,24,26,27,28,5,11,12,43,44,45,36,37,39,40,42,47,48,49,51,52,54,59,60,67,69,72,73,6,7,9,10,70,71,41,38,25,35,88,89,91,94,95,101,100,109,110,8,31,53,58,68,99,98,108,92,93,90/55,56,57,75,76,77,78,79,80,81,82,83,84,85,86,96,97,102,103,104,105,106,107; frame align on; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; spill k7; reg _firstKind$1#1 ebx; order 0 16 < 11
Tuple *QuesTrySBBPattern(Tuple *t, unsigned *cost, int emit)
{
    Tuple *dst = t->dst;
    unsigned char condition = t->condition;
    Tuple *flag = t->src;
    Tuple *compare = flag->sym->definition;
    int reversed, isEquality, needsCompare, swap;

    if (compare->opcode == 0x577) {
        *cost = 500;
        return 0;
    }
    if (condition == 1 || condition == 2) {
        if ((compare->type.bits & 0x1f000) == 0x5000) {
            *cost = 500;
            return 0;
        }
        reversed = condition == 1;
        isEquality = 1;
        if (IsIntConst(NextOf(SrcOf(compare))) && NextOf(SrcOf(compare))->value == 0)
            needsCompare = 0;
        else
            needsCompare = 1;
    } else if ((compare->type.bits & 0x1f000) == 0x2000) {
        switch (condition) {
        case 3:
            reversed = 0;
            swap = 0;
            break;
        case 4:
            swap = 1;
            reversed = 0;
            break;
        case 5:
            reversed = 1;
            swap = 1;
            break;
        default:
            reversed = 1;
            swap = 0;
            break;
        }
        isEquality = 0;
    } else {
        *cost = 500;
        return 0;
    }

    TupleType type = t->type;
    Tuple *a = flag->next;
    Tuple *b = a->next;
    if (reversed) {
        Tuple *other = a;
        a = b;
        b = other;
    }

    unsigned char firstKind = a->kind;
    int pattern;
    __int64 aValue, bValue;
    if (a->kind == 7 && b->kind == 7) {
        aValue = a->value;
        bValue = b->value;
        if (bValue == 0) {
            if (aValue == -1)
                pattern = 0xa;
            else if (aValue == 1)
                pattern = 0xc;
            else
                pattern = 0xf;
        } else if (aValue == 0) {
            if (bValue == -1)
                pattern = 0xd;
            else if (bValue == 1)
                pattern = 0xb;
            else
                pattern = 0x11;
        } else if (aValue == bValue - 1) {
            pattern = 0xe;
        } else if (aValue == bValue + 1) {
            pattern = 0x10;
        } else {
            pattern = 0x12;
        }
    } else if (a->kind == 7) {
        if (a->value != 0) {
            *cost = 500;
            return 0;
        }
        pattern = 0x11;
    } else if (b->kind == 7) {
        if (b->value != 0) {
            *cost = 500;
            return 0;
        }
        pattern = 0xf;
    } else {
        *cost = 500;
        return 0;
    }

    int constFirst, constSecond;
    if (!isEquality) {
        if (((1 << type.BaseType()) & 0x1e) && IsIntConst(SrcOf(compare)) && !IsIntConst(NextOf(SrcOf(compare)))
            || type.BaseType() == 5
                && (SrcOf(compare)->kind == 8 && KindOf(NextOf(SrcOf(compare))) != 6 || SrcOf(compare)->kind == 6))
            constFirst = 1;
        else
            constFirst = 0;
        constSecond = IsIntConst(NextOf(SrcOf(compare)));
    }

    if (!emit) {
        unsigned total;
        if (isEquality) {
            int column = ForSize();
            int extraColumn = ForSize();
            unsigned compareCost = needsCompare ? g_10006148[ForSize()] : 0;
            total = g_10006146[extraColumn] + (g_10006114[pattern][column] - g_10006142[ForSize()] + compareCost);
        } else {
            int column = ForSize();
            total = g_10006114[pattern][column]
                    + (constFirst && !swap || constSecond && swap ? g_1000613a[ForSize()] : 0);
        }
        if (tls_0.state.forSpeed == 0 && firstKind == 7 && a->value != 0 && b->kind == 7 && b->value != 0 && type.Size() >= 4) {
            switch (pattern) {
            case 0xb:
            case 0xe:
            case 0x10:
                total -= type.Size();
                break;
            }
            if (type.Size() == 8 && g_10012710[pattern] == 3)
                total += g_1000613a[ForSize()];
        }
        *cost = total;
        return 0;
    }

    flag->reg = State()->registers + 0x89e4;
    if (isEquality) {
        LoRemoveSDSU(compare);
        TupleType compareType = SrcOf(compare)->type;
        Tuple *first = Tuple::Copy(SrcOf(compare), POOL_0);
        Tuple *second = Tuple::Copy(NextOf(SrcOf(compare)), POOL_0);
        Tuple *difference = LoMakeTmpVarReg(compareType);
        Tuple::MakeUnary(0x13b, compareType, difference, first, Tuple::InsertBefore, compare);
        if (needsCompare)
            Tuple::MakeBinary(0x29e, compareType, difference, first, second, Tuple::InsertBefore, compare);
        Tuple *negate = Tuple::MakeUnary(0x169, compareType, difference, difference, Tuple::InsertBefore, compare);
        Tuple::AppendDst(negate, flag);
        flag->sym->definition = negate;
        Tuple::Remove(compare, 0);
    } else if (swap) {
        Tuple::SwapSrcs(compare);
    }

    Tuple *result = LoMakeTmpVarReg(type);
    Tuple::MakeUnary(0x10a, type, result, flag, Tuple::InsertBefore, t);
    switch (pattern) {
    case 0xb:
        Tuple::MakeBinary(3, type, result, result, Tuple::MakeIntConst(type, 1), Tuple::InsertBefore, t);
        break;
    case 0xc:
        Tuple::MakeUnary(g_10012710[pattern], type, result, result, Tuple::InsertBefore, t);
        break;
    case 0xd:
        Tuple::MakeUnary(0x169, type, result, result, Tuple::InsertBefore, t);
        Tuple::MakeBinary(0x29e, type, result, result, Tuple::MakeIntConst(type, 1), Tuple::InsertBefore, t);
        break;
    case 0xe:
        Tuple::MakeBinary(g_10012710[pattern], type, result, result, b, Tuple::InsertBefore, t);
        break;
    case 0xf:
        Tuple::MakeBinary(g_10012710[pattern], type, result, result, a, Tuple::InsertBefore, t);
        break;
    case 0x10:
        Tuple::MakeUnary(0x169, type, result, result, Tuple::InsertBefore, t);
        Tuple::MakeBinary(3, type, result, result, b, Tuple::InsertBefore, t);
        break;
    case 0x11:
        Tuple::MakeUnary(0x16c, type, result, result, Tuple::InsertBefore, t);
        Tuple::MakeBinary(0xa, type, result, result, b, Tuple::InsertBefore, t);
        break;
    case 0x12:
        Tuple::MakeBinary(0xa, type, result, result, Tuple::MakeIntConst(type, aValue - bValue), Tuple::InsertBefore, t);
        Tuple::MakeBinary(3, type, result, result, Tuple::MakeIntConst(type, bValue), Tuple::InsertBefore, t);
        break;
    }
    return Tuple::MakeUnary(0x13b, type, dst, result, Tuple::InsertBefore, t);
}
