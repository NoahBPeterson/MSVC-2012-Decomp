// The loop optimiser: eliminating induction variables, the variable for a loop's count, and the pass over its blocks.
#include "accessors.h"

struct tagSYM;

class TupleType {
public:
    union {
        unsigned bits;
        unsigned short half;        // read again for the second test of a size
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
    tagSYM *nextInitial;            // 0x34: the next one of tls_ddc0.initial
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

extern __declspec(thread) int tls_dcb0;        // the current line
extern __declspec(thread) int tls_dcbc;        // the same, counted from the function's first line
extern __declspec(thread) tagBV *tls_dd8c;     // the induction variables
extern __declspec(thread) tagBV *tls_ddb0;
extern __declspec(thread) tagBV *tls_ddb4;
extern __declspec(thread) Tuple *tls_ddf8;     // the variable that holds the loop count
extern __declspec(thread) unsigned tls_de00;   // the type of the loop count, a TupleType (which has a constructor)
extern __declspec(thread) tagBV *tls_de14;
extern __declspec(thread) int tls_de24;
extern __declspec(thread) Tuple *tls_de54;     // where new initialisations go
extern __declspec(thread) unsigned char tls_de58;
extern __declspec(thread) unsigned char tls_de60;
extern __declspec(thread) unsigned char tls_de63;
extern __declspec(thread) tagBV *tls_e2a8;
extern __declspec(thread) int tls_123f4;

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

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
Tuple *LoptGenExpression(TupleType type, Tuple *t, Tuple *where, unsigned char);

enum { OP_ASSIGN = 0x510 };

CHECKED_READ(line)
static __forceinline void SetCurrentLine(tagFUNC *func, Tuple *t)
{
    tls_dcbc = Read_line(t);
    if (Read_line(t))
        tls_dcb0 = Read_line(t) + func->firstLine;
}

static __forceinline TupleType &CountType() { return (TupleType &)tls_de00; }
// Read at every use, also in a loop.
static __forceinline Tuple *LoopCount()
{
    return *(Tuple *volatile *)&tls_ddf8;
}
static __forceinline unsigned short TypeSize(Tuple *t)
{
    unsigned short size = t->type.bits & 0xfff;
    __assume(size <= 0xfff);
    return size;
}
static __forceinline int PointerSize()
{
    int narrow = tls_123f4 == 0;
    __assume(narrow <= 1);
    return narrow * 4 + 4;
}

// @ 0x1015edb0 forced 0,1,2,3,4,5,14,16,17,18,19,20,21,22,6,13,7,8,9,10,11,12,15; frame align pad; reg t312 eax
void LoptEliminateInductionVariables(tagLOOP *loop, tagFUNC *func)
{
    if (tls_dd8c->head) {
        tls_de58 = 0;
        tls_de60 = 1;
        for (tagBLOCK *block = loop->firstBlock; block != loop->lastBlock->next; block = block->next) {
            GoptOptimizeBlock(block, func);
            Tuple *next;
            Tuple *end = block->last;
            for (Tuple *t = block->first->next; t != end; t = next) {
                next = t->next;
                switch (t->opcode) {
                case 0x52c:
                case 0x52d:
                    if (LoptIsInductionVariable(t->src) && LoptIsRegionConstant(t->src->next)
                        && next->opcode == OP_ASSIGN && next->state != 0xe
                        && !Tuple::CmpLeafs(t->dst, next->src) && !Tuple::CmpLeafs(t->next->dst, t->src)) {
                        t->state = 4;
                        t->next->state = 4;
                        next = t->next->next;
                        continue;
                    }
                }
                if (t->state == 4)
                    t->state = 0;
            }
        }
        tls_de60 = 0;
        do {
            tls_de63 = 0;
            LoptDeadStores(loop, 3);
        } while (tls_de63);
    }
}

// @ 0x1015eef0 forced 0,2,3,9,11,12,13,14,15,16,17,18,19,20,21,23,24,25,31,26,30,27,28,29,32,33,34,39,1,10,22,4,5,6,7,8,35,36,37,38
void LoptOptimizeBlocks(tagLOOP *loop, tagFUNC *func, int flags)
{
    tagBLOCK *first = (flags & 1) ? loop->preheader : loop->firstBlock;
    tagBLOCK *last = LoptGetLastBlock(loop);
    if (tls_ddb0->head) {
        for (BlockList *p = loop->firstBlock->predecessors; p; p = p->next)
            SbvOr(p->block->available, tls_ddb0);
        LoptNestedInit(loop->inner, 1);
    }
    if (flags & 4) {
        SbvAnd(first->prev->available, tls_e2a8);
        tls_de58 = 1;
    } else {
        tls_de60 = 1;
    }
    tagBLOCK *end = last->next;
    for (tagBLOCK *block = first; block != end; block = block->next) {
        int inside = 0;
        for (tagLOOP *l = block->loop; !inside && l; l = l->parent) {
            if (l == loop)
                inside = 1;
        }
        tls_de24 = !inside;
        GoptOptimizeBlock(block, func);
        tls_de24 = 0;
    }
    if (flags & 4)
        tls_de58 = 0;
    else
        tls_de60 = 0;
    tagBLOCK *stop = last->next;
    for (tagBLOCK *block = first; block != stop; block = block->next) {
        for (Tuple *t = block->first->next; t != block->last; t = t->next) {
            if (t->opcode == OP_ASSIGN) {
                tagSYM *sym = t->indirectSym;
                _ReadWriteBarrier();        // tested in a register, and read again below
                if (sym && LoptIsInductionVariable(t->dst))
                    SbvSetBit(tls_ddb4, t->indirectSym->key);
            }
        }
    }
    if (tls_ddb0->head) {
        for (BlockList *p = loop->firstBlock->predecessors; p; p = p->next)
            SbvMinus(p->block->available, tls_ddb0);
        LoptNestedInit(loop->inner, 0);
    }
}

// @ 0x10157b50 forced 0,8,9,11,12,13,14,1,7,2,3,6,4,5~/10; frame align pad; reg _t$1 edx; reg _preheader$1 ecx; reg _dst$1 ecx; reg t458 ecx; reg t467 ecx
Tuple *LoptMakeLoopCountTemp(tagLOOP *loop, tagFUNC *func)
{
    if (tls_ddf8) {
        tagBLOCK *preheader = loop->preheader;
        Tuple *end = preheader->last;
        for (Tuple *t = preheader->first->next; t != end; t = t->next) {
            if ((t->flags & 1) && t->opcode == OP_ASSIGN) {
                Tuple *dst = t->dst;
                if (dst->kind == 2) {
                    Tuple *found = LoopCount();
                    if (dst->sym == found->sym)
                        return found;
                }
            }
        }
    }
    if (TypeSize(loop->count) < 8 && (int)(*(volatile unsigned short *)&loop->count->type.half & 0xfff) == PointerSize())
        CountType().size = PointerSize();

    Tuple *count = Tuple::MakeTmpVar(CountType());
    tagSYM *sym = count->sym;
    sym->flags |= 1;
    SbvSetBit(tls_dd8c, sym->key);
    SbvSetBit(tls_de14, sym->key);
    tls_de54 = loop->preheader->last;
    SetCurrentLine(func, Tuple::FindNextInstr(loop->header->first));
    Tuple *value = LoptGenExpression(CountType(), loop->count, tls_de54, 0);
    Tuple::MakeUnary(OP_ASSIGN, CountType(), count, value, Tuple::InsertBefore, tls_de54);
    tls_ddf8 = Tuple::UseLeaf(count);
    return count;
}

