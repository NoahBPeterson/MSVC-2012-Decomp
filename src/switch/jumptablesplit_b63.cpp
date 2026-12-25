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

// Collects the runs of cases that lie close together; n becomes the index of the last one.
static __forceinline void SwCollectRanges(casenode_st *node, long remaining, SwRange *ranges, int &n)
{
    unsigned gap = Switch_Parameters[tls_0.optimizeForSize == 0][2];
    n = -1;
    __int64 value = node->value;
    for (;;) {
        ++n;
        SwRange &range = ranges[n];           // used beside ranges[n]: which access has which form decides the registers
        ranges[n].first = value;
        range.count = 1;
        __int64 previous = range.first;
        for (;;) {
            if (--remaining == 0) {
                ranges[n].last = previous;
                return;
            }
            node = node->next;
            value = node->value;
            if ((value - previous > gap && remaining != 1 && 2 * value - previous <= node->next->value) ||
                (__int64)ranges[n].count * gap < value - range.first + 1)
                break;
            ++ranges[n].count;
            previous = value;
        }
        ranges[n].last = previous;
        if (n == 0x6d)
            return;
    }
}

// @ 0x101674f0 open 95% regalloc: with `reg _split$1 edi; reg _merged$1 ecx; cse L4#3 off; cse L14#1 off; cse L45#5 off` 16 instructions still differ besides the block order and the numbers of the stack slots (the frame size is right, no volatile needed): the first value's low half is stored one slot early (its load of the high half waits for that store), i + 1 is computed twice, the next case value is loaded after `n == 0x6d` and not before, n is not loaded again after `total`, the low half of the difference is subtracted in a register and merged is stored after its loop. `spill` of that difference's low half gives the store in every round (20 differ then), `prio _total$1 last` the load of n (30). Tried on top: every single reg, spill, prio, recalc, recalcload, cse and copyprop line, every order pair of the first 16 nodes of the first 4 regions, a start value of its own and with it all 256 forms of the accesses to a range, barriers in the first loop, a span of its own, i + 1 as a variable, a whole-program build, and a filled profile with `speed off` and any one branch of the function itself (not of the inlined first loop) made hot or cold (16 at best)
long __fastcall SwJumpTableSplit(casenode_st *node, long count, long, unsigned __int64)
{
    SwRange ranges[0x6e];
    int n;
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
    int forSize = tls_0.optimizeForSize;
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

