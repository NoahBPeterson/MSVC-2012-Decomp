// build: ltcg /Ob1
// Looks at the test that ends a loop and finds the linear induction variable behind it: its start, its step and its
// limit. The answer goes into a tagLUR of the loop; when there is none, the reason goes into *result.
#include "accessors.h"
enum tagMEMPOOL { POOL_DEFAULT = 0 };
enum LUR_ANALYSIS_RESULT {
    LUR_FOUND = 0,
    LUR_NOT_IN_LOOP = 2,
    LUR_NO_PHI = 3,
    LUR_NO_START = 4,
    LUR_NOT_POST_INCREMENTED = 5,
    LUR_ODD_CONDITION = 7,
    LUR_ODD_KIND = 0xc,
    LUR_FIRST_NOT_SI32 = 0xd,
    LUR_SECOND_NOT_SI32 = 0xe,
    LUR_NOT_SI32 = 0xf,
    LUR_NO_INCREMENT = 0x13,
    LUR_ODD_CYCLE = 0x14,
    LUR_NO_STEP = 0x15,
    LUR_NO_LIMIT = 0x16,
    LUR_ODD_UP_CONDITION = 0x18,
    LUR_ODD_DOWN_CONDITION = 0x19,
    LUR_NO_VARIABLE = 0x1c,
    LUR_ODD_OPCODE = 0x1f,
    LUR_TWO_COPIES = 0x20,
    LUR_MANY_PHIS = 0x21,
    LUR_TWO_INCREMENTS = 0x22,
    LUR_ODD_INCREMENT = 0x23,
    LUR_ODD_CONVERSION = 0x24
};
class TupleType {
public:
    unsigned bits;
    static bool EquivType(const TupleType &a, const TupleType &b);
};
struct tagALIAS {
    char field_0[0x10];
    int addressTaken;               // 0x10
};
struct tagSYM {
    char field_0[8];
    unsigned char kind;             // 0x8
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    tagALIAS *alias;                // 0xc
    char field_10[8];
    int field_18;
    char field_1c[0x28];
    unsigned char field_44;
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    unsigned opcode;                // 0x8
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition : 5;
    unsigned char field_f : 3;
    TupleType type;
    int field_14;
    Tuple *prev;                    // 0x18: for an operand, the instruction that defines it
    int field_1c;
    int field_20;
    tagSYM *sym;                    // 0x24
    __int64 value;                  // 0x28: of a constant
    Tuple *src;
    Tuple *dst;
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *FindUse(Tuple *t, Tuple **operand);
};
struct tagCONS_CELL {
    Tuple *tuple;
    int field_4;
    tagCONS_CELL *next;             // 0x8
};
struct tagLUR {
    char field_0[0x38];
    Tuple *first;                   // 0x38
    Tuple *firstBase;               // 0x3c
    Tuple *limit;                   // 0x40
    Tuple *step;                    // 0x44
    Tuple *iv;                      // 0x48
    Tuple *increment;               // 0x4c
    Tuple *copy;                    // 0x50
    char field_54[0x14];
};
struct tagLOOP {
    char field_0[0x40];
    tagLUR *lur;                    // 0x40
};
struct ThreadState {
    char field_0[0xefcc];
    tagCONS_CELL *cycle;            // 0xefcc: what LurGatherCycle found
    int field_efd0;
    char field_efd4[0xf5ad - 0xefd4];
    unsigned char allowNotEqual;    // 0xf5ad
    char field_f5ae;
    unsigned char allowConversion;  // 0xf5af
};
__declspec(thread) ThreadState tls_0;
class ValidateNoWorkerWrite;
template<class T, class Validate> class AccessControlled {
public:
    T value;
};
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;

char *getmem(unsigned pool, unsigned size);
int LurStillInLoop(tagLOOP *loop, Tuple *t);
int LurTmpRestrictToSi32(Tuple *t);
void LurGatherCycle(tagLOOP *loop, Tuple *t);
int LurPostIncremented(Tuple *phi, Tuple *increment, Tuple *test, Tuple *convert, tagLOOP *loop);
int LurAdmissibleConstIvInc(Tuple *t);
int LurTupIsRegionConstWithAnalysis(tagLOOP *loop, Tuple *t, LUR_ANALYSIS_RESULT *result, Tuple **where);

