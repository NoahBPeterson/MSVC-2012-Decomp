// Fold earlier tests of the same operand by combining their constant masks.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
enum { KIND_BLOCK = 0x19, KIND_LABEL = 0x1a, TUPLE_IS_INSTR = 1 };
struct tagSYM;
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind, flags, field_e, condition;
    char field_10[8];
    Tuple *prev;
    char field_1c[8];
    tagSYM *sym;
    unsigned __int64 value;
    Tuple *src;
    Tuple *dst;

    static int CmpLeafs(Tuple *, Tuple *);
    static void InvertCBranch(Tuple *);
    static void ReplaceBranchTarget(Tuple *, Tuple *, int);
    static void Remove(Tuple *, int);
    static void RemoveBranch(Tuple *);
};
#pragma pack(push, 1)
struct tagSYM {
    char field_0[0x37];
    Tuple *target;
};
#pragma pack(pop)

extern const unsigned char TupCCInverse[];
extern __declspec(thread) int tls_1073c;
void PogoMdMergeBranches(Tuple *, Tuple *, int);

static __forceinline Tuple *Target(Tuple *branch)
{
    __assume(branch != 0);
    Tuple *src = branch->src;
    __assume(src != 0);
    tagSYM *sym = src->sym;
    __assume(sym != 0);
    return sym->target;
}

static __forceinline unsigned __int64 Value(Tuple *t)
{
    __assume(t != 0);
    return t->value;
}

// The caller only passes a tuple that is not null, and the test of t here shows that it does not see that: `<=`
// instead of `!t` keeps the compiler from dropping it.
static __forceinline Tuple *AsLabel(Tuple *t)
{
    if (t <= (Tuple *)0 || (t->flags & TUPLE_IS_INSTR) || t->kind != KIND_LABEL)
        return 0;
    return t;
}
// The label that stands at t, with only pragmas and the like before it.
static __forceinline Tuple *LabelAfter(Tuple *t)
{
    while (t) {
        if ((t->flags & TUPLE_IS_INSTR) || t->kind == KIND_LABEL) {
            _ReadWriteBarrier(); // AsLabel reads the flags again.
            return AsLabel(t);
        }
        t = t->next;
    }
    return 0;
}

// @ 0x101a37f0 forced 0,1,3,4,5,9,6,10,46,2~,7,8/11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45; frame align on; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; prio _next$1 first; prio _previous$1 last; reg _scan$1#2 edx; prio _t$1 last; reg t715 dl; reg _mask$1#1 edi; reg t704#2 cl
Tuple *__fastcall PpTestFold(Tuple *t, Tuple *next)
{
    int inverted = 0;
    Tuple *branch = t->next;
    if (branch->opcode != 0xff ||
        ((branch->condition & 31) != 1 && (branch->condition & 31) != 2))
        return next;
    Tuple *mask = t->src->next;
    if (mask->kind != 7)
        return next;

    Tuple *scan = t->prev;
    for (;;) {
        Tuple *previous = scan;
        while (previous && !(previous->flags & TUPLE_IS_INSTR)) {
            if (previous->kind != KIND_BLOCK)
                return next;
            previous = previous->prev;
        }
        if (previous->opcode != 0xff)
            break;
        Tuple *test = previous->prev;
        scan = test->prev;
        if (test->opcode != 0x2a4 || (previous->condition & 31) != 2)
            break;

        Tuple *label = LabelAfter(branch->next);
        if ((branch->condition & 31) == 2) {
            if (Target(previous) != Target(branch))
                break;
        } else {
            if (TupCCInverse[branch->condition & 31] != 2 || !label ||
                Target(previous) != label)
                break;
        }

        Tuple *other = test->src->next;
        if (Tuple::CmpLeafs(test->src, t->src) || other->kind != 7)
            continue;
        other->value = Value(other) | Value(mask);

        // A mismatched operand can have skipped a test. The branch to
        // retarget is the one immediately preceding the test being removed.
        Tuple *cur = t->prev;
        while (cur && !(cur->flags & TUPLE_IS_INSTR))
            cur = cur->prev;
        unsigned char cc = branch->condition & 31;
        unsigned char old = cur->condition & 31;
        if (old != cc && old != TupCCInverse[branch->condition & 31])
            break;
        if (Target(cur) == Target(branch)) {
            cur->condition = (cur->condition & 0xe0) | cc;
        } else {
            if (Target(cur) != label)
                break;
            Tuple::InvertCBranch(cur);
            Tuple::ReplaceBranchTarget(cur, Target(branch), 0);
            inverted = 1;
        }
        if (tls_1073c == 2)
            PogoMdMergeBranches(cur, branch, inverted);
        if (next == branch)
            next = branch->next;
        Tuple::Remove(t, 0);
        Tuple::RemoveBranch(branch);
        t = test;
        branch = previous;
        mask = other;
    }
    return next;
}
