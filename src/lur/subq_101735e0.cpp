// build: ltcg /Ob1
// Decides whether the trip count needs a zero-trip test of its own. None is needed where a constant start or limit
// next to the step already shows that the loop runs.
class Tuple {
public:
    char field_0[0xc];
    unsigned char kind;
    unsigned char field_d[3];
    unsigned bits;
    __forceinline unsigned short Size() const { return bits & 0xfff; }
    char field_14[0x14];
    __int64 value;                  // 0x28: of a constant
};
struct tagLUR {
    char field_0[0x30];
    __int64 count;                  // 0x30
    Tuple *first;                   // 0x38
    int field_3c;
    Tuple *limit;                   // 0x40
    Tuple *step;                    // 0x44
};
struct tagLOOP {
    char field_0[0x40];
    tagLUR *lur;                    // 0x40
};

// @ 0x101735e0 open 96% regalloc: whole body; with prio _first64$1 last and csplit _size$1 all registers agree but one: the original reads the condition into dl, not ah, before the second comparison; the block order (profiled) was not forced
int LurNeedDuplicateZeroTripTest(tagLOOP *loop, unsigned char condition, unsigned char le, unsigned char lt,
                                 unsigned char ge, unsigned char gt)
{
    tagLUR *lur = loop->lur;
    if (lur->count > 0)
        return 0;
    Tuple *first = lur->first;
    Tuple *limit = lur->limit;
    Tuple *step = lur->step;
    // Only the values of the size in use are set, and only where the operand is a constant.
    int first32, limit32, step32;
    __int64 first64, limit64, step64;
    unsigned size = step->Size();
    if (size == 4) {
        if (first->kind == 7)
            first32 = (int)first->value;
        if (limit->kind == 7)
            limit32 = (int)limit->value;
        step32 = (int)step->value;
    } else {
        if (first->kind == 7)
            first64 = first->value;
        if (limit->kind == 7)
            limit64 = limit->value;
        step64 = step->value;
    }
    if (condition == le) {
        if (first->kind == 7) {
            if (size == 4 && first32 == step32)
                return 0;
            if (size == 8 && first64 == step64)
                return 0;
        }
        if (limit->kind == 7) {
            if (size == 4 && limit32 + step32 == 0)
                return 0;
            if (size == 8 && limit64 + step64 == 0)
                return 0;
        }
    } else if (condition == lt) {
        if (first->kind == 7) {
            if (size == 4 && first32 + 1 == step32)
                return 0;
            if (size == 8 && first64 + 1 == step64)
                return 0;
        }
        if (limit->kind == 7) {
            if (size == 4 && limit32 + step32 == 1)
                return 0;
            if (size == 8 && limit64 + step64 == 1)
                return 0;
        }
    } else if (condition == ge) {
        if (first->kind == 7) {
            if (size == 4 && first32 == step32)
                return 0;
            if (size == 8 && first64 == step64)
                return 0;
        }
        if (limit->kind == 7) {
            if (size == 4 && limit32 + step32 == 0)
                return 0;
            if (size == 8 && limit64 + step64 == 0)
                return 0;
        }
    } else {
        if (first->kind == 7) {
            if (size == 4 && first32 == step32 + 1)
                return 0;
            if (size == 8 && first64 == step64 + 1)
                return 0;
        }
        if (limit->kind == 7) {
            if (size == 4 && limit32 + 1 + step32 == 0)
                return 0;
            if (size == 8 && limit64 + 1 + step64 == 0)
                return 0;
        }
    }
    return 1;
}
