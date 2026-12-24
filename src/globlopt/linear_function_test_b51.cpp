// build: ltcg /Ob1
// Linear function test replacement: the loop ends on a test of another variable than the one it counted with, so that the
// counter can go away. LoptTranslateOpcode is here because the original knows which registers it leaves alone.
struct tagSYM;

class TupleType {
public:
    union {
        unsigned bits;
        unsigned short half;
        struct { unsigned size : 12; unsigned rest : 20; };
    };
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned short Size() const { return bits & 0xfff; }
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    short field_e;
    TupleType type;                 // 0x10
    int field_14;
    Tuple *prev;                    // 0x18
    int field_1c;
    unsigned short line;            // 0x20
    unsigned short field_22;
    union {
        tagSYM *sym;                // 0x24, of an operand
        struct { char field_24; unsigned char state; };     // of an instruction: 4 when an increment is optimised away
    };
    tagSYM *reg;
    tagSYM *indirectSym;            // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34

    static Tuple *FindNextInstr(Tuple *t);
    static Tuple *FindUse(Tuple *instr, Tuple **use);
    static void InsertBefore(Tuple *where, Tuple *t);
    static int CmpLeafs(Tuple *a, Tuple *b);
    static Tuple *UseLeaf(Tuple *leaf);
    static Tuple *MakeTmpVar(TupleType type);
    static Tuple *MakeSym(unsigned long opcode, TupleType type, tagSYM *sym);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeTmpBinary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
};

struct tagGOPTLIST;

struct tagBV {
    void *head;
    unsigned char pool;
};

// A value the loop optimiser has hashed.
struct HashedValue {
    int field_0;
    unsigned long opcode;           // 0x04
    TupleType type;                 // 0x08
    Tuple *operands;                // 0x0c
};

struct tagSYM {
    char field_0[0x1c];
    HashedValue *value;             // 0x1c
    unsigned key;                   // 0x20
    char field_24[0x10];
    tagSYM *nextInitial;            // 0x34: the next one of tls_0.initial
    char field_38[2];
    unsigned short flags;           // 0x3a
};

struct tagBLOCK;
struct BlockList {
    int field_0;
    BlockList *next;                // 0x04
    tagBLOCK *block;                // 0x08
};

struct tagLOOP {
    tagLOOP *next;
    tagLOOP *inner;                 // 0x04
    tagLOOP *parent;                // 0x08
    tagBLOCK *header;               // 0x0c
    tagBLOCK *preheader;            // 0x10
    tagBLOCK *firstBlock;           // 0x14
    tagBLOCK *lastBlock;            // 0x18
    char field_1c[0xc];
    Tuple *count;                   // 0x28
};

struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;                 // 0x04
    BlockList *predecessors;        // 0x08
    char field_c[0x10];
    Tuple *first;                   // 0x1c
    Tuple *last;                    // 0x20
    char field_24[0x30];
    tagBV *available;               // 0x54
    char field_58[0x54];
    tagLOOP *loop;                  // 0xac: the innermost one it is in
};

struct tagFUNC {
    char field_0[0x48];
    int firstLine;                  // 0x48
};

// The thread's state, at its real offsets: a traced link numbers thread-local variables itself.
struct ThreadState {
    char field_0[0xdcb0];
    int line;                       // 0xdcb0: the current line
    char field_dcb4[8];
    int lineInFunc;                 // 0xdcbc: the same, counted from the function's first line
    char field_dcc0[0x100];
    // What the last search for candidates found (LoptFindCandidates).
    tagGOPTLIST *lists[4];          // 0xddc0
    tagSYM *initial;                // 0xddd0: -1 ends the list
    int last;                       // 0xddd4
    char field_ddd8[0x7c];
    Tuple *initWhere;               // 0xde54: where new initialisations go
};
__declspec(thread) ThreadState tls_0;

