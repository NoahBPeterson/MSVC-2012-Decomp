// build: ltcg /Zc:wchar_t-
// The updates of the induction variables that strength reduction made.
#include "func.h"
#include "accessors.h"
#include "context.h"
// The copy is in line here.
#define TUPLETYPE_COPY __forceinline
#include "symbol.h"

struct tagSYM;
struct tagBV;
struct tagGOPTLIST;
struct LoptDef;

enum tagMEMPOOL { MEMPOOL_0 = 0 };
enum TyBaseType { TY_INT = 1 };
enum TyFEAlign { TY_ALIGN_0 = 0 };

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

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

__declspec(noreturn) void assert(const unsigned short *file, int line);

unsigned char LoptIsInductionVariable(Tuple *t);
Tuple *LoptGenExpression(TupleType type, Tuple *t, Tuple *where, unsigned char flag);
Tuple *LoptMakeIVorRC(TupleType type, unsigned long op, Tuple *a, Tuple *b);
Tuple *LoptForceSrcType(unsigned long op, Tuple *t, TupleType type);
tagGOPTLIST *GoptListPush(tagGOPTLIST *list, void *item);
tagSYM *HshEnterAssign(Tuple *t, unsigned char flag);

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
CHECKED_READ(field_1c_p)

static __forceinline unsigned long OpcodeOf(Tuple *t)
{
    unsigned long opcode = t->opcode;
    __assume(t != 0);
    return opcode;
}

static __forceinline unsigned BaseOf(Tuple *t)
{
    unsigned base = t->type.baseBits;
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
    return IsSymLeaf(t) && t->sym->field_1c_p;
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
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state->initializerPlace;
}

static __forceinline void SetLine(tagFUNC *func, Tuple *where)
{
    ((unsigned &)tlsContext.line) = Read_line(where);
    _ReadWriteBarrier();
    unsigned short line = Read_line(where);
    if (line)
        ((unsigned &)tlsContext.sourceLine) = func->firstLine + line;
}

// @ 0x1015e410 forced 0,1,2,3,4,6,7,27,9,10,11,12,29,30,14,15,16,17,18,19,20,21,57,58,35,36,52,39,40,41,25,26,23,37,38,46,47,48,69,71,5,44,45,24,28,22,31,33,34,13,42,43,73,8,53,64,54,65,32,62,63,51,55,56,70,74,60/49,66,67,59,50,68,72,61; speed off; frame align pad; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; counts entry=2095 fill L43#1=603/4361 L43#2=0/4361 L80#1=55/548; reg _value$1 ecx; reg _line$1 edx; reg t1241 eax; prio s1455 last
void LoptInsertIVUpdates(tagFUNC *func, unsigned short line)
{
    for (tagSYM *sym = tlsContext.tls_ddd0; sym != (tagSYM *)-1; sym = sym->nextMade) {
        ((unsigned &)tlsContext.line) = line;
        if (line)
            ((unsigned &)tlsContext.sourceLine) = func->firstLine + line;
        LoptDef *made = (LoptDef *)sym->field_1c_p;
        TupleType type = made->type;
        unsigned long op = LoptTranslateOpcode(made->opcode);
        Tuple *step = made->src;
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
            value = Tuple::MakeTmpUnary(0x514, type, expr, Tuple::InsertBefore, tlsContext.initializerPlace);
        } else {
            Tuple *other = LoptGenExpression(type, step, InsertPoint(), 0);
            value = Tuple::MakeTmpBinary(op, type, expr, other, Tuple::InsertBefore, tlsContext.initializerPlace);
        }
        Tuple::MakeUnary(0x510, type, iv, value->dst, Tuple::InsertBefore, tlsContext.initializerPlace);

        for (LoptUse *use = base->kind == 2 ? (LoptUse *)base->sym->uses_5c : 0; use; use = use->next) {
            Tuple *t = use->t;
            type.baseBits = BaseOf(t);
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
                LoptDef *def = (LoptDef *)Read_field_1c_p(src->sym);
                inner = def->opcode;
                switch (inner) {
                case 0x514:
                case 0x53b:
                case 0x53c:
                    made = LoptMakeIVorRC(type, op, src, step);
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
                    assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\globlopt.c", 0x1175);
                }
            } else if (OpcodeOf(t) == 0x510 && HasAssign(t)) {
                Tuple *old = Read_assign(Read_src(t)->sym);
                inner = old->opcode;
                a = LoptForceSrcType(op, Read_src(old), type);
                d = LoptForceSrcType(op, Read_src(old)->next, type);
                distribute = true;
            } else if (OpcodeOf(t) == 0x52c || OpcodeOf(t) == 0x52d) {
                LoptDef *def = (LoptDef *)t->dst->sym->field_1c_p;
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
                distribute = false;
            } else {
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\globlopt.c", 0x119e);
            }
            if (distribute) {
                made = LoptMakeIVorRC(type, op, a, step);
                if (op == 0x52e) {
                    d = LoptMakeIVorRC(type, 0x52e, d, step);
                } else if (op == 0x514) {
                    if ((d->type.bits & 0x1f000) == 0x2000)
                        Tuple::ChangeLeafType(d, TupleType(TY_INT, (unsigned short)d->type.bits & 0xfff, TY_ALIGN_0));
                    d = LoptMakeIVorRC(type, 0x514, d, step);
                }
                made = Tuple::MakeTmpBinary(inner, type, made, d, Tuple::InsertAfter, where);
                assign = Tuple::MakeUnary(0x510, type, iv, made->dst, Tuple::InsertAfter, made);
            } else {
                assign = Tuple::MakeUnary(0x510, type, iv, made, Tuple::InsertAfter, where);
                HshEnterAssign(assign, 1);
            }
            sym->uses_5c = GoptListPush(sym->uses_5c, assign);
        }
    }
}
