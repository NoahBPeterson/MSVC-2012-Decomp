// NumCanSubstituteActualAddresses: how many of the `n` formals of an inlinee can still be replaced by the address
// of their actual argument. A formal whose use doesn't allow it loses its actual (`Formal::actual` is cleared).
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

class Tuple;

struct Formal {
    char pad_0[0x34];
    Tuple *actual;                                   // 0x34
};

struct tagSYM {
    char pad_0[8];
    unsigned char kind;                              // 0x8
    char pad_9[3];
    Formal *base;                                    // 0xc
};

class Tuple {
public:
    void *vtable;                                    // 0x0
    Tuple *next;                                     // 0x4
    int opcode;                                      // 0x8
    unsigned char kind;                              // 0xc
    unsigned char flags;                             // 0xd
    char pad_e[2];                                   // 0xe
    int type;                                        // 0x10
    int field_14;                                    // 0x14
    Tuple *prev;                                     // 0x18
    unsigned field_1c;                               // 0x1c
    char pad_20[4];                                  // 0x20
    tagSYM *sym;                                     // 0x24
    char pad_28[8];                                  // 0x28
    Tuple *src;                                      // 0x30
    Tuple *dst;                                      // 0x34
};

// The mask is kept in a local and returned by value, and the assertion follows the read of the kind: two calls
// then shift twice, each with an `and`.
static __forceinline int MaskKind(const Tuple *t, unsigned mask)
{
    unsigned char k = t->kind;
    __assume(t != 0);
    int bit = (1 << k) & mask;
    if (!bit)
        return 0;
    return bit;
}

static __forceinline unsigned char KindOf(const Tuple *t) { unsigned char k = t->kind; __assume(t != 0); return k; }
static __forceinline Tuple *ActualOf(const tagSYM *s) { return s->base->actual; }
// The barrier makes the compiler read `base` again for the store, as the original does.
static __forceinline void ClearActual(tagSYM *s) { _ReadWriteBarrier(); s->base->actual = 0; }

// @ 0x1017c9f0 forced 0,1,2,3,31,4,8,10,19,25,30,32,33,39,40,41,42,34,38,26,27,28,29,9,20,21,22,23,35,36,37,5,6,7,11,12,15/13,14,16,17,18,24; spill k0; reg label ecx; reg var ebx; reg target edx; reg dst ecx
int __fastcall NumCanSubstituteActualAddresses(Tuple *t, int n)
{
    for (t = t->next; t; t = t->next) {
        if (!(t->flags & 1))
            continue;
        for (Tuple *src = t->src; src; src = src->next) {
            if (src->kind == 3) {
                tagSYM *label = src->sym;
                if (label->kind == 5 && label->base->actual) {
                    label->base->actual = 0;
                    --n;
                }
            }
            if ((MaskKind(src, 0x1e) || MaskKind(src, 0x60)) && (src->field_1c & 0x100)) {
                tagSYM *var;
                if (src->kind == 2 && (var = src->sym)->kind == 5) {
                    if (var->base->actual) {
                        var->base->actual = 0;
                        --n;
                    }
                } else if (src->kind == 6) {
                    Tuple *addr = src->src;
                    if (addr->sym->kind == 5 && addr->sym->base->actual) {
                        _ReadWriteBarrier();
                        addr->sym->base->actual = 0;
                        --n;
                    }
                }
            } else if (src->field_1c & 0x80) {
                tagSYM *sym = src->sym;
                Tuple *a;
                if (sym->kind == 5 && (a = ActualOf(sym)) != 0 && KindOf(a) == 4) {
                    ClearActual(sym);
                    --n;
                }
            }
            if (src->kind == 2) {
                tagSYM *sym = src->sym;
                Tuple *a;
                if (sym->kind == 5 && (a = ActualOf(sym)) != 0 && src->type != a->type) {
                    ClearActual(sym);
                    --n;
                }
            }
        }
        if (t->opcode == 0x53d)
            continue;
        for (Tuple *dst = t->dst; dst; dst = dst->next) {
            if (dst->kind == 2) {
                tagSYM *target = dst->sym;
                if (target->kind == 5 && target->base->actual) {
                    target->base->actual = 0;
                    --n;
                }
            }
        }
    }
    return n;
}
