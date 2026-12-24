// build: ltcg /Ob1
#include "vect.h"
template<int Pool, class T> class UTCPoolAllocator;
template<int Pool, class T> T *Allocate();
namespace std {
    struct _Iterator_base0;
    template<class T> struct _List_simple_types;
    template<class T> class _List_val;
    template<class T, class Base> class _List_unchecked_const_iterator {
    public:
        void *node;
    };
    template<class T, class Alloc> class list {
    public:
        typedef _List_unchecked_const_iterator<_List_val<_List_simple_types<T> >, _Iterator_base0> Iterator;
        Iterator endNode;
        template<class U> void _Insert(Iterator, U);
    };
}
typedef std::list<Tuple *, UTCPoolAllocator<33, Tuple *> > IvList;
struct LoopData {
    char field_0[0xe0];
    IvList *secondary;
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first, *last;
};
struct tagSYM {
    char field_0[0x18];
    Tuple *definition;
};
class DataDependence {
    static bool DD_SecondaryIVInializedProperly(Tuple *, Tuple *);
    static Tuple *DD_SecondaryIVIncrementedProperly(Tuple *, Tuple *, Tuple **);
    static bool DD_MarkSecondaryIVCode(tagBLOCK *, Tuple *);
    static bool DD_InstrHasTwoIvs(Tuple *);
};

// @ 0x10164b30 forced 0,1,8,9,12,13,2,3,7,4,5,6,10,11; reg count ebx; speed off
bool DataDependence::DD_MarkSecondaryIVCode(tagBLOCK *block, Tuple *loop)
{
    int count = 0;
    bool created = false;
    for (Tuple *t = block->first->next; t != block->last; t = t->next) {
        if (t->opcode != 0x529)
            continue;
        if (DD_SecondaryIVInializedProperly(t, loop)) {
            Tuple *update;
            Tuple *iv = DD_SecondaryIVIncrementedProperly(t, loop, &update);
            if (iv) {
                t->field_14 = (int)loop;
                iv->field_14 = (int)loop;
                update->field_14 = (int)loop;
                LoopData *info = (LoopData *)loop->field_3c;
                if (!info->secondary) {
                    created = true;
                    info->secondary = Allocate<33, IvList>();
                }
                IvList *list = ((LoopData *)loop->field_3c)->secondary;
                list->_Insert<Tuple *const &>(list->endNode, iv);
            }
        }
        ++count;
    }
    if (!created || count >= 16)
        return false;
    return true;
}

// Accessors with an assertion, as in accessors.h: the original computes the
// kind mask and follows the links again at each use.
static __forceinline tagSYM *operandSym(Tuple *p) { __assume(p != 0); return p->sym; }
static __forceinline Tuple *operandDef(Tuple *p) { __assume(p != 0); return p->ud_link; }
static __forceinline Tuple *symDefinition(tagSYM *sym) { __assume(sym != 0); return sym->definition; }
static __forceinline VectInfo *loopInfo(Tuple *p) { __assume(p != 0); return (VectInfo *)p->field_3c; }
static __forceinline Tuple *loopIv(VectInfo *info) { __assume(info != 0); return info->iv; }
// volatile: the original loads the link three times in a row.
static __forceinline Tuple *owner(Tuple *def) { return *(Tuple *volatile *)&def->prev; }

static __forceinline unsigned char kindOf(Tuple *p)
{
    unsigned char kind = p->kind;
    __assume(p != 0);
    return kind;
}

// As in strides.cpp, keep the full-width mask result at both inlining sites.
static __forceinline int kindMask(unsigned char kind)
{
    int mask = (1u << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline Tuple *symbolDefinition(Tuple *operand)
{
    if (kindMask(kindOf(operand)) == 0)
        return 0;
    return symDefinition(operandSym(operand));
}

static __forceinline bool isIv(Tuple *operand)
{
    if (kindMask(kindOf(operand)) && !symbolDefinition(operand)) {
        Tuple *def = operandDef(operand);
        if (def && owner(def) != 0 && kindOf(owner(def)) == 0x1f &&
            def == loopIv(loopInfo(owner(def))))
            return true;
    }
    return false;
}

// @ 0x101a4c60 forced 0,1,2,15,16,3,4,5,6,7,8,9,10,11,12,13,14; reg _left$1 esi; reg _kind$1 al; reg s278 eax
bool DataDependence::DD_InstrHasTwoIvs(Tuple *t)
{
    Tuple *left = t->src;
    Tuple *right = left->next;
    if (isIv(left) && isIv(right)) return true;
    return false;
}

// The linked increment check ignores its loop argument. It looks for a
// positive step and a use of the phi in the same addition.
__declspec(noinline) Tuple *DataDependence::DD_SecondaryIVIncrementedProperly(
    Tuple *phi, Tuple *, Tuple **update)
{
    if (!((1u << phi->type.BaseType()) & 0x1e))
        return 0;
    Tuple *add = 0;
    for (Tuple *s = phi->src; s; s = s->next) {
        Tuple *store = s->ud_link ? s->ud_link->prev : 0;
        if (store && store->opcode == 0x510) {
            Tuple *def = symbolDefinition(store->src);
            if (def && def->opcode == 0x52c) {
                add = def;
                *update = store;
            }
        }
    }
    if (!add)
        return 0;
    Tuple *step = 0, *use = 0;
    for (Tuple *s = add->src; s; s = s->next) {
        if (s->kind == 7 && (s->field_2c > 0 || (!s->field_2c && s->field_28)))
            step = s;
        if (s->kind == 2 && s->ud_link && s->ud_link->prev == phi)
            use = s;
    }
    return step && use ? add : 0;
}
