// build: ltcg /Ob1
// Looks at the test that ends a loop and finds the linear induction variable behind it: its start, its step and its
// limit. The answer goes into a tagLUR of the loop; when there is none, the reason goes into *result.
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
    unsigned volatile opcode;           // 0x8: reread for each comparison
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
extern int NoCodeGenPass;

char *getmem(unsigned pool, unsigned size);
int LurStillInLoop(tagLOOP *loop, Tuple *t);
int LurTmpRestrictToSi32(Tuple *t);
void LurGatherCycle(tagLOOP *loop, Tuple *t);
Tuple *LurDeriveInitial(tagLOOP *loop, Tuple *phi, __int64 *value, Tuple **base, int *isConst, int);
Tuple *LurDeriveStep(tagCONS_CELL *cycle, __int64 *value);
Tuple *LurDeriveFinal(tagLOOP *loop, Tuple *operand, __int64 *value, int *isConst);
int LurPostIncremented(Tuple *phi, Tuple *increment, Tuple *test, Tuple *convert, tagLOOP *loop);
int LurAdmissibleConstIvInc(Tuple *t);
int LurTupIsRegionConstWithAnalysis(tagLOOP *loop, Tuple *t, LUR_ANALYSIS_RESULT *result, Tuple **where);

// Can the operand be an induction variable: a temporary, or a local variable nobody has the address of?
static __forceinline bool IsCandidate(Tuple *t)
{
    if (NoCodeGenPass)
        return t->kind == 1 || t->kind == 2 && t->sym->field_44 & 4;
    return t->kind == 1 ||
           t->kind == 2 && t->sym->alias->addressTaken == 0 &&
               (t->sym->kind == 4 || t->sym->kind == 5 || t->sym->kind == 3 || t->sym->kind == 6) &&
               (!(t->sym->field_9 & 2) || !(t->sym->field_a & 0x80));
}

// @ 0x10088d90 open 89% regalloc: whole-body regalloc/frame/block-order; volatile opcode improved 87->89%; orig uses and-esp aligned frame + different prologue/reg plan, 55+ insns differ (profiled cold blocks)
int LurLinearTestWithAnalysis(tagLOOP *loop, Tuple *test, __int64 *count, LUR_ANALYSIS_RESULT *result, Tuple **where)
{
    Tuple *a = test->src;
    Tuple *b = a->next;
    *count = 0;
    *result = LUR_FOUND;
    *where = 0;
    if (a->kind == 7) {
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
    if (IsCandidate(b) && b->prev) {
        variable = b;
        operand = a;
    }
    if (IsCandidate(a) && a->prev) {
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
        if (tls_0.allowConversion && cell->tuple->opcode == 0x514 && !cell->next) {
            convert = cell->tuple;
            break;
        }
        t = cell->tuple;
        if (t->kind == 0x1f) {
            *result = LUR_ODD_KIND;
            return 0;
        }
        if (t->opcode != 0x510 && t->opcode != 0x529 && t->opcode != 0x52c && t->opcode != 0x52d) {
            *result = LUR_ODD_OPCODE;
            return 0;
        }
        if (t->opcode == 0x510) {
            if (copy && copy != t) {
                *result = LUR_TWO_COPIES;
                return 0;
            }
            copy = t;
        } else if (t->opcode == 0x529) {
            first = LurDeriveInitial(loop, t, &firstValue, &firstBase, &firstIsConst, 0);
            phis++;
            phi = cell->tuple;
            if (phis > 2) {
                *result = LUR_MANY_PHIS;
                return 0;
            }
        }
        if (cell->tuple->opcode == 0x52c || cell->tuple->opcode == 0x52d) {
            increments++;
            if (increments > 1) {
                *result = LUR_TWO_INCREMENTS;
                return 0;
            }
            if (!LurAdmissibleConstIvInc(cell->tuple)) {
                *result = LUR_ODD_INCREMENT;
                return 0;
            }
            increment = cell->tuple;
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
    if (t && t != tls_0.cycle->tuple) {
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
                    TupleType::EquivType(copy->dst->type, convert->src->type);
        bool used = (1 << convert->dst->kind & 6) && convert->dst->sym->field_18 &&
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
    if (!limitIsConst && !LurTupIsRegionConstWithAnalysis(loop, limit, result, where))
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
    lur->step = Tuple::Copy(step, POOL_DEFAULT);
    *result = LUR_FOUND;
    lur->increment = increment;
    lur->copy = copy;
    return 1;
}



