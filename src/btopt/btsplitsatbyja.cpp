// Splits every interval of a group into the parts inside and outside the range from `first` to `last`.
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
    void BtSplitSatByJA(int, __int64, __int64);
};
// @ 0x100421e0 forced 0,33,34,35,36,37,38,1,2,3,4,5,7,8,10,11,14,15,39,9/6,12,29,13,16,17,18,19,20,21,22,31,32,23,24,25,26,27,28,30; frame align pad
void btopt::BtSplitSatByJA(int group, __int64 first, __int64 last)
{
    for (INTERVAL_LIST *p = intervals[group]; p; p = p->next) {
        __int64 low = p->low;
        __int64 high = p->high;
        __int64 cost = p->cost;
        if (less(high, first) || less(last, low)) {
            BtAddInterval(0, low, high, hasProfile ? cost : count);
        } else if (less(low, first)) {
            if (less(last, high)) {
                BtAddInterval(0, low, first - 1, hasProfile ? cost / 3 : count);
                BtAddInterval(1, first, last, hasProfile ? cost / 3 : count);
                BtAddInterval(0, last + 1, high, hasProfile ? cost - cost / 3 * 2 : count);
            } else {
                BtAddInterval(0, low, first - 1, hasProfile ? cost / 2 : count);
                BtAddInterval(1, first, high, hasProfile ? cost - cost / 2 : count);
            }
        } else if (less(last, high)) {
            BtAddInterval(1, low, last, hasProfile ? cost / 2 : count);
            BtAddInterval(0, last + 1, high, hasProfile ? cost - cost / 2 : count);
        } else {
            BtAddInterval(1, low, high, hasProfile ? cost : count);
        }
    }
}
