// The reader's tuple stack: take the destination of the top expression.
// build: /O2 /Oy
#include "accessors.h"

CHECKED_READ(src)
CHECKED_READ(dst)

struct tagNODE;
struct tagSYM;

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
    union { int field_3c; Tuple *condSetterList; };

    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static unsigned char QuerySideEffectHelper(Tuple *, unsigned char);
    static Tuple *MakeTmpVar(TupleType type);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *c);
    static Tuple *MakeIndir(unsigned long op, TupleType type, tagSYM *sym, long off, Tuple *a,
                            Tuple *b, unsigned int n, unsigned char cc);
    static Tuple *ReplaceDst(Tuple *t, Tuple *a, Tuple *b);
    static void InsertListAfter(Tuple *where, Tuple *list, Tuple *tail);
    static void ChangeSDSUtoSDMU(Tuple *t);
    static Tuple *Copy(Tuple *t, int pool);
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
extern const unsigned short g_1002a820[];

void __fastcall InsertBefore(Tuple *where, Tuple *t);
Tuple *RdrBitAccess(tagTUPSTACK *, TupleType);
void RdrQuestionOp(tagTUPSTACK **, Tuple *, tagNODE *, int);
void RdrTupStackPush(tagTUPSTACK **, Tuple *);
Tuple *SduReplicateDeftree(Tuple *, Tuple *, Tuple **, Tuple **);
__declspec(noreturn) void assert(const unsigned short *, int);

// Keeps the address of a memory operand in a variable of its own when computing it has side effects.
static __forceinline Tuple *FixAddress(Tuple *t, Tuple *instr)
{
    if (t->kind == 6 && Tuple::QuerySideEffectHelper(t->src, 1)) {
        Tuple *var = Tuple::MakeTmpVar(t->src->type);
        Tuple::MakeUnary(0x510, var->type, var, t->src, InsertBefore, instr);
        Tuple *indir = Tuple::MakeIndir(t->opcode, t->type, 0, 0, var, 0, t->field_28, t->field_3c);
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

static __forceinline void ReuseDefinition(Tuple *t)
{
    if (((1 << t->kind) & 6) && t->sym->definition != 0)
        Tuple::ChangeSDSUtoSDMU(t->sym->definition);
}

static __forceinline int IsUndefinedTmp(Tuple *t)
{
    return t->kind == 2 && t->sym->kind == 3 && t->sym->definition == 0;
}

// @ 0x1014a330 open 87% frame: 94% with counts entry=1000 fill and frame align on forced, the block order apart; what is left is that the original keeps `stack` and `first` in one slot (sub esp, 0xc, ours 0x14; cjoin is refused, and `stack` in an inner block moves its store down), and `lea esi, [ty]` before its test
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
                assert(g_1002a820, 0x2d45);
            t = RdrTopStackDst(s, 0, g_103ea4cc);
        } else {
            dst = t->dst;
            if (dst->kind == 6
                && (Read_src(dst) == 0 || (KindIn(Read_src(dst), 6) && Read_src(dst)->sym->definition != 0))
                && (Read_dst(dst) == 0 || (KindIn(Read_dst(dst), 6) && Read_dst(dst)->sym->definition != 0))) {
                if (t->opcode == 0x510) {
                    Tuple *src = t->src;
                    if (KindIn(src, 0x180) || (KindIn(src, 6) && !(src->operandFlags & 0x100))) {
                        ReuseDefinition(src);
                        return Tuple::Copy(src, 0);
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
