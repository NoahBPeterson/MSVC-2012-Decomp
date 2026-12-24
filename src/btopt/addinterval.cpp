// Intervals are added to each side of a split in order. Remember the last
// insertion, except when a longer interval still covers the next input.
struct INTERVAL_LIST {
    __int64 low, high, cost;
    INTERVAL_LIST *next;
};

class btopt {
    char field_0[8];
    __int64 maximum, minimum;
    char field_18[0x6c - 0x18];
    INTERVAL_LIST *intervals[(0x1ae0 - 0x6c) / 4];
    unsigned long count;
    int group[2];
    INTERVAL_LIST *previous[2];
    char field_1af4[0x2da8 - 0x1af4];
    int hasProfile;

    int less(__int64, __int64);
    int lesseq(__int64, __int64);
    INTERVAL_LIST *addNewInterval(__int64, __int64, __int64, INTERVAL_LIST *);
    void BtAddInterval(int, __int64, __int64, __int64);
};

// @ 0x10042f90 open 94% frame: the two interval bounds share stack slots in this build, and the register saves and cold paths differ
void btopt::BtAddInterval(int side, __int64 low, __int64 high, __int64 cost)
{
    __int64 start = low, end = high;
    if (less(high, low))
        return;
    int extended = 0;
    if (cost < 0)
        cost = 0;

    int index = group[side];
    INTERVAL_LIST *cur = intervals[index];
    if (!cur) {
        intervals[index] = addNewInterval(low, high, cost, 0);
        return;
    }
    INTERVAL_LIST *prev = previous[side];
    if (prev)
        cur = prev->next;
    if (low != minimum) {
        while (cur && less(cur->high, low - 1)) {
            prev = cur;
            cur = cur->next;
        }
    }
    if (!cur) {
        prev->next = addNewInterval(low, high, cost, 0);
        previous[side] = prev->next;
        return;
    }
    if (less(cur->low, low))
        start = cur->low;

    if (high != maximum) {
        INTERVAL_LIST *last = 0;
        while (cur && lesseq(cur->low, high + 1)) {
            last = cur;
            if (hasProfile)
                cost = (unsigned __int64)cost + cur->cost;
            else if (cost < cur->cost)
                cost = cur->cost;
            cur = cur->next;
        }
        if (last && less(high, last->high)) {
            extended = 1;
            end = last->high;
        }
    } else {
        for (; cur; cur = cur->next) {
            if (hasProfile)
                cost = (unsigned __int64)cost + cur->cost;
            else if (cost < cur->cost)
                cost = cur->cost;
        }
    }
    INTERVAL_LIST *item = addNewInterval(start, end, cost, cur);
    if (prev)
        prev->next = item;
    else
        intervals[index] = item;
    previous[side] = extended ? prev : item;
}
