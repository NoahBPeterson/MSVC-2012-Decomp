// build: /GS
// SwJumpTableSplit (switch.obj): where to split a switch whose cases are too sparse for one jump table.
struct Tuple;

struct ThreadState {
    char pad_0[0xdd08];
    int optimizeForSize;                           // 0xdd08
};
extern __declspec(thread) ThreadState tls_0;

struct casenode_st {
    casenode_st *next;      // +0
    casenode_st *prev;      // +4
    __int64 value;          // +8
    int f10;                // +10
    int f14;                // +14
    Tuple *t;               // +18
    int rest[11];           // +1c .. +47
};

// A case value, whole and as its two halves.
union SwValue {
    __int64 whole;
    struct {
        unsigned low;
        int high;
    } half;
};

// One entry of the jump-table ranges the split builds.
struct SwRange {
    SwValue first;          // +0
    __int64 last;           // +8
    int count;              // +10
    int pad;                // +14
};

extern const unsigned Switch_Parameters[][4];

// The assertion makes c2 keep values that are used once in variables of their own, all over SwJumpTableSplit.
static __forceinline int OptimizeForSize()
{
    ThreadState &state = tls_0;
    __assume(&state != 0);
    return state.optimizeForSize;
}

// Put the sorted case values into ranges without large gaps; `filled` is the index of the last range used.
static __forceinline void SwCollectRanges(casenode_st *node, long remaining, SwRange *ranges, int &filled)
{
    unsigned gap = Switch_Parameters[tls_0.optimizeForSize == 0][2];
    int n = -1;
    __int64 value = node->value;
    for (;;) {
        ++n;
        SwRange &range = ranges[n];
        range.count = 1;
        range.first.whole = value;
        // The original reads the value back from the range; in halves it does.
        SwValue previous;
        previous.half.low = range.first.half.low;
        previous.half.high = range.first.half.high;
        for (;;) {
            if (--remaining == 0) {
                ranges[n].last = previous.whole;
                filled = n;
                return;
            }
            node = node->next;
            value = node->value;
            if ((value - previous.whole > gap && remaining != 1 &&
                 2 * value - previous.whole <= node->next->value) ||
                (__int64)range.count * gap < value - range.first.whole + 1)
                break;
            ++ranges[n].count;
            previous.whole = value;
        }
        ranges[n].last = previous.whole;
        if (n + 1 == 0x6e) {
            filled = n;
            return;
        }
    }
}

// @ 0x101674f0 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,14,15,16,13,17,18,20,21,22,23,24,25,26,27,28,29,30,31,37,38,39,40,41,43,44,19,54,42,32,33,34,35,36,45,46,47,48,49,50,51,53,52; cse L4 off; copyprop L5#1 off
long __fastcall SwJumpTableSplit(casenode_st *node, long count, long, unsigned __int64)
{
    SwRange ranges[0x6e];
    int n;
    SwCollectRanges(node, count, ranges, n);
    ++n;                    // from the last index to the number of ranges
    if (n == 1)
        return count + 1;

    // Merge the ranges whose values lie close together, and drop the merged ones.
    for (int i = 0; i < n; ++i) {
        __int64 lo = ranges[i].first.whole;
        int merged = 0;
        int sum = 0;
        for (int j = i + 1; j < n; ++j) {
            __int64 last = ranges[j].last;
            if (last - lo >= 0xff)
                break;
            sum += ranges[j].count;
            ++merged;
        }
        if (ranges[i].count + sum < 10)
            merged = 0;
        if (merged != 0) {
            ranges[i].last = ranges[i + merged].last;
            ranges[i].count += sum;
            for (int from = i + merged + 1; from < n; ++from)
                ranges[from - merged] = ranges[from];
            n -= merged;
        }
    }
    if (n <= 1)
        return count + 1;

    // Is any range worth a jump table?
    int best = -1;
    int most = -1;
    for (int k = 0; k < n; ++k) {
        if (ranges[k].count > most) {
            most = ranges[k].count;
            best = k;
        }
    }
    int forSize = OptimizeForSize();
    if (ranges[best].count < (int)Switch_Parameters[forSize == 0][0])
        return count + 1;
    if (ranges[0].count >= (int)Switch_Parameters[forSize ? 0 : 1][0])
        return ranges[0].count + 1;

    // Split near the middle, between two ranges.
    int before = 0;
    int split;
    for (split = 0; split < n; ++split) {
        if (before + ranges[split].count > count / 2)
            break;
        before += ranges[split].count;
    }
    if (before == 0)
        before = ranges[split].count;
    return before + 1;
}
