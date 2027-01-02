// Computing the number of times a loop runs, on the loop optimiser's calculator list (globlopt.obj).
#include "context.h"
// The type's constructors are forced in line here.
#define TUPLETYPE_COPY __forceinline
// noalias: as the whole-program link found, Init changes nothing but its object.
#define TUPLETYPE_INIT __declspec(noalias)
#include "tuple.h"
#include "symbol.h"

enum TyBaseType { TyInt = 1, TyUnsigned = 2 };
enum TyFEAlign { TY_ALIGN_DEFAULT = 0 };

static __forceinline bool TypesDiffer(const TupleType &a, TupleType b) { return a.bits != b.bits; }
static __forceinline unsigned short SizeOf(const TupleType *type) { return (unsigned short)(type->bits & 0xfff); }

extern TupleType g_103e7904;                // the four-byte unsigned type

void LoptCalcClear();
Tuple *SduReplicatePureTree(tagSYM *sym, Tuple **first, Tuple **last);
Tuple *RdrAddCvts(Tuple **leaf, TupleType type, Tuple **where);
Tuple *OptInstrExpr(Tuple *t);

// (limit - start [- 1] [+ step] [+ extra]) / step [+ 1], as four bytes
// @ 0x1008b4c0 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,24,25,26,27,28,29,30,31,33,34,22,23,32; frame align pad; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; counts entry=1000 L6#1=1/999 L6#2=998/1 L8#1=1/999 L10#1=1/999 L10#2=998/1 L12#1=999/1 L15#1=990/10 L19#1=999/1 L25#1=1/999 L25#2=1/998 L29#1=990/10 L30#1=1/9 L30#2=1/8 L32#1=4/4 L38#1=999/1 fill; speed off; reg _start$1 ecx; reg t661 edx; reg t679 eax; reg t678 ecx
Tuple *LoptCountCalculator(Tuple *start, Tuple *limit, Tuple *step, Tuple *extra, TupleType type,
                           unsigned char adjust, unsigned char inclusive, unsigned char addStep,
                           unsigned char exact)
{
    LoptCalcClear();
    CContext *state = &tlsContext;
    __assume(state != 0);
    Tuple *list = state->calcList;
    bool simple = !exact && !adjust && !inclusive && !addStep && !extra && start->kind == 7;
    Tuple *t = Tuple::MakeTmpBinary(0x52d, type, limit, start, Tuple::InsertBefore, list);
    if (adjust)
        t = Tuple::MakeTmpBinary(0x52d, type, t->dst, Tuple::MakeIntConst(type, 1), Tuple::InsertBefore, list);
    if (inclusive || addStep)
        t = Tuple::MakeTmpBinary(0x52c, type, t->dst, step, Tuple::InsertBefore, list);
    if (extra)
        t = Tuple::MakeTmpBinary(0x52c, type, t->dst, extra, Tuple::InsertBefore, list);
    Tuple *leaf = t->dst;
    if ((type.bits & 0x1f000) == 0x1000) {
        type = TupleType(TyUnsigned, SizeOf(&type));
        RdrAddCvts(&leaf, type, &t);
    }
    if (simple) {
        t = Tuple::MakeTmpBinary(0x52c, type, leaf, step, Tuple::InsertBefore, list);
        leaf = t->dst;
    }
    t = Tuple::MakeTmpBinary(0x534, type, leaf, step, Tuple::InsertBefore, list);
    leaf = t->dst;
    if (!simple && !exact) {
        t = Tuple::MakeTmpBinary(0x52c, type, leaf, Tuple::MakeIntConst(type, 1), Tuple::InsertBefore, list);
        leaf = t->dst;
    }
    if (TypesDiffer(type, g_103e7904)) {
        if (SizeOf(&type) > 4 && type.IsInteger()) {
            TupleType wide(TyUnsigned, SizeOf(&type));
            if (TypesDiffer(type, wide))
                RdrAddCvts(&leaf, wide, &t);
        } else {
            RdrAddCvts(&leaf, g_103e7904, &t);
        }
    }
    if (exact)
        t = Tuple::MakeTmpBinary(0x52c, g_103e7904, leaf, Tuple::MakeIntConst(g_103e7904, 1), Tuple::InsertBefore,
                                 list);
    {
        Tuple *first;
        Tuple *last;
        SduReplicatePureTree(t->dst->sym, &first, &last);
        LoptCalcClear();
        for (t = first; t;) {
            Tuple *next = t->next;
            Tuple::InsertBefore(list, t);
            t = next;
        }
    }
    t = list->prev;
    leaf = Tuple::MakeSym(0x4fc, t->dst->type, t->dst->sym);
    leaf->sym->field_18_p = 0;
    Tuple::ReplaceDst(t, t->dst, leaf);
    OptInstrExpr(t);
    return list->prev;
}
