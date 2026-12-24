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

// One entry of the jump-table ranges the split builds.
struct SwRange {
    __int64 first;          // +0
    __int64 last;           // +8
    int count;              // +10
    int pad;                // +14
};

extern const unsigned Switch_Parameters[][4];

static __forceinline int OptimizeForSize()
{
    return *(volatile int *)&tls_0.optimizeForSize;
}

static __forceinline int CountOf(SwRange &range)
{
    return *(volatile int *)&range.count;
}

// Collects the runs of cases that lie close together; n becomes the index of the last one.
static __forceinline void SwCollectRanges(casenode_st *node, long remaining, SwRange *ranges, int &n)
{
    unsigned gap = *(const volatile unsigned *)&Switch_Parameters[tls_0.optimizeForSize == 0][2];
    __int64 value = node->value;
    SwRange *next = ranges - 1;
    for (;;) {
        ++n;
        SwRange &range = *++next;
        __int64 &first = range.first;
        first = value;
        range.count = 1;
        __int64 previous = first;
        for (;;) {
            if (--remaining == 0) {
                ranges[n].last = previous;
                return;
            }
            node = node->next;
            value = node->value;
            if ((value - previous > gap && remaining != 1 && 2 * value - previous <= node->next->value) ||
                (__int64)CountOf(range) * gap < value - first + 1)
                break;
            ++range.count;
            previous = value;
        }
        range.last = previous;
        if (n == 0x6d)
            return;
    }
}

// @ 0x101674f0 open 95% regalloc: the source looks right: with 8 register lines, `speed off` and the block order forced, what still differs is where two spilled values are loaded again (the next case value before `n == 0x6d`, n after `total`), one spilled 64-bit difference that is subtracted in memory, the numbers of the stack slots and the order of three instructions at the entry; tried: a guessed profile, pairs of register, priority and spill lines, 8 spellings of the merge loop, a volatile home for each of the two reloaded values (further away)
long __fastcall SwJumpTableSplit(casenode_st *node, long count, long, unsigned __int64)
{
    SwRange ranges[0x6e];
    int n = -1;
    SwCollectRanges(node, count, ranges, n);
    ++n;
    if (n == 1)
        return count + 1;

    // Merge the ranges whose values lie close together, and drop the merged ones.
    for (int i = 0; i < n; ++i) {
        __int64 lo = ranges[i].first;
        int merged = 0;
        int sum = 0;
        for (int j = i + 1; j < n; ++j) {
            if (ranges[j].last - lo >= 0xff)
                break;
            sum += ranges[j].count;
            ++merged;
        }
        int &cases = ranges[i].count;
        int total = cases + sum;
        if (total < 10)
            merged = 0;
        if (merged != 0) {
            int last = i + merged;
            ranges[i].last = ranges[last].last;
            cases = total;
            for (int from = last + 1; from < n; ++from)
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
        int upTo = ranges[split].count + before;
        if (upTo > count / 2)
            break;
        before = upTo;
    }
    if (before == 0)
        before = ranges[split].count;
    return before + 1;
}