// The three functions below only stand in for the real ones, which are in other files of the original. They get the
// addresses of local variables; that they keep none of them is what lets those variables share stack slots.
void Opaque();
__declspec(noinline) Tuple *LurDeriveInitial(tagLOOP *loop, Tuple *phi, __int64 *value, Tuple **base, int *isConst, int known)
{
    Opaque();
    *value = known;
    *isConst = 0;
    *base = phi->next;
    Opaque();
    return loop->lur ? phi->prev : 0;
}
__declspec(noinline) Tuple *LurDeriveStep(tagCONS_CELL *cycle, __int64 *value)
{
    *value = cycle->field_4;
    Opaque();
    return cycle->tuple;
}
__declspec(noinline) Tuple *LurDeriveFinal(tagLOOP *loop, Tuple *operand, __int64 *value, int *isConst)
{
    *value = 0;
    *isConst = 0;
    if (operand->kind == 7) {
        *value = operand->value;
        *isConst = 1;
        return operand;
    }
    Opaque();
    return operand->next;
}
// A second caller, also a stand-in: without it the last argument has only the value 0 and is not passed at all.
Tuple *LurDeriveKnownInitial(tagLOOP *loop, Tuple *phi, __int64 *value, Tuple **base, int *isConst, int known)
{
    return LurDeriveInitial(loop, phi, value, base, isConst, known);
}

// The original reads these fields again for each comparison.
CHECKED_READ(opcode)
CHECKED_READ(tuple)
CHECKED_READ(dst)
static __forceinline int Read_kind(tagSYM *p)
{
    __assume(p != 0);
    return p->kind;
}

// Is it a symbol of kind 1 or 2?
static __forceinline int MaskOf(unsigned char kind)
{
    int mask = (1 << kind) & 6;
    __assume(mask <= 6);
    return mask;
}

// Can the operand be an induction variable: a temporary, or a local variable nobody has the address of?
// Place only gives each of the two uses a copy of its own.
template<int Place> static __forceinline bool IsCandidate(Tuple *t, unsigned char kind, int pass)
{
    if (pass)
        return kind == 1 ||
               kind == 2 &&
                   t->sym->field_44 & 4;
    return kind == 1 ||
           kind == 2 &&
               t->sym->alias->addressTaken == 0 &&
               (Read_kind(t->sym) == 4 ||
                Read_kind(t->sym) == 5 ||
                Read_kind(t->sym) == 3 ||
                Read_kind(t->sym) == 6) &&
               (!(t->sym->field_9 & 2) ||
                !(t->sym->field_a & 0x80));
}

