// Whether a loop's counter may wrap around, from its first value, its limit and its step.
class TupleType {
public:
    unsigned bits;
};
class Tuple {
public:
    char field_0[0xc];
    unsigned char kind;
    char field_d[3];
    TupleType type;
    char field_14[0x14];
    __int64 value;              // 0x28, of a constant
};
struct tagLOOP {
    char field_0[0x4c];
    int flags;                  // 0x4c
};
enum { KIND_INTCONST = 7 };
enum { COND_NE = 2, COND_LT, COND_GT, COND_LE, COND_GE };

// Reads the whole constant; its high half ends in a stack slot nobody reads, as in the original.
static __forceinline __int64 Value(Tuple *t)
{
    __assume(t != 0);
    return t->value;
}

// @ 0x101a3c80 forced 0,1,4,6,7,8,9,10,11,12,13,14,25,3,30,31,5~,26,27,28,29,19,20,21,22,23,24~,46,2,15,16,32,33,37,38,17,18,34,35,36/39,40,41,42,43,44,45,54,55,56,57,58,59,60,61,47,48,49,50,51,52,53; counts entry=1000 fill L2#1=10/990 L2#2=10/980 L5#2=380/100 L12#1=100/780 L12#2=100/680 L19#1=100/500 L19#2=100/400 L26#1=200/400 L26#2=100/300 L27#1=200/100 L29#3=50/0 L33#1=0/200 L33#2=0/200 L36#1=100/0; speed off; reg t289 ecx; reg _limit$1 ecx
bool LurIVMayOverflow(tagLOOP *loop, unsigned char condition, Tuple *first, Tuple *limit, Tuple *step)
{
    if (step->kind != KIND_INTCONST || (*(unsigned short *)&step->type & 0xfff) != 4)
        return true;
    __int64 by = Value(step);
    if ((int)by != 1 && (int)by != -1)
        return true;

    bool firstKnown;
    bool limitKnown = false;
    unsigned from;
    unsigned to;
    if (first && first->kind == KIND_INTCONST) {
        from = (unsigned)first->value;
        firstKnown = true;
    } else {
        firstKnown = false;
        from = 0;
    }
    if (limit && limit->kind == KIND_INTCONST) {
        to = (unsigned)limit->value;
        limitKnown = true;
    } else {
        to = 0;
    }

    if ((int)by == 1 && (loop->flags & 2)) {
        if (condition == COND_LT)
            return false;
        if (firstKnown && from == 0 && (condition == COND_LE || condition == COND_NE))
            return false;
        if (limitKnown && to == 0xffffffff && (condition == COND_NE || condition == COND_LE))
            return false;
    } else if ((int)by == -1 && (loop->flags & 2)) {
        if (condition == COND_GT)
            return false;
        if (firstKnown && from == 0xffffffff && (condition == COND_NE || condition == COND_GE))
            return false;
        if (limitKnown && to == 0 && (condition == COND_NE || condition == COND_GE))
            return false;
    } else if ((int)by > 0) {
        if (limitKnown && firstKnown && to > from && to - from >= (unsigned)by
            && (condition == COND_LE || condition == COND_LT || (condition == COND_NE && (int)by == 1)))
            return false;
    } else if ((int)by < 0) {
        if (firstKnown && limitKnown && from > to && from - to >= (unsigned)-(int)by
            && (condition == COND_GE || condition == COND_GT || (condition == COND_NE && (int)by == -1)))
            return false;
    }
    return true;
}
