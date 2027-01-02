// Loop unrolling performed while turning a do-loop into tuple form.
#include "tuple.h"
#include "symbol.h"
struct tagFUNC;
struct tagSYMBOL;
struct tagSYM;
struct UnrollInfo;


// The loop record reached from the loop tuple's field_3c.
struct UnrollInfo {
    char field_0[0xc];
    Tuple *tripStep;            // 0xc
    char field_10[0xc];
    Tuple *stride;              // 0x1c
    Tuple *iv;
    Tuple *bodyFirst;           // 0x24
    char field_28[0x2c];
    Tuple *bodyLast;            // 0x54
    char field_58[0x14];
    Tuple *inner;               // 0x6c
    char field_70[0x40];
    unsigned char field_b0;
    unsigned char canUnroll;    // 0xb1
    char field_b2[3];
    unsigned char unrolled;     // 0xb5
    char field_b6[0x22];
    unsigned unrollCount;       // 0xd8
    int field_dc;
    int field_e0;
};

static __forceinline tagSYM *SymOf(Tuple *t) { __assume(t != 0); return t->sym; }
static __forceinline __int64 ValueOf(Tuple *t) { __assume(t != 0); return t->value; }

static __forceinline unsigned char KindOf(Tuple *t) { __assume(t != 0); return t->kind; }

// @ 0x101644c0 forced 0,1,27,28,2,3,4,5,26,6,7,8,9,11,12,13,14,15,16,19,20,21,22,23,24,25,17,18/10; reg t#1 esi; reg p edi; reg src ebx; recalc k0#1 off
Tuple *__fastcall VNF_UnrollLoop(tagFUNC *func, Tuple *t)
{
    if (!((UnrollInfo *)t->field_3c)->canUnroll) {
        ((UnrollInfo *)t->field_3c)->unrollCount = 0;
        return ((UnrollInfo *)t->field_3c)->inner;
    }
    unsigned count;
    if (((UnrollInfo *)t->field_3c)->field_e0 || ((UnrollInfo *)t->field_3c)->unrolled || ((UnrollInfo *)t->field_3c)->field_b0
        || (count = ((UnrollInfo *)t->field_3c)->unrollCount) == 0 || count > 0xff) {
        ((UnrollInfo *)t->field_3c)->unrollCount = 0;
        return ((UnrollInfo *)t->field_3c)->inner;
    }

    // Copy the body `count` times behind each other; copy i reads the induction variable plus i strides.
    __int64 step = ((UnrollInfo *)t->field_3c)->stride->value;
    Tuple *first = 0;
    Tuple *last = 0;
    for (unsigned i = 1; i <= count; i++) {
        Tuple *tail;
        Tuple *copy = Tuple::CopyUniqueList(((UnrollInfo *)t->field_3c)->bodyFirst, &tail);
        if (first)
            Tuple::InsertListAfter(last, copy, 0);
        else
            first = copy;
        last = tail;
        Tuple *end = last->next;
        Tuple *next;
        for (Tuple *p = copy; p != end; p = next) {
            next = p->next;
            if (p->flags & TUPLE_IS_INSTR) {
                Tuple *nextSrc;
                for (Tuple *src = p->src; src; src = nextSrc) {
                    nextSrc = src->next;
                    if (KindOf(src) == 2 && SymOf(src)->symbol_c_symbol == ((UnrollInfo *)t->field_3c)->iv->sym->symbol_c_symbol) {
                        Tuple::ReplaceSrc(p, src,
                            Tuple::MakeTmpBinary(0x52c, src->type, src,
                                Tuple::MakeIntConst(src->type, (unsigned)step * i),
                                Tuple::InsertBefore, p)->dst);
                    }
                }
            }
        }
    }
    Tuple::InsertListAfter(((UnrollInfo *)t->field_3c)->bodyLast, first, 0);
    ((UnrollInfo *)t->field_3c)->bodyLast = last;

    // The loop now steps over count + 1 iterations. (The second constant is folded with the type of the first.)
    Tuple *stride = ((UnrollInfo *)t->field_3c)->stride;
    stride->value = Tuple::FixIval(ValueOf(stride) * (unsigned __int64)(count + 1), stride->type);
    Tuple *trip = ((UnrollInfo *)t->field_3c)->tripStep;
    trip->value = Tuple::FixIval(ValueOf(trip) * (unsigned __int64)(count + 1), stride->type);
    ((UnrollInfo *)t->field_3c)->unrolled = 1;
    return ((UnrollInfo *)t->field_3c)->inner;
}