// @ 0x10088d90 forced 0,1,4,5,6,7,8,9,10,11,12,13,165,14,15,16,17,18,171,19,20,175,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,115,116,117,45,46,47,48,49,50,51,52,53,54,55,57,58,59,60,61,63,64,65,66,67,68,69,70,71,72,73,74,75,114,76,87,88,89,90,91,92,93,94,95,96,97,98,99,100,101,102,105,40,41,42,43,44,176,2,3~,56~,77,78,79,80,81,82,83,84,85,86,103,104,106,107,62,132,133,149,150,172,173,167,108,109,110,135,136,163,134,148,111,112,113~,154,155,156,159,160,168,169,174~,118,119,166,170~,177,178,157,162,158,153,120,121,122,123,124,125,126,127,128,129,130,131,151,183,137,138,139,140,141,142,143,152,146,164~,161,144,145,147,180,181,182,199/184,185,186,187,188,189,190,191,192,193,194,195,179,196,197,198; speed off; frame align on; cse L92#1 off; prio _pass$1 first; prio s1483 last; reg _phis$1#1 edx; reg _where$1#2 edx; spill _copy$1#1; reg t1207#1 edx; reg k0x1f edx; order 0 3 < 15 < 5; order 0 18 < 10; counts entry=1035 fill L8#1=1035/17 L9#1=17/0 L15#1=553/0 L24#1=400/633 L24#2=6/400 L29#2=16/1000 L33#1=1014/19 L38#1=1009/5 L42#1=928/81 L55#1=672/3668 L58#1=3497/171 L58#2=2/171 L58#3=74/97 L63#1=3571/59 L71#1=880/2691 L71#2=623/2068 L71#3=204/1864 L71#4=1708/156 L77#1=925/783 L77#2=782/1 L82#1=827/880 L86#1=880/14 L92#1=623/2791 L92#2=2587/204 L94#1=827/13 L98#1=810/17 L105#1=707/47 L109#1=706/1 L113#1=706/0 L118#2=706/0 L122#1=705/1 L126#1=608/97 L130#1=1/97 L130#2=1/97 L130#3=1/97 L130#4=1/97 L132#1=1/97 L132#2=1/97 L132#3=1/97 L133#1=0/97 L133#2=97/1 L141#1=705/0 L146#1=705/0 L151#1=336/369 L151#2=176/193 L155#1=203/309 L155#2=80/229 L156#1=203/309 L157#1=309/203 L158#1=309/203 L158#2=123/80 L159#1=222/290 L160#1=111/179 L160#2=144/35 L161#1=179/111 L161#2=106/5 L163#1=264/248 L163#2=39/209 L163#3=123/86 L163#4=80/6 L167#1=222/284 L167#2=4/284 L167#3=129/155 L168#1=60/95 L168#2=0/95 L169#1=69/26 L171#1=0/69 L177#1=0/60 L177#2=0/60 L178#1=34/26 L180#1=1/34; lines docs/forced/10088d90.txt
int LurLinearTestWithAnalysis(tagLOOP *loop, Tuple *test, __int64 *count, LUR_ANALYSIS_RESULT *result, Tuple **where)
{
    Tuple *a = test->src;
    Tuple *b = a->next;
    unsigned char kind = a->kind;
    *count = 0;
    *result = LUR_FOUND;
    *where = 0;
    if (kind == 7) {
        if ((int)a->value != a->value) {
            *result = LUR_FIRST_NOT_SI32;
            return 0;
        }
    }
    if (b->kind == 7) {
        if ((int)b->value != b->value) {
            *result = LUR_SECOND_NOT_SI32;
            return 0;
        }
    }
    Tuple *variable = 0;
    Tuple *operand = 0;
    int pass = NoCodeGenPass.value;
    if (IsCandidate<0>(b, b->kind, pass) &&
        b->prev) {
        variable = b;
        operand = a;
    }
    if (IsCandidate<1>(a, kind, pass) &&
        a->prev) {
        variable = a;
        operand = b;
    }
    if (!variable) {
        *result = LUR_NO_VARIABLE;
        return 0;
    }
    Tuple *definition = variable->prev->prev;
    if (!LurStillInLoop(loop, definition)) {
        *result = LUR_NOT_IN_LOOP;
        return 0;
    }
    if (!LurTmpRestrictToSi32(test)) {
        *result = LUR_NOT_SI32;
        return 0;
    }
    tls_0.cycle = 0;
    tls_0.field_efd0 = 0;
    LurGatherCycle(loop, definition);

    int phis = 0, increments = 0;
    Tuple *t = 0, *increment = 0, *copy = 0, *phi = 0, *first = 0, *convert = 0;
    __int64 firstValue = 0;
    int firstIsConst = 0;
    Tuple *firstBase;
    for (tagCONS_CELL *cell = tls_0.cycle; cell; cell = cell->next) {
        if (tls_0.allowConversion &&
            Read_opcode(Read_tuple(cell)) == 0x514 &&
            !cell->next) {
            convert = Read_tuple(cell);
            break;
        }
        t = Read_tuple(cell);
        if (t->kind == 0x1f) {
            *result = LUR_ODD_KIND;
            return 0;
        }
        // 0x510 stands last; it is the most frequent one, and with a profile the compiler tests it first.
        if (Read_opcode(cell->tuple) != 0x529 &&
            Read_opcode(cell->tuple) != 0x52c &&
            Read_opcode(cell->tuple) != 0x52d &&
            Read_opcode(cell->tuple) != 0x510) {
            *result = LUR_ODD_OPCODE;
            return 0;
        }
        if (Read_opcode(cell->tuple) == 0x510) {
            if (copy &&
                copy != t) {
                *result = LUR_TWO_COPIES;
                return 0;
            }
            copy = t;
        } else if (Read_opcode(cell->tuple) == 0x529) {
            first = LurDeriveInitial(loop, t, &firstValue, &firstBase, &firstIsConst, 0);
            phi = Read_tuple(cell);
            phis++;
            if (phis > 2) {
                *result = LUR_MANY_PHIS;
                return 0;
            }
        }
        if (Read_opcode(Read_tuple(cell)) == 0x52c ||
            Read_opcode(Read_tuple(cell)) == 0x52d) {
            increments++;
            if (increments > 1) {
                *result = LUR_TWO_INCREMENTS;
                return 0;
            }
            if (!LurAdmissibleConstIvInc(Read_tuple(cell))) {
                *result = LUR_ODD_INCREMENT;
                return 0;
            }
            increment = Read_tuple(cell);
        }
    }
    if (phis == 0) {
        *result = LUR_NO_PHI;
        return 0;
    }
    if (!first) {
        *result = LUR_NO_START;
        return 0;
    }
    if (!increment) {
        *result = LUR_NO_INCREMENT;
        return 0;
    }
    if (t &&
        t != tls_0.cycle->tuple) {
        *result = LUR_ODD_CYCLE;
        return 0;
    }
    if (!LurPostIncremented(phi, increment, test, convert, loop)) {
        *result = LUR_NOT_POST_INCREMENTED;
        return 0;
    }
    if (convert) {
        // The variable is converted before the test: from the very variable, and for the test alone.
        bool same = convert->src->kind == 2 && phi->dst->kind == 2 &&
                    convert->src->sym->alias == phi->dst->sym->alias &&
                    TupleType::EquivType(Read_dst(copy)->type, convert->src->type);
        bool used = MaskOf(convert->dst->kind) && convert->dst->sym->field_18 &&
                    Tuple::FindUse(convert, 0) == test;
        if (!same || !used) {
            *result = LUR_ODD_CONVERSION;
            return 0;
        }
    }
    __int64 stepValue, limitValue;
    int limitIsConst;
    Tuple *step = LurDeriveStep(tls_0.cycle, &stepValue);
    if (!step) {
        *result = LUR_NO_STEP;
        return 0;
    }
    Tuple *limit = LurDeriveFinal(loop, operand, &limitValue, &limitIsConst);
    if (!limit) {
        *result = LUR_NO_LIMIT;
        return 0;
    }
    if (!limitIsConst &&
        !LurTupIsRegionConstWithAnalysis(loop, limit, result, where))
        return 0;

    Tuple *branch = test->next;
    bool less = stepValue > 0 && branch->condition == 3;
    bool lessEqual = stepValue > 0 && branch->condition == 5;
    bool greater = stepValue < 0 && branch->condition == 4;
    bool greaterEqual = stepValue < 0 && branch->condition == 6;
    if (tls_0.allowNotEqual) {
        less |= stepValue > 0 && branch->condition == 2;
        greater |= stepValue < 0 && branch->condition == 2;
    }
    if (!less && !lessEqual && !greater && !greaterEqual) {
        *result = LUR_ODD_CONDITION;
        return 0;
    }
    if (firstIsConst && stepValue != 0 && limitIsConst) {
        if (stepValue > 0 && limitValue - firstValue > 0) {
            if (lessEqual)
                *count = (limitValue - firstValue + stepValue) / stepValue;
            else if (less)
                *count = (limitValue - firstValue + stepValue - 1) / stepValue;
            else {
                *result = LUR_ODD_UP_CONDITION;
                return 0;
            }
        } else if (stepValue < 0 && firstValue - limitValue > 0) {
            if (greaterEqual)
                *count = (limitValue - firstValue + stepValue) / stepValue;
            else if (greater)
                *count = (limitValue - firstValue + stepValue + 1) / stepValue;
            else {
                *result = LUR_ODD_DOWN_CONDITION;
                return 0;
            }
        }
    }
    tagLUR *lur = (tagLUR *)getmem(0x16, sizeof(tagLUR));
    loop->lur = lur;
    lur->iv = Tuple::Copy(phi->dst, POOL_DEFAULT);
    lur->first = Tuple::Copy(first, POOL_DEFAULT);
    lur->firstBase = firstBase;
    lur->limit = Tuple::Copy(limit, POOL_DEFAULT);
    Tuple *copied = Tuple::Copy(step, POOL_DEFAULT);
    *result = LUR_FOUND;
    lur->step = copied;
    lur->increment = increment;
    lur->copy = copy;
    return 1;
}



