// Second helper of the "unsafe ?: arm" test: looks at one tuple, by its kind.
struct tagSYM;
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    char field_e[10];
    Tuple *prev;
    int type;
    char field_20[4];
    tagSYM *sym;
    char field_28[8];
    Tuple *src;
    Tuple *dst;
};
unsigned char MscUnsafeQuestionArmLeaf(Tuple *t);
unsigned char RdrUnsafeQuestionArm(Tuple *t, int empty);

// @ 0x101133e0 open 84% other: original is a 3-target byte-indexed jump table on kind; this build emits compares, and pushes esi early
unsigned char RdrUnsafeQuestionArm1(Tuple *t, int empty)
{
    switch (t->kind) {
    case 0:
    case 4:
        if (t->opcode == 0x534 || t->opcode == 0x510 || t->opcode == 0x535)
            return 1;
        for (Tuple *s = t->dst; s; s = s->next)
            if (MscUnsafeQuestionArmLeaf(s))
                return 1;
        for (Tuple *s = t->src; s; s = s->next)
            if (RdrUnsafeQuestionArm(s, empty))
                return 1;
        return 0;
    case 2: case 3:
        return 1;
    case 5: case 6: case 7: case 8: case 9:
        return 1;
    case 1:
        return 0;
    case 10: case 11: case 12: case 13: case 14: case 15:
        return 0;
    default:
        __assume(0); // the original has no range check: kinds are 0..15
    }
}
