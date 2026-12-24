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

// @ 0x101a37f0 open 91% frame: the original aligns the stack to eight bytes and moves the entire backward test walk to a cold section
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

        Tuple *label = branch->next;
        while (label && !(label->flags & TUPLE_IS_INSTR) && label->kind != KIND_LABEL)
            label = label->next;
        _ReadWriteBarrier(); // The target check reads the label flags again.
        if (!label || (label->flags & TUPLE_IS_INSTR) || label->kind != KIND_LABEL)
            label = 0;
        if ((branch->condition & 31) == 2) {
            if (previous->src->sym->target != branch->src->sym->target)
                break;
        } else {
            if (TupCCInverse[branch->condition & 31] != 2 || !label ||
                previous->src->sym->target != label)
                break;
        }

        Tuple *other = test->src->next;
        if (Tuple::CmpLeafs(test->src, t->src) || other->kind != 7)
            continue;
        other->value |= mask->value;

        // A mismatched operand can have skipped a test. The branch to
        // retarget is the one immediately preceding the test being removed.
        Tuple *cur = t->prev;
        while (cur && !(cur->flags & TUPLE_IS_INSTR))
            cur = cur->prev;
        unsigned char cc = branch->condition & 31;
        unsigned char old = cur->condition & 31;
        if (old != cc && old != TupCCInverse[branch->condition & 31])
            break;
        if (cur->src->sym->target == branch->src->sym->target) {
            cur->condition = (cur->condition & 0xe0) | cc;
        } else {
            if (cur->src->sym->target != label)
                break;
            Tuple::InvertCBranch(cur);
            Tuple::ReplaceBranchTarget(cur, branch->src->sym->target, 0);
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
