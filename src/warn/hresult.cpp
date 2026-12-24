// build: ltcg
// WarnFindNextHresultConstraint from warn.obj, in a file of its own: it needs Tuple's static helpers, which the
// warning header's Tuple does not declare. The whole-program link has to see Tuple::FindBlock's body: the original
// keeps the branch condition in dl across the call.
struct tagBLOCK;
struct tagBLOCKLIST;

class Tuple {
public:
    void *vtable;
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;
    unsigned char condition;        // 0x0f: bits 0..4, the condition of a branch
    int type;                       // 0x10
    int field_14;
    Tuple *prev;                    // 0x18
    tagBLOCK *block;                // 0x1c
    int field_20;
    int field_24;
    union {
        __int64 value;              // 0x28: the value of a constant
        tagBLOCK *blockOf;          // 0x28: the block a block-start tuple begins
    };
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    int field_38;
    int field_3c;                   // 0x3c

    static int __fastcall CmpLeafs(Tuple *a, Tuple *b);
    static Tuple *__fastcall FindUse(Tuple *t, Tuple **from);
    static tagBLOCK *__fastcall FindBlock(Tuple *t);
};

// A block's list of successors.
struct tagBLOCKLIST {
    tagBLOCKLIST *next;             // 0x00
    int field_4;
    int field_8;
    tagBLOCK *block;                // 0x0c
};

struct tagBLOCK {
    char field_0[0xc];
    tagBLOCKLIST *succs;            // 0x0c
};

// The matched version is in tuple.obj's sources; here for the whole-program link.
__declspec(noinline) tagBLOCK *__fastcall Tuple::FindBlock(Tuple *t)
{
    do {
        if (t->kind == 0x19)
            return t->blockOf;
        t = t->prev;
    } while (t);
    return 0;
}

static __forceinline bool ExtendedBranch(unsigned op)
{
    return op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}

static __forceinline int IsUnconditionalBranch(Tuple *t)
{
    return t->kind == 0x11 && !t->field_3c && t->opcode != 0x54d &&
           ((unsigned)t->opcode <= 0x5bb || ExtendedBranch(t->opcode));
}

// When t compares arg with the constant 0 (in either order) and a conditional branch ending a block of two
// successors uses the result, gives the successor that the condition and the operand order pick; 0 otherwise.
// @ 0x101ec520 forced reg _use$1 esi; reg _succ$1 ecx; reg _second$1 eax
tagBLOCK *__fastcall WarnFindNextHresultConstraint(Tuple *t, Tuple *arg)
{
    char argFirst = 1;
    Tuple *other;
    if (!Tuple::CmpLeafs(t->src, arg)) {
        other = t->src->next;
    } else {
        if (Tuple::CmpLeafs(t->src->next, arg))
            return 0;
        other = t->src;
        argFirst = 0;
    }
    tagBLOCK *result = 0;
    if (!other || other->kind != 7 || other->value != 0)
        return 0;
    Tuple *use = Tuple::FindUse(t, 0);
    if (!use || use->kind != 0x11 || IsUnconditionalBranch(use))
        return 0;
    if (use->flags & 8)
        return 0;
    unsigned char cc = use->condition & 0x1f;
    if (!(cc == 1 || cc == 2 || (cc == 3 && argFirst) || (cc == 6 && argFirst) ||
          (cc == 4 && !argFirst) || (cc == 5 && !argFirst)))
        return 0;
    if (use->prev && use->prev->opcode == 0x5a4)
        return 0;
    tagBLOCK *block = Tuple::FindBlock(use);
    if (!block)
        return 0;
    tagBLOCKLIST *succ = block->succs;
    if (!succ)
        return 0;
    tagBLOCKLIST *second = succ->next;
    if (!second || second->next)
        return 0;
    if (cc == 1 || cc == 6 || cc == 5)
        result = succ->block;
    else if (cc == 2 || cc == 3 || cc == 4)
        result = second->block;
    return result;
}
