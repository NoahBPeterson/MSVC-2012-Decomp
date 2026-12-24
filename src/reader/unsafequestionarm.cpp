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
unsigned char RdrUnsafeQuestionArm(Tuple *t, int);

// @ 0x101133e0 forced 0,1,3,2,4,5,6,7,8,12,13,14,15,18,9,17,16,11,10; speed off; counts entry=1000 bi@17.0=0:0:0 bi@29.0=0:0:0 fill
unsigned char RdrUnsafeQuestionArm1(Tuple *t, int empty)
{
    // Several groups per result, as in a list of kinds: with one group each c2 compares instead of using a table.
    switch (t->kind) {
    case 12: case 16:
        if (t->opcode == 0x534 || t->opcode == 0x510 || t->opcode == 0x535)
            return 1;
        for (Tuple *dst = t->dst; dst; dst = dst->next)
            if (MscUnsafeQuestionArmLeaf(dst))
                return 1;
        for (Tuple *src = t->src; src; src = src->next)
            if (RdrUnsafeQuestionArm(src, empty))
                return 1;
        return 0;
    case 13:
        return 0;
    case 14: case 15:
        return 1;
    case 17: case 18: case 19:
        return 1;
    case 20: case 21:
        return 1;
    case 22: case 23:
        return 0;
    case 24: case 25:
        return 0;
    case 26: case 27:
        return 0;
    default:
        __assume(0);
    }
}

// Whether an arm of ?: must stay behind its condition.
// @ 0x101132f0 forced 0,1,2,3,7,8,5,6~,4
unsigned char RdrUnsafeQuestionArm(Tuple *t, int empty)
{
    if (t && !empty) {
        if ((1 << t->kind) & 0xffe) {
            if (MscUnsafeQuestionArmLeaf(t))
                return 1;
        } else {
            for (; t; t = t->prev)
                if (RdrUnsafeQuestionArm1(t, 0))
                    return 1;
        }
    }
    return 0;
}
