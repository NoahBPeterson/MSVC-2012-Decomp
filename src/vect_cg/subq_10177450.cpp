// Widen converts fed by a load: replicate the pure tree of the load's base, rebuild the
// converted value and hang the new tuples after it (vect_cg.obj).
#include "tuple.h"
#include <utility>

struct tagSYM;
struct tagBLOCK;
enum tagMEMPOOL { POOL_0 = 0 };
Tuple *__fastcall SduReplicatePureTree(tagSYM *sym, Tuple **first, Tuple **last);

// Give the tuples from `first` to `last` the field_14 of `from`.
static __forceinline void SetRange(Tuple *first, Tuple *last, Tuple *from)
{
    for (Tuple *p = first; p != last->next; p = p->next)
        p->field_14 = from->field_14;
}

// @ 0x10177450 forced 0,2,1,3; copyprop L9#1 off; spill unary; reg unary#2 edx; slot _t$1$24644 -16; slot ___$ReturnUdt$1$24645 -12
std::pair<Tuple *, Tuple *> __fastcall VECT_WidenConverts_FeedLd(Tuple *t, int n)
{
    Tuple *list, *out;
    Tuple *base = t->src->src;
    SduReplicatePureTree(base->sym, &list, &out);
    Tuple::InsertListAfter(t, list, 0);
    Tuple *tmp = out->dst;
    int width = 8;      // a variable, asserted below: with its copy kept, the original divides (idiv)
    __assume(width > 0);
    Tuple *value = Tuple::MakeIntConst(tmp->type, n / width);
    Tuple *binary = Tuple::MakeTmpBinary(0x52c, tmp->type, tmp, value, Tuple::InsertAfter, out);
    Tuple *copy = Tuple::Copy(binary->dst, POOL_0);
    Tuple::ChangeLeafType(copy, base->type);
    Tuple *indir = Tuple::MakeIndir(0x4fe, t->src->type, 0, 0, copy, 0, t->src->field_28, 0xff);
    Tuple *unary = Tuple::MakeTmpUnary(0x512, t->type, indir, Tuple::InsertAfter, binary);
    SetRange(list, out, t);
    binary->field_14 = t->field_14;
    unary->field_14 = t->field_14;
    return std::pair<Tuple *, Tuple *>(t->dst, unary->dst);
}
