// Making a counted loop count down to zero: the symbol of the exit test gets a counter of its own.
// Read off the code of 17.00.61030.

struct tagSYM;

class TupleType {
public:
    unsigned bits;
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;                 // +8
    unsigned char kind;         // +0xc
    char pad_d[2];
    unsigned char condition : 5;    // +0xf
    unsigned char field_f_5 : 3;
    TupleType type;             // +0x10
    char pad_14[0xc];
    unsigned short line;        // +0x20
    char pad_22[2];
    union {
        tagSYM *sym;            // +0x24
        struct {
            char pad_24;
            unsigned char mark; // +0x25: 4 on what the loop optimiser made
        };
    };
    union {
        __int64 value;          // +0x28
        struct {
            int field_28;
            tagSYM *hash;       // +0x2c
        };
    };
    Tuple *src;                 // +0x30
    Tuple *dst;                 // +0x34

    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeTmpBinary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *other);
    static Tuple *FindUse(Tuple *t, Tuple **out);
};

struct tagBV;
struct tagGOPTLIST {
    tagGOPTLIST *next;
    Tuple *instr;
};
struct tagSYM {
    char pad_0[0x20];
    unsigned long key;      // +0x20
    char pad_24[0x38];
    tagGOPTLIST *defs;      // +0x5c
    tagGOPTLIST *uses;      // +0x60
};
struct tagLOOP {
    char pad_0[0x28];
    int isCounted;          // +0x28
    Tuple *exitTest;        // +0x2c
};
struct tagFUNC {
    char pad_0[0x48];
    int firstLine;          // +0x48
};

enum { KIND_INT_CONST = 7, MARK_LOOP_COUNT = 4 };

extern __declspec(thread) unsigned tls_de00;    // the type of loop counts, a TupleType
#define COUNT_TYPE (*(TupleType *)&tls_de00)
extern __declspec(thread) int tls_dcbc;         // the line of the instructions made next
extern __declspec(thread) int tls_dcb0;         // the same, counted from the start of the file
extern __declspec(thread) int tls_1073c;        // a profile is in use
struct LoptThread {
    char pad_0[0xdd84];
    tagBV *noCounter;       // 0xdd8c - 8
};
extern __declspec(thread) LoptThread tls_8;

unsigned char LoptIsInductionVariable(Tuple *);
void SbvSetBit(tagBV *, unsigned long);
Tuple *LoptMakeLoopCountTemp(tagLOOP *, tagFUNC *);
Tuple *LoptFindIncrementAddSub(tagSYM *);
tagGOPTLIST *GoptListPush(tagGOPTLIST *, void *);
tagSYM *HshEnter(unsigned long, TupleType, Tuple *, Tuple *);
void PogoFixCBranch(Tuple *, unsigned char);
void LoptDeadStores(tagLOOP *, int);

static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}
static __forceinline Tuple *NextOf(Tuple *t) { return *(Tuple *volatile *)&t->next; }

static __forceinline unsigned short LineOf(Tuple *t) { __assume(t != 0); return t->line; }

// @ 0x10157900 forced 0,1,2,4,5,6,7,8,16,17,15,9,10,11,18,19,20,22,12,13,14,23,24,25,26,27,28,29,30,31/3,21; counts entry=1000 fill; speed off; reg use ecx; reg t621 edx; reg t656 edx; reg t626 ecx; reg t630 ecx; reg t625 eax; reg t629 eax; reg t636 ecx; reg t637 eax; corder func < sym; corder func < count; corder count < sym; reg __tls_array#1 eax; reg __tls_array#2 esi
void LoptCountedLoop(tagLOOP *loop, tagFUNC *func)
{
    if (!loop->isCounted)
        return;
    Tuple *test = loop->exitTest;
    if (!LoptIsInductionVariable(test->src)) {
        unsigned long key = test->src->sym->key;
        LoptThread *state = &tls_8;
        __assume(state != 0);
        SbvSetBit(state->noCounter, key);
    }
    test = loop->exitTest;
    Tuple *src = test->src;
    tagSYM *sym = src->sym;
    if (KindOf(NextOf(src)) == KIND_INT_CONST && NextOf(src)->value == 0) {
        Tuple *step = LoptFindIncrementAddSub(sym);
        if (step) {
            if (step->opcode == 0x52c) {
                Tuple *a = step->src;
                if (KindOf(NextOf(a)) == KIND_INT_CONST && NextOf(a)->value == -1)
                    return;
            } else if (step->opcode == 0x52d) {
                Tuple *a = step->src;
                if (KindOf(NextOf(a)) == KIND_INT_CONST && NextOf(a)->value == 1)
                    return;
            }
        }
    }
    for (tagGOPTLIST *use = sym->uses; use; use = use->next)
        if (use->instr != test && use->instr->mark != MARK_LOOP_COUNT)
            return;
    if (!sym->defs || sym->defs->next)
        return;

    Tuple *count = LoptMakeLoopCountTemp(loop, func);
    tls_dcbc = test->line;
    if (LineOf(test))
        tls_dcb0 = LineOf(test) + func->firstLine;
    Tuple *made = Tuple::MakeTmpBinary(0x52d, COUNT_TYPE, count, Tuple::MakeIntConst(COUNT_TYPE, 1), Tuple::InsertBefore, test);
    made->mark = MARK_LOOP_COUNT;
    sym->uses = GoptListPush(sym->uses, made);
    made = Tuple::MakeUnary(0x510, COUNT_TYPE, count, made->dst, Tuple::InsertBefore, test);
    made->mark = MARK_LOOP_COUNT;
    sym->defs = GoptListPush(sym->defs, made);
    test->type = COUNT_TYPE;
    Tuple::ReplaceSrc(test, test->src, count);
    Tuple::ReplaceSrc(test, test->src->next, Tuple::MakeIntConst(COUNT_TYPE, 0));
    // The original has one stack slot for func, for what FindUse stores and for the branch.
    Tuple *&branch = (Tuple *&)func;
    branch = Tuple::FindUse(test, &branch);
    if (tls_1073c)
        PogoFixCBranch(branch, 4);
    branch->condition = 4;
    test->hash = HshEnter(0x542, COUNT_TYPE, test->src, test->src->next);
    LoptDeadStores(loop, 3);
}
