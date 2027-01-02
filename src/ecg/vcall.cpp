// build: ltcg
// Whole-program virtual call specialization.
#include "func.h"
#include "context.h"
#include "fesymbol.h"
#include "symbol.h"
#include "tuple.h"
struct tagPROBEINFO;

// The assertions keep c2 from merging the reads.
static __forceinline unsigned SymbolStorage(tagSYMBOL *sym) { unsigned s = sym->storage_3f_1; __assume(sym != 0); return s; }
static __forceinline tagSYMBOL *SymSymbol(tagSYM *sym) { __assume(sym->root != 0); return sym->root->symbol; }
static __forceinline Tuple *SymDefinition(tagSYM *sym) { __assume(sym != 0); return sym->definition; }
static __forceinline bool HasDef(Tuple *t) { return t->isSymbol() && SymDefinition(t->sym); }
static __forceinline bool Unnamed(Tuple *t)
{
    return t->isSymbol() && SymSymbol(t->sym) && SymSymbol(t->sym)->kind == 1 &&
        SymbolStorage(SymSymbol(t->sym)) == 1 && !SymSymbol(t->sym)->name;
}

enum tagMEMPOOL { PoolZero };
typedef void (__fastcall *Insert)(Tuple *, Tuple *);
tagSYMBOL *newlabel();
unsigned long MapOpcode(unsigned long);
void SymPromoteTmpvar(tagSYM *, int);

// A copy of the one in src/sym/setdef.cpp: the caller relies on it leaving edx alone.
__declspec(noinline) void SymSetSyDef(tagSYM *sym, Tuple *def)
{
    for (tagSYM *s = sym->root; s; s = s->nextEquiv)
        if (s == sym || (s->offset < sym->size + sym->offset && sym->offset < s->size + s->offset))
            s->definition = def;
}

Tuple *SduTreeTop(Tuple *);
Tuple *SduTreeRoot(Tuple *);
Tuple *SduMoveExpr(Tuple *);

extern TupleType g_103e72b4;

// As the original's, it does not read its second argument, so the call does not pass one.
__declspec(noinline) void Tuple::Remove(Tuple *tuple, int)
{
    tuple->prev->next = tuple->next;
    tuple->next->prev = tuple->prev;
    Free(tuple);
}

// Not a function of the original: other code of c2 takes the address of this block. Without it the link knows that no
// pointer reaches field_f704, and moves reads of the tuple over the store.
void UseThreadBlock(CContext *);
void TakeAddress() { UseThreadBlock(&tlsContext); }
void SduRemoveTree(Tuple *);

static __forceinline Tuple *copyArg(Tuple *arg, TupleType type, Tuple *src, Tuple *where)
{
    if (!type.isBlock())
        return Tuple::MakeTmpUnary(0x50d, type, src, Tuple::InsertBefore, where);
    Tuple *copy = Tuple::MakeMbUnary(0x524, type, Tuple::MakeTmpReg(type), src,
                                     Tuple::MakeIntConst(g_103e72b4, (int)arg->type.Size()),
                                     Tuple::InsertBefore, where);
    copy->dst->sym->definition = copy;
    return copy;
}

static __forceinline Tuple *assign(TupleType type, Tuple *dst, Tuple *src, Insert insert, Tuple *where)
{
    if (!type.isBlock())
        return Tuple::MakeUnary(0x510, type, dst, src, insert, where);
    return Tuple::MakeMbUnary(0x525, type, dst, src,
                              Tuple::MakeIntConst(g_103e72b4, (int)src->type.Size()), insert, where);
}

static __forceinline void saveResult(Tuple *call, Tuple *result, TupleType type, Insert insert, Tuple *where)
{
    Tuple::AppendDst(call, Tuple::MakeTmpReg(type));
    call->dst->sym->definition = call;
    if (!type.isBlock())
        Tuple::MakeUnary(0x510, type, result, call->dst, insert, where);
    else
        Tuple::MakeMbUnary(0x525, type, result, call->dst,
                           Tuple::MakeIntConst(g_103e72b4, (int)result->type.Size()), insert, where);
}

