// build: ltcg
// Reverse copy propagation (globopt.obj): `t = e; x = t` becomes `x = e`. GoptCanonicalize has listed the temporaries
// with several definitions; a temporary with one definition is handled where its instruction carries flag 0x40.
#include "func.h"
#include "block.h"
#include "accessors.h"
#include "context.h"
// The copy is in line here.
#define TUPLETYPE_COPY __forceinline
#include "symbol.h"

class Tuple;
struct tagSYM;
struct tagSYMINFO;
struct tagGOPTLIST;

struct tagGOPTLIST {
    tagGOPTLIST *next;
    void *item;
};

// What is recorded about a temporary with several definitions.
struct tagSYMINFO {
    char field_0[0x34];
    tagSYMINFO *nextTouched;                        // 0x34: the queue; 0: not in it, -1: its end
    char field_38[0x18];
    tagGOPTLIST *copies;                            // 0x50: other temporaries copied from this one
    char field_54[8];
    tagGOPTLIST *defs;                              // 0x5c: the instructions that assign it
    tagGOPTLIST *uses;                              // 0x60: the copies that read it
};


CHECKED_READ(kind)
CHECKED_READ(dst)
CHECKED_READ(sym)

#define END_OF_QUEUE ((tagSYMINFO *)-1)

void GoptListTerm();
unsigned char GoptQuickInstrPostDominates(Tuple *t, Tuple *def);
unsigned char GoptReferencedInFlow(Tuple *first, Tuple *last, Tuple *leaf);
unsigned char GoptEquivable(TupleType a, TupleType b);
Tuple *GoptConvertConstant(TupleType type, Tuple *t);
Tuple *RdrAddCvts(Tuple **src, TupleType type, Tuple **where);
tagSYM *SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset);
void SymFree(tagSYM *sym);

static __forceinline CContext *State()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state;
}

// It leaves EDX alone, and GoptReverseCopyProp keeps a value there.
__declspec(noinline) int MdmPutShorteningConverts()
{
    if (tlsContext.managed != 0)
        return 1;
    return tlsContext.putShorteningConverts;
}

