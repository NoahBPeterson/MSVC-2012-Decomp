// build: ltcg
// MsFindSequence: the cheapest shift/lea/add sequence for a multiplier within a cost budget, memoised
// in the 511-bucket hash table (mulshift.obj).
// @ 0x10195970 forced 0,29,1,2,3,4,5,6,7,8,9,11,12,13,14,15,27,28,10,16,17,18,19,20,22,23,24,25,26,21; frame align on; conv ?MsTryOption@@YIX_JPAUmsnode@@W4MulOp@@0@Z dead=3

enum MulOp {
    MO_NONE = 0,
    MO_1 = 1,
    MO_ADDSH = 2,
    MO_SUBSH = 3,
    MO_RSUBSH = 4,
    MUL_8 = 8,
    MUL_9,
    MUL_A,
    MUL_B,
    MUL_C,
    MUL_D
};

struct msnode {
    msnode *previous;       // 0x00
    int field_4;            // 0x04
    __int64 value;          // 0x08
    unsigned cost;          // 0x10
    MulOp op;               // 0x14
    msnode *next;           // 0x18
};

// The compiler's thread block; only the multiply-shift hash table is read here.
struct MulshiftTls {
    char field_20[0xf600 - 0x20];
    msnode **hashTable;     // 0xf600
};
extern __declspec(thread) MulshiftTls tls_20;
extern const unsigned g_1001cb0c[14];

msnode *MsLookup(msnode **table, __int64 value);
void MsTryOption(__int64 value, msnode *node, MulOp op, __int64);
__declspec(noinline) __int64 MsMakeOdd(__int64 n, __int64 *shift)
{
    __int64 count = 0;
    do {
        n /= 2;
        count++;
    } while (!(n & 1));
    *shift = count;
    return n;
}

// The bodies of these two are here for the caller: the first leaves edx alone, the second does not read
// its last argument (both are matched in options.cpp and findlea.cpp).
__declspec(noinline) MulOp MsFindLea(__int64 factor)
{
    switch ((int)factor) {
    case 2:
        return MUL_8;
    case 3:
        return MUL_9;
    case 4:
        return MUL_A;
    case 5:
        return MUL_B;
    case 8:
        return MUL_C;
    default:
        return MUL_D;
    }
}

msnode *__fastcall MsFindSequence(__int64 n, unsigned budget);

__declspec(noinline) void MsTryOption(__int64 value, msnode *node, MulOp op, __int64)
{
    unsigned cost = g_1001cb0c[op];
    int remaining = node->cost - cost;
    if (remaining > 0) {
        msnode *candidate = MsFindSequence(value, remaining);
        if (candidate->previous && candidate->cost < (unsigned)remaining) {
            node->previous = candidate;
            node->op = op;
            node->cost = candidate->cost + cost;
        }
    }
}

msnode *__fastcall MsFindSequence(__int64 n, unsigned budget)
{
    msnode *node = MsLookup(tls_20.hashTable, n);
    __int64 s;

    if (node->previous == 0 && node->cost == 500) {
        node->cost = budget;
        if (n > 0) {
            for (s = 8; s >= 2; s >>= 1) {
                if (s <= n && n % (s + 1) == 0)
                    MsTryOption(n / (s + 1), node, MsFindLea(s + 1), 0);
            }
            __int64 k;
            MsTryOption(MsMakeOdd(n - 1, &k), node, MO_ADDSH, 0);
            MsTryOption(MsMakeOdd(n + 1, &k), node, MO_SUBSH, 0);
        } else {
            for (s = 8; s >= 2; s >>= 1) {
                if (s >= n && n % (s + 1) == 0)
                    MsTryOption(n / (s + 1), node, MsFindLea(s + 1), 0);
            }
            __int64 k;
            MsTryOption(MsMakeOdd(1 - n, &k), node, MO_RSUBSH, 0);
            MsTryOption(MsMakeOdd(n + 1, &k), node, MO_SUBSH, 0);
        }
        if (node->previous == 0)
            node->cost = 500;
    }
    return node;
}
