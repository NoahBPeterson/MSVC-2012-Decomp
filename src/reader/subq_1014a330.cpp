// The reader's tuple stack: take the destination of the top expression.
// build: /O2 /Oy /Zc:wchar_t-
#include "accessors.h"

CHECKED_READ(src)
CHECKED_READ(dst)

struct tagNODE;
struct tagSYM;

enum tagMEMPOOL { MEMPOOL_ZERO };
class Tuple;

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    union { Tuple *prev; Tuple *ud_link; };
    union { void *block; unsigned operandFlags; };
    unsigned short line;
    unsigned short field_22;
    union { int field_24; tagSYM *sym; };
    union { int field_28; tagSYM *reg; };
    union { int field_2c; tagSYM *indirectSym; Tuple *parameters; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    union { int field_3c; unsigned char align; Tuple *condSetterList; };

    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static unsigned char QuerySideEffectHelper(Tuple *, unsigned char);
    static Tuple *MakeTmpVar(TupleType type);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *c);
    static Tuple *MakeIndir(unsigned long op, TupleType type, tagSYM *sym, long off, Tuple *a,
                            Tuple *b, unsigned int n, unsigned char cc);
    static Tuple *ReplaceDst(Tuple *t, Tuple *a, Tuple *b);
    static void InsertBefore(Tuple *where, Tuple *t);
    static void InsertListAfter(Tuple *where, Tuple *list, Tuple *tail);
    static void ChangeSDSUtoSDMU(Tuple *t);
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
};

struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[15];
    Tuple *definition;
};

struct tagTUPSTACK {
    tagTUPSTACK *next;
    void *held;
    Tuple *top;
    unsigned short flags;
    unsigned short field_e;
    tagTUPSTACK *prelist;
    tagTUPSTACK *postlist;
    int field_1c;
    int field_20;
    int field_24;
    int field_28;
    int field_2c;
    Tuple *field_30;
    int field_34;
    void *field_38;
    int field_3c;
};

extern TupleType g_103ea4cc;
extern TupleType g_103ea4bc;

Tuple *RdrBitAccess(tagTUPSTACK *, TupleType);
// noalias on these three: they get addresses of locals and do not keep them, which the original's link saw from their
// bodies (src/reader/subq_10112720.cpp, stack_push.cpp and src/sdsu/savant_b187.cpp). `stack`, `src` and `first` below
// then share one stack slot.
__declspec(noalias) void RdrQuestionOp(tagTUPSTACK **, Tuple *, tagNODE *, int);
__declspec(noalias) void RdrTupStackPush(tagTUPSTACK **, Tuple *);
__declspec(noalias) Tuple *SduReplicateDeftree(Tuple *, Tuple *, Tuple **, Tuple **);
__declspec(noreturn) void assert(const unsigned short *, int);

// The alignment is a byte of its own: the original stores it to the stack and pushes it from there.
static __forceinline unsigned char AlignOf(Tuple *t)
{
    unsigned char align = t->align;
    __assume(t != 0);
    return align;
}

// Keeps the address of a memory operand in a variable of its own when computing it has side effects.
static __forceinline Tuple *FixAddress(Tuple *t, Tuple *instr)
{
    if (t->kind == 6 && Tuple::QuerySideEffectHelper(t->src, 1)) {
        Tuple *var = Tuple::MakeTmpVar(t->src->type);
        Tuple::MakeUnary(0x510, var->type, var, t->src, Tuple::InsertBefore, instr);
        Tuple *indir = Tuple::MakeIndir(t->opcode, t->type, 0, 0, var, 0, t->field_28, AlignOf(t));
        Tuple::ReplaceDst(instr, t, indir);
        return indir;
    }
    return t;
}

// The kind tests keep their mask in a local: the original has `and`, not `test`.
static __forceinline int KindIn(Tuple *t, int kinds)
{
    unsigned char kind = t->kind;
    __assume(kind < 32);
    int mask = (1 << kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int IsUndefinedTmp(Tuple *t)
{
    return t->kind == 2 && t->sym->kind == 3 && t->sym->definition == 0;
}

// @ 0x1014a330 forced 0,5,6,7,12,17,18,13,14,19,8,9,10,2,3,4,20,21,31,25,28,29,42,43,38,39,40,41,15,16,44,33,35,47,36,32,22,23,48,49,50,46,30,37/1,26,27,34,45~,24,11; counts entry=1000000 fill L32#1=1/999 L32#2=1/999; frame align on; reg s950 esi; crossjump L17#1 off
Tuple *__fastcall RdrTopStackDst(tagTUPSTACK *s, int noQuestion, TupleType ty)
{
    Tuple *t;                                           // the top instruction, then the result
    Tuple *dst;
    tagTUPSTACK *stack = s;

    s->flags &= ~0xa0;
    if (s->flags & 4) {
        RdrBitAccess(s, s->top->type);
        t = RdrTopStackDst(s, 0, g_103ea4cc);
    } else {
        t = s->top;
        if (KindIn(t, 0xffe)) {
            s->top = t->prev;
            t->prev = 0;
            s->top->next = 0;
        } else if ((s->flags & 1) || (noQuestion == 0 && t->opcode == 0x53d)) {
            TupleType type = ty.bits == g_103ea4cc.bits || !((1 << ty.BaseType()) & 0x1e) ? g_103ea4bc : ty;
            RdrTupStackPush(&stack, Tuple::MakeIntConst(type, 1));
            RdrTupStackPush(&stack, Tuple::MakeIntConst(type, 0));
            RdrQuestionOp(&stack, 0, 0, 0);
            if (stack != s)
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\reader.c", 0x2d45);
            t = RdrTopStackDst(s, 0, g_103ea4cc);
        } else {
            dst = t->dst;
            if (dst->kind == 6
                && (Read_src(dst) == 0 || (KindIn(Read_src(dst), 6) && Read_src(dst)->sym->definition != 0))
                && (Read_dst(dst) == 0 || (KindIn(Read_dst(dst), 6) && Read_dst(dst)->sym->definition != 0))) {
                if (t->opcode == 0x510) {
                    Tuple *src = t->src;
                    if (KindIn(src, 0x180) || (KindIn(src, 6) && !(src->operandFlags & 0x100))) {
                        if (((1 << src->kind) & 6) && src->sym->definition != 0)
                            Tuple::ChangeSDSUtoSDMU(src->sym->definition);
                        return Tuple::Copy(src, MEMPOOL_ZERO);
                    }
                }
                Tuple *first, *last;
                t = SduReplicateDeftree(dst, t, &first, &last);
                if (IsUndefinedTmp(t) || (t->kind == 6 && IsUndefinedTmp(t->src))) {
                    Tuple::InsertListAfter(s->top->prev, first, 0);
                } else {
                    Tuple::InsertListAfter(s->top, first, 0);
                    s->top = last;
                }
            } else {
                t = FixAddress(dst, t);
            }
        }
    }
    return t;
}
