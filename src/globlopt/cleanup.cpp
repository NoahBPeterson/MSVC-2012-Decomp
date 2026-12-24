// Cleaning up a loop whose induction variables were replaced: the loop's test is given another variable that is
// already there, or the loop's copies are propagated again (globlopt.obj).
class Tuple;
struct tagBV;
struct tagFUNC;

enum tagMEMPOOL { MEMPOOL_GOPT = 9 };

class TupleType {
public:
    unsigned bits;
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    int IsCompatibleWith(TupleType other) const;
};

struct tagHSH {                             // the expression a symbol stands for
    tagHSH *next;
    unsigned long opcode;                   // 0x04
    TupleType type;
    Tuple *src;                             // 0x0c
};

struct tagSYM {
    char pad_0[0xb];
    unsigned char flags_b;                  // 0x0b
    char pad_c[0xc];
    Tuple *definition;                      // 0x18
    tagHSH *expression;                     // 0x1c
    unsigned long bit;                      // 0x20  its number in the loop's bit vectors
    char pad_24[0x16];
    unsigned short flags;                   // 0x3a  1: induction variable
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                            // 0x04
    unsigned long opcode;                   // 0x08
    unsigned char kind;                     // 0x0c  2: a temporary, 7: a constant, 0x11: a branch
    unsigned char flags;                    // 0x0d
    char pad_e[2];
    TupleType type;                         // 0x10
    char pad_14[0x10];
    tagSYM *sym;                            // 0x24
    __int64 value;                          // 0x28
    Tuple *src;                             // 0x30
    Tuple *dst;                             // 0x34
    char pad_38[4];
    Tuple *condition;                       // 0x3c

    static Tuple *FindPrevInstrBB(Tuple *t);
    static int CmpLeafs(Tuple *a, Tuple *b);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *leaf);
};

struct ExprTuple {                          // the same tuple, seen as an instruction
    char pad_0[0x25];
    unsigned char change;                   // 0x25  4: the expression has to be hashed again
    char pad_26[6];
    void *expression;                       // 0x2c
};

struct tagBLOCK {
    tagBLOCK *next;
    char pad_4[0x18];
    Tuple *first;                           // 0x1c
    Tuple *last;                            // 0x20
    char pad_24[0x30];
    tagBV *field_54;                        // 0x54
};

struct tagLOOP {
    char pad_0[0xc];
    tagBLOCK *test;                         // 0x0c  the block that tests whether the loop runs at all
    tagBLOCK *preheader;                    // 0x10
    tagBLOCK *first;                        // 0x14
    tagBLOCK *last;                         // 0x18
    char pad_1c[0x18];
    tagBV *constants;                       // 0x34
};

struct tagBV {
    void *first;
    unsigned char pool;                     // 0x04
};

#pragma pack(push, 4)
struct tagSBVNEXTPOS {
    void *node;
    unsigned __int64 remaining;
};
#pragma pack(pop)

extern __declspec(thread) tagBV *tls_dd8c;  // the induction variables
extern __declspec(thread) tagBV *tls_de08;
extern __declspec(thread) int tls_de44;
extern TupleType g_103e78fc;

tagBV *BvAllocPbv(tagMEMPOOL pool);
unsigned long SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
void SbvSetBit(tagBV *bv, unsigned long bit);
tagSYM *SymKeyToSym(unsigned long key);
unsigned char LoptIsRegionConstant(Tuple *t);
unsigned char LoptIsLoopLiveIn(Tuple *t);
void GoptUpdateAvail(Tuple *t, int inLoop);
unsigned char GoptCopyPropagation(Tuple *t);
void GoptRehashLexicalHelper(Tuple *t, unsigned char, unsigned char, unsigned char, unsigned char);
void HshAddToKillList(tagSYM *sym, tagSYM *killed);

// A branch on a condition: with condition setters, or one of the compare-and-branch opcodes.
#define IS_CONDITIONAL(t) ((t)->condition || (t)->opcode == 0x54d || \
    ((t)->opcode > 0x5bb && (t)->opcode < 0x71d && (t)->opcode != 0x627 && (t)->opcode != 0x63f && \
     (t)->opcode != 0x6ae && (t)->opcode != 0x6af))

static __forceinline unsigned char Kind(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);                       // keeps the read apart from its use: the original has it in a register
    return kind;
}

static __forceinline tagSYM *Sym(Tuple *t)
{
    __assume(t != 0);                       // each read of the symbol stands by itself in the original
    return t->sym;
}