// @ 0x101c1160 exact
void __fastcall LTCGInsertVCallCheck(tagFUNC *func, Tuple *call, tagSYMBOL *sym, int split, int unconditional)
{
    void *saved = ((void *&)tlsContext.funcSymtab);
    ((void *&)tlsContext.funcSymtab) = func->symtab;
    Tuple *target = call->src;
    Tuple::UnlinkSrc(call, target);
    TupleType type = target->type;
    Tuple *where, *join;
    if (split) {
        where = call;
        join = Tuple::MakeLabel(newlabel());
        for (Tuple *arg = call->src; arg; arg = arg->next) {
            if (HasDef(arg)) {
                Tuple *def = SymDefinition(arg->sym);
                Tuple::ChangeSDSUtoSDMU(def);
                if (def->opcode_u32 == 0x50d)
                    def->opcode_u32 = MapOpcode(0x510);
                else {
                    def->opcode_u32 = MapOpcode(0x525);
                    tagSYM *variable = def->dst->sym;
                    SymPromoteTmpvar(variable, 0);
                }
            }
        }
        target = Tuple::MakeUnary(0x510, type, Tuple::MakeTmpVar(type), target,
                                  Tuple::InsertBefore, call)->dst;
    } else {
        where = SduTreeTop(call)->next;
        join = Tuple::FindNext(call, 0x1a);
    }

    Tuple *result = 0, *original = 0, *store = 0;
    TupleType resultType;
    if (call->dst) {
        if (HasDef(call->dst)) {
            original = call->dst;
            Tuple::UnlinkDst(call, original);
            if (split) {
                resultType = original->type;
                result = Tuple::MakeTmpVar(resultType);
            } else {
                store = call->next;
                result = store->dst;
                resultType = result->type;
            }
        } else {
            result = call->dst;
            resultType = result->type;
            Tuple::UnlinkDst(call, result);
        }
    }

    Tuple *address = Tuple::MakeCodeAddr(0x505, sym);
    Tuple *fallback = Tuple::MakeLabel(newlabel());
    if (!unconditional) {
        Tuple *cmp = Tuple::MakeTmpCompare(0x53d, type, target, address, Tuple::InsertBefore, where);
        Tuple::MakeBranch(0x546, 2, fallback, cmp->dst, cmp, Tuple::InsertBefore, where);
    }
    Tuple *direct = Tuple::Copy(call, PoolZero);
    Tuple::InsertSrc1(direct, Tuple::UseLeaf(address));
    Tuple::InsertBefore(where, direct);

    Tuple *insert = direct;
    for (Tuple *arg = direct->src->next; arg; ) {
        Tuple *next = arg->next;
        if ((arg->isSymbol() && arg->sym->kind == 3) || Unnamed(arg)) {
            TupleType type = arg->type;
            Tuple *src = HasDef(arg) ? SymDefinition(arg->sym)->src : arg;
            insert = copyArg(arg, type, src, insert);
            Tuple::ReplaceSrc(direct, arg, insert->dst);
        }
        arg = next;
    }
    if (result)
        saveResult(direct, result, resultType, Tuple::InsertBefore, where);
    Tuple::MakeBranch(0x547, 0, join, 0, 0, Tuple::InsertBefore, where);
    Tuple::InsertBefore(where, fallback);
    if (split)
        Tuple::InsertAfter(where, join);

    if (unconditional) {
        SduRemoveTree(call);
        if (store)
            Tuple::Remove(store, 0);
    } else {
        Tuple::InsertSrc1(call, Tuple::UseLeaf(target));

        if (split) {
            insert = where;
            for (Tuple *arg = call->src->next; arg; ) {
                Tuple *next = arg->next;
                if ((arg->isSymbol() && arg->sym->kind == 3 && !SymDefinition(arg->sym)) || Unnamed(arg)) {
                    insert = copyArg(arg, arg->type, arg, insert);
                    Tuple::ReplaceSrc(call, arg, insert->dst);
                }
                arg = next;
            }
            if (result)
                saveResult(call, result, resultType, Tuple::InsertAfter, where);
            if (original) {
                Tuple *def = assign(resultType, original, result, Tuple::InsertAfter, join);
                SymSetSyDef(original->sym, def);
                SduMoveExpr(SduTreeRoot(def));
            }
        } else if (original)
            Tuple::AppendDst(call, original);
    }
    ((void *&)tlsContext.funcSymtab) = saved;
}