// The operand kinds that name a symbol (1, 2).
static __forceinline int IsSymRef(Tuple *t)
{
    int mask = (1 << Read_kind(t)) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int HasDefinition(Tuple *t)
{
    return IsSymRef(t) && t->sym->definition;
}

// The integer base types (1 to 4).
static __forceinline int IsIntegerType(TupleType type)
{
    int mask = (1 << type.Base()) & 0x1e;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline void SetSizeAndBase(TupleType *type, TupleType other)
{
    type->bits ^= (type->bits ^ other.bits) & 0x1ffff;
}

static __forceinline int IsCompatible(TupleType a, TupleType b)
{
    return a.IsCompatibleWith(b);
}

static __forceinline tagSYMINFO **LinkOf(tagSYMINFO *info)
{
    tagSYMINFO **link = &info->nextTouched;
    __assume(link != 0);
    return link;
}

static __forceinline TupleType *TypeOf(Tuple *t)
{
    TupleType *type = &t->type;
    __assume(type != 0);
    return type;
}

// Whether the source can be given another type: a symbol or a constant.
static __forceinline int CanRetype(Tuple *src)
{
    unsigned char kind = src->kind;
    return kind != 0 && (kind <= 2 || (unsigned char)(kind - 6) <= 1);
}

// Whether every definition of the temporary may assign the copy's destination instead.
static __forceinline unsigned char CanReverse(tagSYMINFO *info, Tuple *copy, TupleType type)
{
    unsigned char ok = 1;
    for (tagGOPTLIST *p = info->defs; p; p = p->next) {
        Tuple *def = (Tuple *)p->item;
        if (!GoptQuickInstrPostDominates(copy, def))
            return 0;
        Tuple *next = def->next;
        if (GoptReferencedInFlow(next, copy->prev, copy->dst))
            return 0;
        if (GoptReferencedInFlow(next, copy->prev, copy->src)) {
            ok = 0;
            break;
        }
        TupleType dstType = def->dst->type;
        if (!IsCompatible(dstType, type)) {
            if (!CanRetype(def->src) || !GoptEquivable(dstType, type))
                ok = 0;
        }
        if (!ok)
            break;
    }
    return ok;
}

static __forceinline unsigned short SizeOf(const TupleType *type)
{
    return type->bits & 0xfff;
}

// The definition assigns the copy's destination, in the copy's type.
static __forceinline void RetargetDefinition(Tuple *def, Tuple *copy, TupleType type)
{
    Tuple::ReplaceDst(def, def->dst, copy->dst);
    Tuple *src = def->src;
    if (src->kind != 0) {
        if (src->kind <= 2) {
            if (IsIntegerType(def->type) && (SizeOf(&def->type) > 8 || MdmPutShorteningConverts()) &&
                SizeOf(&def->type) > SizeOf(&type)) {
                Tuple *where = def->prev;
                RdrAddCvts(&src, type, &where);
                Tuple::ReplaceSrc(def, def->src, src);
            }
            tagSYM *sym = src->sym;                 // read before the call's other arguments
            def->src->sym = SymMakeEquiv(sym, type, 0, 0);
        } else if (src->kind == 7) {
            GoptConvertConstant(type, src);
        }
    }
    src->type = type;
    def->type = type;
}

// @ 0x1015dd70 forced 0,1,2,15,16,3,4,5,6,7,8,9,10,17,18,19,20,21,22,23,24,25,41,42,43,55,56,57,63,72,73,74,75,86,87,65,66,44,45,46,47,48,58,59,60,70,49,50,51,52,35,36,37,38,39,40,11,12,26,27,28,29,30,31,61,62,13,14,32,33,34,53,54,83,84,85,76,78,81,82,79,80,77,64,67,71/68,69; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; speed off; counts entry=35261 fill L2#1=29793/22282 L5#1=12728/5482 @139=0 @140=5468 L10#1=9509/5482 @39=9495 @40=36 L15#2=14/22 L17#1=1376/15379 L46#1=150326/448287 L48#1=593294/5319 L65#1=20/640 L68#1=20/0 @137=5468 @138=593145 L21#1=1170/8325 L21#2=4026/4299 @37=9495 @38=36 L55#1=4659/0 L74#1=0/4679 L74#2=0/4679 L21#3=0/4505 L24#1=0/11559 L24#2=246/4053 L24#4=0/4053 @119=0 @120=3679 @117=3679 @118=3533 L26#1=0/3679 bi@37.0=0:0:0; reg s1331 edx; reg _srcSym$1 esi; reg t1171 eax; prio s1331 first; order 17 8 < 4
void GoptReverseCopyProp(tagFUNC *func)
{
    if (State()->tls_de34 != END_OF_QUEUE) {
        Tuple::SetInstrBlock(func);

        while (State()->tls_de34 != END_OF_QUEUE) {
            tagSYMINFO *next = State()->tls_de34;
            State()->tls_de34 = END_OF_QUEUE;
            for (;;) {
                tagSYMINFO *info = next;
                if (info == END_OF_QUEUE)
                    break;
                next = *LinkOf(info);
                // After the temporaries that are copies of this one.
                tagGOPTLIST *p = info->copies;
                while (p && !((tagSYMINFO *)p->item)->nextTouched)
                    p = p->next;
                if (p) {
                    *LinkOf(info) = State()->tls_de34;
                    State()->tls_de34 = info;
                } else {
                    if (info->uses && !info->uses->next && info->defs) {
                        Tuple *copy = (Tuple *)info->uses->item;
                        if (copy && Read_kind(copy->dst) == 2 && !HasDefinition(copy->dst) &&
                            !Tuple::QuerySideEffectHelper(copy, 1)) {
                            TupleType type = copy->type;
                            if (CanReverse(info, copy, type)) {
                                for (tagGOPTLIST *d = info->defs; d; d = d->next)
                                    RetargetDefinition((Tuple *)d->item, copy, type);
                                Tuple::Remove(copy, 0);
                            }
                        }
                    }
                    *LinkOf(info) = 0;
                    info->uses = 0;
                    info->defs = 0;
                    info->copies = 0;
                }
            }
        }

        // The temporaries with one definition.
        Tuple *last = func->graph->last->last;
        Tuple *next;
        for (Tuple *t = func->graph->first->first->next; t != last; t = next) {
            next = t->next;
            if (t->flags & 1)
                t->field_2c = 0;
            if (t->flags & 0x40) {
                t->flags &= ~0x40;
                tagSYM *sym;
                if (HasDefinition(t->dst)) {
                    sym = t->dst->sym;
                    Tuple *leaf;
                    Tuple *use = Tuple::FindUse(t, &leaf);
                    if (sym != leaf->sym)
                        continue;
                    TupleType type = leaf->type;
                    leaf = Tuple::ReplaceSrc(use, leaf, t->src);
                    leaf->type = type;
                } else {
                    if (!HasDefinition(t->src))
                        continue;
                    tagSYM *srcSym = Read_sym(t->src);
                    Tuple *def = srcSym->definition;
                    if (def->kind == 0xe)
                        continue;
                    sym = def->dst->sym;
                    if (sym != srcSym)
                        continue;
                    TupleType type = def->dst->type;
                    SetSizeAndBase(&Tuple::ReplaceDst(def, def->dst, Read_dst(t))->type, type);
                }
                Tuple::Remove(t, 0);
                if (!sym->uses_3c_p && !sym->conflicts_48_p)
                    SymFree(sym);
            }
        }
    }
    GoptListTerm();
}
