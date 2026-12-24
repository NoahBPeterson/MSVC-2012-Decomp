// Each side of a split has its own ordered list and insertion cursor.
// If coalescing extends the upper end, the next input may still overlap
// the new interval. In that case leave the cursor at its predecessor.
struct INTERVAL_LIST {
    __int64 low, high, cost;
    INTERVAL_LIST *next;
};

// Keeps the read of the cost in the profile path apart from the one in the comparison.
static __forceinline __int64 Cost(INTERVAL_LIST *item) { __assume(item != 0); return item->cost; }

class btopt {
    char field_0[8];
    __int64 maximum, minimum;
    char field_18[0x5c - 0x18];
    int isUnsigned;
    int field_60[3];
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
    __forceinline __int64 mergeCost(__int64 cost, INTERVAL_LIST *item) const
    {
        if (hasProfile)
            return (unsigned __int64)cost + Cost(item);
        return cost < item->cost ? item->cost : cost;
    }

    void BtAddInterval(int, __int64, __int64, __int64);
};

// @ 0x10042f90 open 96% regalloc: `frame align pad` saves the registers at the entry as the original does; left: the original pushes start and end from eax and keeps each half in a slot of its own (0x28 bytes, ours 0x20: end shares the parameter), and loads low and last->high.lo again after the call of less. With `// build: ltcg` and the bodies of less and lesseq here c2 can do that (`ncollog` says recalc 1) and the frame is 0x28 with the pad, but the figure is 94%; forcing eax or a spill on start and end did not give the entry
void btopt::BtAddInterval(int side, __int64 low, __int64 high, __int64 cost)
{
    __int64 start = low, end = high;
    if (less(end, start))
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
    __int64 curLow = cur->low;
    if (less(curLow, low))
        start = curLow;

    if (high != maximum) {
        INTERVAL_LIST *last = 0;
        while (cur && lesseq(cur->low, (unsigned __int64)high + 1)) {
            last = cur;
            cost = mergeCost(cost, cur);
            cur = cur->next;
        }
        if (last) {
            __int64 lastHigh = last->high;
            if (less(high, lastHigh)) {
                extended = 1;
                end = lastHigh;
            }
        }
    } else {
        for (; cur; cur = cur->next) {
            cost = mergeCost(cost, cur);
        }
    }
    INTERVAL_LIST *item = addNewInterval(start, end, cost, cur);
    if (prev)
        prev->next = item;
    else
        intervals[index] = item;
    previous[side] = extended ? prev : item;
}
