// @ 0x1012dc70 open 96% regalloc: with the block order and four registers forced, 8 bytes are left, all in SetSides: the original ors the old bits into the new ones (`or cl, al`), ours the other way round; no operand swap or order line changes that, nor 30 spellings of the expression
// WpaGenRangeFromAssume from wpautl.obj (also in the 2005 compiler, wpautl.c 10c031f0):
// the range of an assume/compare pair.
#include <utility>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

class Tuple {
public:
    void *vtable;                            // 0x00
    Tuple *next;                             // 0x04
    union {
        int opcode;                          // 0x08
        unsigned char opcodeBytes[4];
    };
    unsigned char kind;                      // 0x0c
    char field_d[7];
    int field_14;                            // 0x14
    Tuple *field_18;                         // 0x18
    char field_1c[4];
    unsigned field_20;                       // 0x20
    char field_24[4];
    Tuple *field_28;                         // 0x28
    char field_2c[4];
    Tuple *src;                              // 0x30
    char field_34[8];
    unsigned char field_3c;                  // 0x3c
};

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
    unsigned char field_29;
    char field_2a[6];
};

unsigned char WpaSetRangeHelper(Tuple *, Tuple *, Tuple **, Tuple **, unsigned char *, unsigned char *);
enum tagMEMPOOL { MEMPOOL_0 };
tagWPARANGEDESC *WpaSetRangeDesc(tagWPARANGEDESC *, Tuple *, Tuple *, unsigned char, Tuple *, tagMEMPOOL);

extern const unsigned char TupCCReverse[];
extern int RegAttrib[];

// The assertion after the read keeps the load ahead of the stores that initialise the locals below.
static __forceinline unsigned char ConditionOf(Tuple *q) { unsigned char condition = q->field_3c; __assume(q != 0); return condition; }

static __forceinline void SetSides(tagWPARANGEDESC *d, unsigned char lower, unsigned char upper)
{
    unsigned char sides = ((upper & 1) * 2) | (lower & 1);
    __assume(sides < 4);
    sides |= d->field_29 & 0xfc;
    d->field_29 = sides;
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
                    Tuple *x = var->field_28;
                    if (x != 0 && x->opcodeBytes[0] == 1 && (RegAttrib[x->field_20] & 4) != 0)
                        return 1;
                }
                Tuple *def = var->field_18;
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

