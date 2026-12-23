// Splits every interval of a group at `value` into the parts at most and above it.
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
    int lesseq(__int64, __int64);
    void BtAddInterval(int, __int64, __int64, __int64);
    void BtSplitSatByLE(int, __int64);
};
// @ 0x100427e0 forced 0,20,1,6,7,9,10,12,13,18,19,21,14,16,17,2,4,5,3,15/8,11; frame align pad
void btopt::BtSplitSatByLE(int group, __int64 value)
{
    for (INTERVAL_LIST *p = intervals[group]; p; p = p->next) {
        __int64 high = p->high;
        __int64 cost = p->cost;
        if (lesseq(high, value)) {
            BtAddInterval(0, p->low, high, hasProfile ? cost : count);
        } else if (lesseq(p->low, value)) {
            BtAddInterval(0, p->low, value, hasProfile ? cost / 2 : count);
            BtAddInterval(1, value + 1, high, hasProfile ? cost - cost / 2 : count);
        } else {
            BtAddInterval(1, p->low, high, hasProfile ? cost : count);
        }
    }
}