void SbvAnd(tagBV *to, tagBV *from);
void SbvOr(tagBV *to, tagBV *from);
void SbvMinus(tagBV *to, tagBV *from);
void SbvSetBit(tagBV *bv, unsigned long bit);
void GoptOptimizeBlock(tagBLOCK *block, tagFUNC *func);
unsigned char LoptIsInductionVariable(Tuple *leaf);
unsigned char LoptIsRegionConstant(Tuple *leaf);
void LoptDeadStores(tagLOOP *loop, int);
tagBLOCK *LoptGetLastBlock(tagLOOP *loop);
void LoptNestedInit(tagLOOP *loop, int);
tagGOPTLIST *LoptFindCandidates(tagLOOP *loop, int);
Tuple *LoptGetCandidate();
void LoptLFTRCmp(Tuple *t, tagLOOP *loop, tagFUNC *func);
Tuple *LoptGenExpression(TupleType type, Tuple *t, Tuple *where, unsigned char);
unsigned long LoptTranslateOpcode(unsigned long opcode);
void LoptOptimizeLandingPadPhase1(tagLOOP *loop, tagFUNC *func);

enum { OP_ASSIGN = 0x510, OP_SYM = 0x4fc };

static __forceinline void ResetIVState()
{
    tls_0.lists[0] = 0;
    tls_0.lists[1] = 0;
    tls_0.lists[2] = 0;
    tls_0.lists[3] = 0;
    tls_0.initial = (tagSYM *)-1;
    tls_0.last = -1;
}

static __forceinline void SetCurrentLine(tagFUNC *func, Tuple *t)
{
    tls_0.lineInFunc = *(volatile unsigned short *)&t->line;    // the original reads it twice
    unsigned short line = t->line;
    if (line)
        tls_0.line = line + func->firstLine;
}

unsigned long LoptTranslateOpcode(unsigned long op)
{
    unsigned long result = 0x539;
    if (op <= result) {
        if (op != result) {
            switch (op) {
            case 0x514: return 0x53c;
            case 0x52c: return result;
            case 0x52d: return 0x53a;
            default: return result + 2;
            }
        }
        return 0x52c;
    }
    switch (op) {
    case 0x53a: return 0x52d;
    case 0x53b: return 0x52e;
    default: return 0x514;
    }
}

// @ 0x1015a9c0 open 96% regalloc: the source is right, one byte differs with these choices forced: frame align pad; reg t484 edi; reg _loop$1 ebx; reg _sym$1 edx; reg t484#2 ebx; prio _sym$1 last; layout 0,1,6,7,13,2,3,4,5,8,9,10,11,12. What is left is the stack slot of `use`: in the original it is also the slot of (unsigned short)line, in the second loop, and c2 refuses to join the two (cjoin: conflict); FindUse's body in the file, an inline helper around `use` and one variable for both do not change that
void LoptLinearFunctionTestReplace(tagLOOP *loop, tagFUNC *func)
{
    tls_0.initWhere = loop->preheader->last;
    int line = Tuple::FindNextInstr(loop->header->first)->line;
    ResetIVState();
    if (!LoptFindCandidates(loop, 2))
        return;
    while (Tuple *t = LoptGetCandidate()) {
        Tuple *use;
        if (Tuple::FindUse(t, &use)->kind == 0x11) {
            SetCurrentLine(func, t);
            LoptLFTRCmp(t, loop, func);
        }
    }
    tagSYM *sym = tls_0.initial;
    if (sym == (tagSYM *)-1)
        return;
    do {
        tls_0.lineInFunc = (unsigned short)line;
        if ((unsigned short)line)
            tls_0.line = (unsigned short)line + func->firstLine;
        HashedValue *value = sym->value;
        unsigned long opcode = value->opcode;
        TupleType type = value->type;
        Tuple *second = value->operands->next;
        Tuple *a = LoptGenExpression(type, value->operands, tls_0.initWhere, 0);
        Tuple *where = *(Tuple *volatile *)&tls_0.initWhere;    // read before the other arguments are pushed
        Tuple *b = LoptGenExpression(type, second, where, 0);
        opcode = LoptTranslateOpcode(opcode);
        Tuple *sum = Tuple::MakeTmpBinary(opcode, type, a, b, Tuple::InsertBefore, tls_0.initWhere);
        Tuple *dst = Tuple::MakeSym(OP_SYM, type, sym);
        Tuple::MakeUnary(OP_ASSIGN, type, dst, sum->dst, Tuple::InsertBefore, tls_0.initWhere);
        sym = sym->nextInitial;
    } while (sym != (tagSYM *)-1);
    LoptOptimizeLandingPadPhase1(loop, func);
}

