// Splits every interval of a group at `value` into the parts below it and from it on.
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
    void BtSplitSatByLT(int, __int64);
};
// @ 0x100426b0 forced 0,18,1,5,6,8,9,11,12,16,17,19,2,3,4,13,14,15/7,10; frame align pad
void btopt::BtSplitSatByLT(int group, __int64 value)
{
    for (INTERVAL_LIST *p = intervals[group]; p; p = p->next) {
        __int64 low = p->low;
        __int64 high = p->high;
        __int64 cost = p->cost;
        if (less(high, value)) {
            BtAddInterval(0, low, high, hasProfile ? cost : count);
        } else if (less(low, value)) {
            BtAddInterval(0, low, value - 1, hasProfile ? cost / 2 : count);
            BtAddInterval(1, value, high, hasProfile ? cost - cost / 2 : count);
        } else {
            BtAddInterval(1, low, high, hasProfile ? cost : count);
        }
    }
}
