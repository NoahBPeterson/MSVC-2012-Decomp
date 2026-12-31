// Whether a leaf keeps its value throughout a loop (lur.obj), and what stands in the way.
#include "symbol.h"
#include "tuple.h"
#include "context.h"
enum LUR_ANALYSIS_RESULT { LUR_OK = 0, LUR_KILLED = 0x1d, LUR_MAY_CHANGE = 0x1e };

struct SymbolInfo {
    unsigned char field_0[0x10];
    int field_10;                   // 0x10
};



struct tagBLOCK {
    tagBLOCK *next;                 // 0x00
    unsigned char field_4[0x18];
    Tuple *first;                   // 0x1c
    Tuple *last;                    // 0x20
};

struct tagLOOP {
    unsigned char field_0[0x14];
    tagBLOCK *head;                 // 0x14
    tagBLOCK *tail;                 // 0x18
};

class ValidateNoWorkerWrite;
template<class T, class Validate> class AccessControlled {
public:
    T value;
};
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;

int LurStillInLoop(tagLOOP *loop, Tuple *t);
int ItfPartialInterf(Tuple *a, Tuple *b);

// volatile: the original reads the storage class again for every comparison.
static __forceinline int IsRegisterSymbol(tagSYM *sym)
{
    volatile unsigned char *storage = &sym->storage;
    if (sym->base->field_10)
        return 0;
    if (*storage == 4 || *storage == 5 || *storage == 3 || *storage == 6)
        return !(sym->flags & 2) || !(sym->field_a & 0x80);
    return 0;
}

static __forceinline int IsRegisterLeaf(Tuple *t, unsigned char kind)
{
    if (NoCodeGenPass.value)
        return kind == 1 || (kind == 2 && (t->sym->flags_44 & 4));
    return kind == 1 || (kind == 2 && IsRegisterSymbol(t->sym));
}

static __forceinline int KindIn(unsigned char kind, int set)
{
    __assume(kind <= 0x1f);
    int mask = 1 << kind;
    mask &= set;
    __assume(mask >= 0);
    return mask;
}

// @ 0x1008a220 forced 0,1,6,7,8,9,13,15,16,17,42,43,11,12,18,19,22,23,24,26,27,28,29,10,20,21,25,30,31,34,35,36,37,38,32,33,39,40,41,14/2,3,4,5; cse L13#1 off; cse L13#2 off; cse L13#3 off; cse L13#4 off
int LurTupIsRegionConstWithAnalysis(tagLOOP *loop, Tuple *t, LUR_ANALYSIS_RESULT *result, Tuple **where)
{
    *result = LUR_OK;
    *where = 0;
    unsigned char kind = t->kind;
    if (KindIn(t->kind, 0x180))
        return 1;
    if (IsRegisterLeaf(t, kind)) {
        Tuple *def = t->prev;
        // volatile: the original reads the definition's link again for the call.
        if (def && *(Tuple *volatile *)&def->prev && !LurStillInLoop(loop, def->prev))
            return 1;
    }
    bool known = !(KindIn(kind, 6) && t->sym->field_18_p) && KindIn(kind, 6);
    CContext *state = &tlsContext;
    __assume(state != 0);
    if (!((unsigned char &)state->tls_f5ae))
        known = known && !(t->sym->flags & 2);
    if (!known) {
        *result = LUR_MAY_CHANGE;
        return 0;
    }
    tagBLOCK *b = loop->head;
    for (tagBLOCK *end = loop->tail->next; b != end; b = b->next) {
        for (Tuple *i = b->first->next; i != b->last; i = i->next) {
            if (!(i->flags & 1))
                continue;
            for (Tuple *d = i->dst; d; d = d->next) {
                if (ItfPartialInterf(d, t)) {
                    *result = LUR_KILLED;
                    *where = i;
                    return 0;
                }
            }
        }
    }
    return 1;
}
