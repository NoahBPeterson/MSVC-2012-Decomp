// Loop unrolling performed while turning a do-loop into tuple form.
struct tagFUNC;
struct tagSYMBOL;
struct tagSYM;
struct UnrollInfo;

enum { TUPLE_IS_INSTR = 1 };

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    char field_e[2];
    TupleType type;             // 0x10
    char field_14[0x10];
    tagSYM *sym;                // 0x24
    __int64 value;              // 0x28: a constant's
    Tuple *src;
    Tuple *dst;
    int field_38;
    UnrollInfo *loopInfo;       // 0x3c: a loop tuple's

    static Tuple *CopyUniqueList(Tuple *first, Tuple **last);
    static void InsertListAfter(Tuple *where, Tuple *list, Tuple *tail);
    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *replacement);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static __int64 FixIval(__int64 value, TupleType type);
    static Tuple *MakeTmpBinary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
};

struct tagSYM {
    char field_0[0xc];
    tagSYMBOL *symbol;
};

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
    if (!t->loopInfo->canUnroll) {
        t->loopInfo->unrollCount = 0;
        return t->loopInfo->inner;
    }
    unsigned count;
    if (t->loopInfo->field_e0 || t->loopInfo->unrolled || t->loopInfo->field_b0
        || (count = t->loopInfo->unrollCount) == 0 || count > 0xff) {
        t->loopInfo->unrollCount = 0;
        return t->loopInfo->inner;
    }

    // Copy the body `count` times behind each other; copy i reads the induction variable plus i strides.
    __int64 step = t->loopInfo->stride->value;
    Tuple *first = 0;
    Tuple *last = 0;
    for (unsigned i = 1; i <= count; i++) {
        Tuple *tail;
        Tuple *copy = Tuple::CopyUniqueList(t->loopInfo->bodyFirst, &tail);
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
                    if (KindOf(src) == 2 && SymOf(src)->symbol == t->loopInfo->iv->sym->symbol) {
                        Tuple::ReplaceSrc(p, src,
                            Tuple::MakeTmpBinary(0x52c, src->type, src,
                                Tuple::MakeIntConst(src->type, (unsigned)step * i),
                                Tuple::InsertBefore, p)->dst);
                    }
                }
            }
        }
    }
    Tuple::InsertListAfter(t->loopInfo->bodyLast, first, 0);
    t->loopInfo->bodyLast = last;

    // The loop now steps over count + 1 iterations. (The second constant is folded with the type of the first.)
    Tuple *stride = t->loopInfo->stride;
    stride->value = Tuple::FixIval(ValueOf(stride) * (unsigned __int64)(count + 1), stride->type);
    Tuple *trip = t->loopInfo->tripStep;
    trip->value = Tuple::FixIval(ValueOf(trip) * (unsigned __int64)(count + 1), stride->type);
    t->loopInfo->unrolled = 1;
    return t->loopInfo->inner;
}