// @ 0x10102030 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,46,47,18,19,22,23,24,25,26,20,27,28,29,30,31,32,33,21,34,43,35,36,37,38,39,40,41,42,48,49,50,51,52,44,45,63,55,53,54,56,57,58,59,64,65,66,67,68,69,70,71,72,73,74,60,61,62,75,76,80,82,77,78,79~,81/83,84,85,86,87,88,89,90,91,92,93,94,95,96; frame align pad; counts entry=1000 L3#1=100/900 L3#2=100/800 L3#3=800/0 L3#11=10/790 L5#1=10/780 L5#2=80/700 L7#1=10/690 L7#2=10/680 L7#3=670/10 L7#4=3/7 L7#5=7/0 L9#1=5/668 L9#2=5/663 L9#3=650/13 L15#1=20/13 L15#2=12/1 L20#1=5/20 L25#1=1/4 L25#2=3/1 L29#1=10/2 L41#1=300/700 L48#1=900/300 L48#2=250/50 L49#1=10/40 L57#1=100/900 L61#1=100/900 L68#1=900/300 L70#1=20/280 L72#1=20/260 L72#2=20/240 L73#1=10/230 L75#1=5/5 L81#1=1000/30 L84#1=800/300 L84#2=290/10 bi@237.0=0:0:0 bi@241.0=0:0:0 bi@277.0=0:0:0 bi@281.0=0:0:0 fill; speed off; reg _branch$1 edx; reg _src$1#2 ecx; reg _dst$1 edx; reg t980 edx; reg t981 edx; reg s1093 eax; reg k0#1 eax; reg k0#2 eax
void LoptCleanUpLoop(tagLOOP *loop, tagFUNC *)
{
    Tuple *branch = Tuple::FindPrevInstrBB(loop->test->last);
    if (branch && branch->kind == 0x11 && IS_CONDITIONAL(branch) && !(branch->flags & 8)) {
        Tuple *compare = branch->src->next->sym->definition;
        if (compare && compare->opcode == 0x53d) {
            Tuple *bottom = Tuple::FindPrevInstrBB(loop->last->last);
            if (bottom && Kind(bottom) == 0x11 && IS_CONDITIONAL(bottom)) {
                Tuple *bottomCompare = bottom->src->next->sym->definition;
                if (bottomCompare && bottomCompare->opcode == 0x53d && compare->type.IsCompatibleWith(g_103e78fc)) {
                    // A comparison with a constant: compare a variable that the loop has anyway.
                    Tuple *leaf = 0;
                    tls_de08 = loop->test->field_54;
                    for (Tuple *src = compare->src, *next; src; src = next) {
                        next = src->next;
                        if (src->kind != 7 || !src->value)
                            continue;
                        tagSBVNEXTPOS pos;
                        for (unsigned long bit = SbvNextEx(tls_de08, &pos); bit != ~0UL; bit = SbvNextEx(0, &pos)) {
                            tagHSH *expression = SymKeyToSym(bit)->expression;
                            if (expression->opcode != 0x510)
                                continue;
                            leaf = expression->src;
                            if (leaf->kind == 2 && !Tuple::CmpLeafs(src, leaf->next) && LoptIsLoopLiveIn(leaf) &&
                                (!Tuple::CmpLeafs(leaf, bottomCompare->src) ||
                                 !Tuple::CmpLeafs(leaf, bottomCompare->src->next)))
                                break;
                            leaf = 0;
                        }
                        if (leaf) {
                            leaf = Tuple::ReplaceSrc(compare, src, leaf);
                            GoptRehashLexicalHelper(compare, 0, 0, 0, 0);
                            leaf->flags |= 8;
                            break;
                        }
                    }
                }
            }
        }
    }

    if (tls_dd8c->first) {
        tagBV *available = BvAllocPbv(MEMPOOL_GOPT);
        available->pool = MEMPOOL_GOPT;
        tls_de08 = available;
        tagBLOCK *preheader = loop->preheader;
        for (Tuple *end = preheader->last, *t = preheader->first->next, *next; t != end; t = next) {
            next = t->next;
            if (t->opcode == 0x510 && LoptIsRegionConstant(t->dst)) {
                if (Kind(t->src) == 7)
                    GoptUpdateAvail(t, 0);
                else
                    SbvSetBit(loop->constants, t->dst->sym->bit);
            }
        }
        for (tagBLOCK *block = loop->first; block != loop->last->next; block = block->next)
            for (Tuple *t = block->first->next; t != block->last; t = t->next)
                if (t->flags & 1)
                    GoptUpdateAvail(t, 1);
        for (tagBLOCK *block = loop->first; block != loop->last->next; block = block->next) {
            for (Tuple *t = block->first->next; t != block->last; t = t->next)
                if (t->flags & 1)
                    GoptCopyPropagation(t);
            tls_de44 = 0;
        }

        for (tagBLOCK *block = loop->first; block != loop->last->next; block = block->next) {
            for (Tuple *t = block->first->next; t != block->last; t = t->next) {
                if (t->opcode == 0x510) {
                    Tuple *dst = t->dst;
                    if (dst->kind == 2) {
                        Tuple *src = t->src;
                        if (src->kind == 2 && (Sym(src)->flags & 1)) {
                            if (Sym(dst)->flags & 1)
                                dst->sym->flags_b |= 4;
                            else if (Sym(dst)->expression)
                                HshAddToKillList(*(tagSYM *volatile *)&src->sym, Sym(dst));  // volatile: read again, as the original does
                        }
                    }
                }
                ExprTuple *expr = (ExprTuple *)t;
                if (expr->change == 4) {
                    GoptRehashLexicalHelper(t, 1, 0, 0, 0);
                    expr->change = 0;
                } else if (t->opcode == 0x510 && !expr->expression) {
                    GoptRehashLexicalHelper(t, 1, 0, 0, 0);
                }
            }
        }
    }
}
