// Whether the value an inlinee returns can be moved from its end to the place that uses it.
#include "inl_b226.h"

int IsDPDebugCodegen();
Tuple *SduTreeRoot(Tuple *t);
int KilledBetween(Tuple *leaf, Tuple *start, Tuple *end);
int TreeKilledBetween(Tuple *tree, Tuple *start, Tuple *end);

// @ 0x10192620 forced 0,1,2,4,11,12,13,14,15,16,17,18,5,6,8,9,10,19,21,22,3,20,7; cse L5#5 off; reg s362 ecx; reg s364 ecx
int CanMoveReturnExpr(Tuple *ret, Tuple *start, Tuple *end)
{
    int can = 1;
    Tuple *value = ret->src;
    unsigned char kind = value->kind;
    if (!KindIs(value, 0x180) && !KindIn(value, 0x18)) {
        if (IsDPDebugCodegen())
            return 0;
        if (kind == KIND_SYM) {
            Tuple *root;
            if (end->dst) {
                root = SduTreeRoot(end);
                if (root == end)
                    root = 0;
            } else {
                root = 0;
            }
            if (KilledBetween(value, start, end))
                can = 0;
            else if (root && KilledBetween(value, end, root))
                can = 0;
        } else if (Kept((1 << kind) & 6) && Read_def(Read_sym(value))) {
            Tuple *root = 0;
            if (end->dst) {
                root = SduTreeRoot(end);
                if (root == end)
                    root = 0;
            }
            if (TreeKilledBetween(Read_def(Read_sym(value)), Read_def(Read_sym(value)), 0))
                can = 0;
            else if (TreeKilledBetween(Read_def(Read_sym(value)), start, end))
                can = 0;
            else if (root && TreeKilledBetween(Read_def(Read_sym(value)), end, root))
                can = 0;
        } else {
            return 0;
        }
    }
    return can;
}
