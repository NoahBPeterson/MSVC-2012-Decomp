// build: ltcg /Ob1
// Linear function test replacement: the loop ends on a test of another variable than the one it counted with, so that the
// counter can go away. LoptTranslateOpcode is here because the original knows which registers it leaves alone.
#include "context.h"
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
    tagSYM *nextInitial;            // 0x34: the next one of tlsContext.tls_ddd0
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
    ((tagGOPTLIST **)&tlsContext.tls_ddc0)[0] = 0;
    ((tagGOPTLIST **)&tlsContext.tls_ddc0)[1] = 0;
    ((tagGOPTLIST **)&tlsContext.tls_ddc0)[2] = 0;
    ((tagGOPTLIST **)&tlsContext.tls_ddc0)[3] = 0;
    tlsContext.tls_ddd0 = (tagSYM *)-1;
    ((int &)tlsContext.tls_ddd4) = -1;
}

static __forceinline void SetCurrentLine(tagFUNC *func, Tuple *t)
{
    tlsContext.line = *(volatile unsigned short *)&t->line;    // the original reads it twice
    unsigned short line = t->line;
    if (line)
        tlsContext.sourceLine = line + func->firstLine;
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

// @ 0x1015a9c0 forced 0,1,6,7,13,2,3,4,5,8,9,10,11,12; frame align pad
void LoptLinearFunctionTestReplace(tagLOOP *loop, tagFUNC *func)
{
    *(Tuple *volatile *)&tlsContext.initializerPlace = loop->preheader->last;    // stored before the header is read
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
    tagSYM *sym = tlsContext.tls_ddd0;
    if (sym == (tagSYM *)-1)
        return;
    do {
        tlsContext.line = (unsigned short)line;
        if ((unsigned short)line)
            tlsContext.sourceLine = (unsigned short)line + func->firstLine;
        HashedValue *value = sym->value;
        unsigned long opcode = value->opcode;
        TupleType type = value->type;
        Tuple *second = value->operands->next;
        Tuple *a = LoptGenExpression(type, value->operands, tlsContext.initializerPlace, 0);
        Tuple *b = LoptGenExpression(type, second, tlsContext.initializerPlace, 0);
        opcode = LoptTranslateOpcode(opcode);
        Tuple *sum = Tuple::MakeTmpBinary(opcode, type, a, b, Tuple::InsertBefore, tlsContext.initializerPlace);
        Tuple *dst = Tuple::MakeSym(OP_SYM, type, sym);
        Tuple::MakeUnary(OP_ASSIGN, type, dst, sum->dst, Tuple::InsertBefore, tlsContext.initializerPlace);
        sym = sym->nextInitial;
    } while (sym != (tagSYM *)-1);
    LoptOptimizeLandingPadPhase1(loop, func);
}

