// build: ltcg
// The updates of the induction variables that strength reduction made.
#include "accessors.h"

struct tagSYM;
struct tagBV;
struct tagGOPTLIST;
struct LoptDef;

enum tagMEMPOOL { MEMPOOL_0 = 0 };
enum TyBaseType { TY_INT = 1 };
enum TyFEAlign { TY_ALIGN_0 = 0 };

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

class TupleType {
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
public:
    union {
        unsigned bits;
        struct {
            unsigned size : 12;
            unsigned base : 5;
            unsigned align : 15;
        };
    };
    __forceinline TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned long opcode;           // 0x08
    unsigned char kind;             // 0x0c
    unsigned char field_d[3];
    TupleType type;                 // 0x10
    int field_14;
    Tuple *prev;                    // 0x18
    void *block;                    // 0x1c
    unsigned short line;            // 0x20
    unsigned short field_22;
    tagSYM *sym;                    // 0x24
    __int64 constValue;             // 0x28
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34

    typedef void (__fastcall *Insert)(Tuple *, Tuple *);
    static Tuple *MakeSym(unsigned long, TupleType, tagSYM *);
    static int CmpLeafs(Tuple *, Tuple *);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static void InsertAfter(Tuple *, Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeTmpBinary(unsigned long, TupleType, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, Insert, Tuple *);
};

// The expression that defines a symbol.
struct LoptDef {
    int field_0;
    unsigned long opcode;           // 0x04
    TupleType type;                 // 0x08
    Tuple *src;                     // 0x0c
};

struct LoptUse {
    LoptUse *next;                  // 0x00
    Tuple *t;                       // 0x04
};

struct tagSYM {
    char pad_0[0x18];
    Tuple *assign;                  // 0x18  the tuple that assigns it
    LoptDef *def;                   // 0x1c
    char pad_20[0x14];
    tagSYM *nextMade;               // 0x34  the next symbol LoptMakeIVorRC made, -1 at the end
    char pad_38[0x24];
    tagGOPTLIST *uses;              // 0x5c
};

struct tagFUNC {
    char pad_0[0x48];
    int firstLine;                  // 0x48
};

struct LoptState {
    char pad_120[0xdcb0 - 0x120];
    unsigned absoluteLine;          // 0xdcb0
    char pad_dcb4[8];
    unsigned line;                  // 0xdcbc
    char pad_dcc0[0x110];
    tagSYM *firstMade;              // 0xddd0
    char pad_ddd4[0x80];
    Tuple *insertPoint;             // 0xde54
};
extern __declspec(thread) LoptState tls_120;

extern const unsigned short *g_10027c60;    // the name of the source file
__declspec(noreturn) void assert(const unsigned short *file, int line);

unsigned char LoptIsInductionVariable(Tuple *t);
Tuple *LoptGenExpression(TupleType type, Tuple *t, Tuple *where, unsigned char flag);
Tuple *LoptMakeIVorRC(TupleType type, unsigned long op, Tuple *a, Tuple *b);
Tuple *LoptForceSrcType(unsigned long op, Tuple *t, TupleType type);
tagGOPTLIST *GoptListPush(tagGOPTLIST *list, void *item);
tagSYM *HshEnterAssign(Tuple *t, unsigned char flag);
void ChangeLeafType(Tuple *t, TupleType type);

// Here for the register it leaves alone; src/globlopt/opcode.cpp has the matched copy.
__declspec(noinline) unsigned long LoptTranslateOpcode(unsigned long op)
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

// Checked reads: the assertion keeps each read a value of its own (docs/codegen.md, *Reading fields*).
CHECKED_READ(opcode)
CHECKED_READ(kind)
CHECKED_READ(src)
CHECKED_READ(line)
CHECKED_READ(assign)
CHECKED_READ(def)

static __forceinline unsigned long OpcodeOf(Tuple *t)
{
    unsigned long opcode = t->opcode;
    __assume(t != 0);
    return opcode;
}

static __forceinline unsigned BaseOf(Tuple *t)
{
    unsigned base = t->type.base;
    __assume(t != 0);
    return base;
}

static __forceinline int IsSymLeaf(Tuple *t)
{
    int mask = (1 << Read_kind(t)) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline bool DefOf(Tuple *t)
{
    return IsSymLeaf(t) && t->sym->def;
}

static __forceinline Tuple *SrcOf(Tuple *t)
{
    Tuple *src = t->src;
    __assume(t != 0);
    return src;
}

static __forceinline bool HasAssign(Tuple *t)
{
    return IsSymLeaf(SrcOf(t)) && SrcOf(t)->sym->assign;
}

// The state's address is a value of its own here: the load comes before the arguments that are built on the stack.
static __forceinline Tuple *InsertPoint()
{
    LoptState *state = &tls_120;
    __assume(state != 0);
    return state->insertPoint;
}

static __forceinline void SetLine(tagFUNC *func, Tuple *where)
{
    tls_120.line = Read_line(where);
    _ReadWriteBarrier();
    unsigned short line = Read_line(where);
    if (line)
        tls_120.absoluteLine = func->firstLine + line;
}

// @ 0x1015e410 open 93% regalloc: closer than the figure says: with `step` not volatile and the lines of docs/forced/1015e410.txt (a guessed profile, padding, registers) only two places differ besides stack slots and block order. In the join after the three ways to make `assign` the original loads `step` back into ebx after the call of GoptListPush and ours before it, and in the case 0x514 the original pushes `step` from its slot. Both follow if ebx is taken by `assign` when `step` gets its register (reg _assign$1 ebx shows it), but the original has `assign` in edi. A GoptListPush of its own in each branch moves the reload behind the call but loses the shared tail; helpers around it, the order of the cases and the counts change nothing
void LoptInsertIVUpdates(tagFUNC *func, unsigned short line)
{
    for (tagSYM *sym = tls_120.firstMade; sym != (tagSYM *)-1; sym = sym->nextMade) {
        tls_120.line = line;
        if (line)
            tls_120.absoluteLine = func->firstLine + line;
        LoptDef *made = sym->def;
        TupleType type = made->type;
        unsigned long op = LoptTranslateOpcode(made->opcode);
        // volatile stands in for the registers the profile gave: the original has it in ebx and in its slot at once.
        Tuple *volatile step = made->src;
        Tuple *base;
        if (LoptIsInductionVariable(step) || op == 0x514 || op == 0x52d) {
            base = step;
            step = step->next;
        } else {
            base = step->next;
        }

        Tuple *iv = Tuple::MakeSym(0x4fc, type, sym);
        Tuple *expr = LoptGenExpression(type, base, InsertPoint(), 0);
        Tuple *value;
        if (op == 0x514) {
            value = Tuple::MakeTmpUnary(0x514, type, expr, Tuple::InsertBefore, tls_120.insertPoint);
        } else {
            Tuple *other = LoptGenExpression(type, step, InsertPoint(), 0);
            value = Tuple::MakeTmpBinary(op, type, expr, other, Tuple::InsertBefore, tls_120.insertPoint);
        }
        Tuple::MakeUnary(0x510, type, iv, value->dst, Tuple::InsertBefore, tls_120.insertPoint);

        for (LoptUse *use = base->kind == 2 ? (LoptUse *)base->sym->uses : 0; use; use = use->next) {
            Tuple *t = use->t;
            type.base = BaseOf(t);
            iv = Tuple::Copy(iv, MEMPOOL_0);
            iv->type = type;
            Tuple *where = t;
            if ((Read_opcode(t) == 0x52c || Read_opcode(t) == 0x52d) && t->next->opcode == 0x510
                && !Tuple::CmpLeafs(t->dst, t->next->src) && !Tuple::CmpLeafs(t->next->dst, t->src))
                where = t->next;
            SetLine(func, where);

            Tuple *src, *assign, *made, *a, *d;
            unsigned long inner;
            bool distribute;
            if (OpcodeOf(t) == 0x510 && (src = t->src, IsSymLeaf(src)) && DefOf(src)) {
                LoptDef *def = Read_def(src->sym);
                inner = def->opcode;
                switch (inner) {
                case 0x514:
                case 0x53b:
                case 0x53c:
                    made = LoptMakeIVorRC(type, op, src, step);
                    assign = Tuple::MakeUnary(0x510, type, iv, made, Tuple::InsertAfter, where);
                    HshEnterAssign(assign, 1);
                    distribute = false;
                    break;
                case 0x539:
                case 0x53a:
                    inner = LoptTranslateOpcode(inner);
                case 0x52c:
                case 0x52d:
                    d = def->src;
                    if (LoptIsInductionVariable(d) || inner == 0x52d) {
                        a = d;
                        d = d->next;
                    } else {
                        a = d->next;
                    }
                    distribute = true;
                    break;
                default:
                    assert(g_10027c60, 0x1175);
                }
            } else if (OpcodeOf(t) == 0x510 && HasAssign(t)) {
                Tuple *old = Read_assign(Read_src(t)->sym);
                inner = old->opcode;
                a = LoptForceSrcType(op, Read_src(old), type);
                d = LoptForceSrcType(op, Read_src(old)->next, type);
                distribute = true;
            } else if (OpcodeOf(t) == 0x52c || OpcodeOf(t) == 0x52d) {
                LoptDef *def = t->dst->sym->def;
                d = def->src;
                inner = def->opcode;
                if (LoptIsInductionVariable(d)) {
                    a = d;
                    d = d->next;
                } else {
                    a = d->next;
                }
                distribute = true;
            } else if (OpcodeOf(t) == 0x510) {
                a = LoptForceSrcType(op, t->src, type);
                made = LoptMakeIVorRC(type, op, a, step);
                assign = Tuple::MakeUnary(0x510, type, iv, made, Tuple::InsertAfter, where);
                HshEnterAssign(assign, 1);
                distribute = false;
            } else {
                assert(g_10027c60, 0x119e);
            }
            if (distribute) {
                made = LoptMakeIVorRC(type, op, a, step);
                if (op == 0x52e) {
                    d = LoptMakeIVorRC(type, 0x52e, d, step);
                } else if (op == 0x514) {
                    if ((d->type.bits & 0x1f000) == 0x2000)
                        ChangeLeafType(d, TupleType(TY_INT, (unsigned short)d->type.bits & 0xfff, TY_ALIGN_0));
                    d = LoptMakeIVorRC(type, 0x514, d, step);
                }
                made = Tuple::MakeTmpBinary(inner, type, made, d, Tuple::InsertAfter, where);
                assign = Tuple::MakeUnary(0x510, type, iv, made->dst, Tuple::InsertAfter, made);
            }
            sym->uses = GoptListPush(sym->uses, assign);
        }
    }
}
