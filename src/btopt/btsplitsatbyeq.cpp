// Takes the single value `value` out of every interval of a group.
struct INTERVAL_LIST {
    __int64 low;
    __int64 high;
    __int64 cost;
    INTERVAL_LIST *next;
};
struct BranchInfo {
    char field_0[0x18];
    __int64 taken;
};
class btopt {
    char field_0[0x6c];
    INTERVAL_LIST *intervals[(0x1ae0 - 0x6c) / 4];
    unsigned long count;
    char field_1ae4[0x10];
    BranchInfo *branch;
    char field_1af8[0x2da8 - 0x1af8];
    int hasProfile;
    int less(__int64, __int64);
    void BtAddInterval(int, __int64, __int64, __int64);
    void BtSplitSatByEQ(int, __int64);
};
// @ 0x10042df0 forced 0,16,18,19,20,21,22,23,24,1,2,3,9,10,11,12,25,14,15,13,17/4,5,6,7,8; frame align pad
void btopt::BtSplitSatByEQ(int group, __int64 value)
{
    for (INTERVAL_LIST *p = intervals[group]; p; p = p->next) {
        __int64 low = p->low;
        __int64 high = p->high;
        __int64 cost = p->cost;
        if (less(value, low) || less(high, value)) {
            BtAddInterval(1, low, high, hasProfile ? cost : count);
            continue;
        }
        __int64 taken;
        __int64 rest;
        __int64 below;
        __int64 above;
        if (hasProfile) {
            taken = branch->taken;
            rest = cost - taken > 0 ? cost - taken : 0;
            below = rest / 2;
            above = rest - below;
        } else {
            taken = above = below = rest = count;
        }
        BtAddInterval(0, value, value, taken);
        int hasBelow = less(low, value);
        int hasAbove = less(value, high);
        if (hasBelow) {
            if (hasAbove) {
                BtAddInterval(1, low, value - 1, below);
                BtAddInterval(1, value + 1, high, above);
            } else {
                BtAddInterval(1, low, value - 1, rest);
            }
        } else if (hasAbove) {
            BtAddInterval(1, value + 1, high, rest);
        }
    }
}
