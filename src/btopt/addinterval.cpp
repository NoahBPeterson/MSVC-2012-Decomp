// build: ltcg
// Whole-program: c2 keeps values over the calls of less and lesseq because it sees their bodies.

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
    char field_18[0x5c - 0x18];
    int isUnsigned;
    int field_60[3];
    INTERVAL_LIST *intervals[(0x1ae0 - 0x6c) / 4];
    unsigned long count;
    int group[2];
    INTERVAL_LIST *previous[2];
    char field_1af4[0x2da8 - 0x1af4];
    int hasProfile;

    __declspec(noinline) int less(__int64, __int64);
    __declspec(noinline) int lesseq(__int64, __int64);
    INTERVAL_LIST *addNewInterval(__int64, __int64, __int64, INTERVAL_LIST *);

    void BtAddInterval(int, __int64, __int64, __int64);
};

// The bodies of less.cpp and lesseq.cpp, where they are proven.
int btopt::less(__int64 a, __int64 b)
{
    if (isUnsigned)
        return (unsigned __int64)a < (unsigned __int64)b;
    return a < b;
}

int btopt::lesseq(__int64 a, __int64 b)
{
    if (isUnsigned)
        return (unsigned __int64)a <= (unsigned __int64)b;
    return a <= b;
}

// @ 0x10042f90 forced 0,1,2,3,7,9,10,11,12,13,54,55,56,8,14,15,16,17,18,19,21,22,32,34,35,37,38,39,40,41,42,43,33,44,45,46,48,50,51,52,53,20,49,47,23,24,26,27,28,29,30,31,5,25/4,6,36; frame align pad
void btopt::BtAddInterval(int side, __int64 low, __int64 high, __int64 cost)
{
    if (less(high, low))
        return;
    if (cost < 0)
        cost = 0;

    int extended = 0;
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
    // The place of the initialisations of start and end decides their registers.
    __int64 start = low;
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

    // Profile weights add. Without a profile the largest cost wins.
    __int64 end = high;
    if (high != maximum) {
        INTERVAL_LIST *last = 0;
        while (cur && lesseq(cur->low, (unsigned __int64)high + 1)) {
            last = cur;
            if (hasProfile)
                cost += cur->cost;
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
                cost += cur->cost;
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
