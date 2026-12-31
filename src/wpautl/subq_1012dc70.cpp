// @ 0x1012dc70 forced 0,1,19,20,2,3,4,8,10,11,12,16,9/5,6,7,13,14,15,17,18; reg t372 ecx; reg t359 eax; reg t371 edx; reg s448 al; reg _n$1 esi
// WpaGenRangeFromAssume from wpautl.obj (also in the 2005 compiler, wpautl.c 10c031f0):
// the range of an assume/compare pair.
#include "tuple.h"
#include <utility>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)


struct tagWPACONSTINFO {
    unsigned char kind;
    char field_1[7];
    union {
        __int64 integer;
        void *symbol;
    };
};

struct tagWPARANGEDESC {
    tagWPARANGEDESC *next;
    int field_4;
    tagWPACONSTINFO low, high;
    unsigned char flags;
    unsigned char positive : 1;
    unsigned char negative : 1;
    char field_2a[6];
};

unsigned char WpaSetRangeHelper(Tuple *, Tuple *, Tuple **, Tuple **, unsigned char *, unsigned char *);
enum tagMEMPOOL { MEMPOOL_0 };
tagWPARANGEDESC *WpaSetRangeDesc(tagWPARANGEDESC *, Tuple *, Tuple *, unsigned char, Tuple *, tagMEMPOOL);

extern const unsigned char TupCCReverse[];
extern const unsigned long RegAttrib[];

// The assertion after the read keeps the load ahead of the stores that initialise the locals below.
static __forceinline unsigned char ConditionOf(Tuple *q) { unsigned char condition = q->align; __assume(q != 0); return condition; }

static __forceinline void SetSides(tagWPARANGEDESC *d, unsigned char positive, unsigned char negative)
{
    d->negative = negative;
    d->positive = positive;
}

unsigned char __fastcall WpaGenRangeFromAssume(Tuple *t, tagWPACONSTINFO *constTab, tagWPARANGEDESC **rangeTab)
{
    Tuple *q = t->next;
    if (q != 0 && q->opcode == 0x552 && q->next != 0 && q->next->opcode == 0x58d) {
        unsigned char condition = ConditionOf(q);
        Tuple *var = t->src;
        unsigned char kind = var->kind;
        Tuple *c;
        unsigned char swapped = 0;
        Tuple *hi = 0;
        Tuple *lo = 0;
        unsigned char cc = condition;

        if (1 << kind & 0x180) {          // first is a constant
            c = var;
            var = var->next;
            if (cc != 1 && cc != 2)
                cc = TupCCReverse[cc];
        } else {
            c = var->next;
            if (!(1 << c->kind & 0x180))
                return 1;
        }
        if (WpaSetRangeHelper(c, var, &lo, &hi, &cc, &swapped)) {
            tagWPARANGEDESC *d = WpaSetRangeDesc(0, lo, hi, cc, var, MEMPOOL_0);
            SetSides(d, swapped == 0, swapped);
            if ((1 << var->kind) & 0x66) {       // register or symbol kinds
                if (var->kind == 1) {
                    Tuple *x = var->branches;
                    if (x != 0 && x->opcodeBytes[0] == 1 && (RegAttrib[x->lineAndTag] & 4) != 0)
                        return 1;
                }
                Tuple *def = var->prev;
                if (def != 0 && (unsigned)def->field_14 >> 2 != 0) {
                    unsigned n = (unsigned)def->field_14 >> 2;
                    d->next = rangeTab[n];
                    rangeTab[n] = d;
                }
            }
            return 1;
        }
    }
    return 0;
}

