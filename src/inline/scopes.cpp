// Whether the value an inlinee returns can be moved from its end to the place that uses it.
#include "inl_b226.h"

int IsDPDebugCodegen();
Tuple *SduTreeRoot(Tuple *t);
int KilledBetween(Tuple *leaf, Tuple *start, Tuple *end);
int TreeKilledBetween(Tuple *tree, Tuple *start, Tuple *end);

// @ 0x10192620 open 85% other: whole body, not tuned yet: registers and block order
int CanMoveReturnExpr(Tuple *ret, Tuple *start, Tuple *end)
{
    Tuple *value = ret->src;
    unsigned char kind = value->kind;
    if (KindIn(kind, 0x180) || KindIn(kind, 0x18))
        return 1;
    if (IsDPDebugCodegen())
        return 0;
    if (kind == KIND_SYM) {
        Tuple *root = 0;
        if (end->dst) {
            root = SduTreeRoot(end);
            if (root == end)
                root = 0;
        }
        if (KilledBetween(value, start, end))
            return 0;
        if (root && KilledBetween(value, end, root))
            return 0;
        return 1;
    }
    if (KindIn(kind, 6) && Read_def(Read_sym(value))) {
        Tuple *root = 0;
        if (end->dst) {
            root = SduTreeRoot(end);
            if (root == end)
                root = 0;
        }
        if (TreeKilledBetween(Read_def(Read_sym(value)), Read_def(Read_sym(value)), 0))
            return 0;
        if (TreeKilledBetween(Read_def(Read_sym(value)), start, end))
            return 0;
        if (root && TreeKilledBetween(Read_def(Read_sym(value)), end, root))
            return 0;
        return 1;
    }
    return 0;
}
