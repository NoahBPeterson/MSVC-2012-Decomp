// Each side of a split has its own ordered list and insertion cursor.
// If coalescing extends the upper end, the next input may still overlap
// the new interval. In that case leave the cursor at its predecessor.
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
    // Profile weights add. Without a profile the largest cost wins.
    __forceinline __int64 mergeCost(__int64 cost, __int64 other) const
    {
        if (hasProfile)
            return (unsigned __int64)cost + other;
        return cost < other ? other : cost;
    }

    void BtAddInterval(int, __int64, __int64, __int64);
};

// @ 0x10042f90 open 94% frame: 0x24 local bytes versus 0x28 in the original. The register saves come later and the two cold cost paths are still inline.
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
        previous[side] = intervals[index] = addNewInterval(low, high, cost, 0);
        return;
    }
    INTERVAL_LIST *prev = previous[side];
    if (prev)
        cur = prev->next;
    // Adjacency counts as overlap. Guard the endpoints of the test domain.
    if (low != minimum) {
        while (cur && less(cur->high, (unsigned __int64)low - 1)) {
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
        while (cur && lesseq(cur->low, (unsigned __int64)high + 1)) {
            last = cur;
            cost = mergeCost(cost, cur->cost);
            cur = cur->next;
        }
        if (last && less(high, last->high)) {
            extended = 1;
            end = last->high;
        }
    } else {
        for (; cur; cur = cur->next) {
            cost = mergeCost(cost, cur->cost);
        }
    }
    INTERVAL_LIST *item = addNewInterval(start, end, cost, cur);
    if (prev)
        prev->next = item;
    else
        intervals[index] = item;
    previous[side] = extended ? prev : item;
}
