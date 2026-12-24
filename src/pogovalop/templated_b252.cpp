// build: ltcg
// Turns the profile of a switch into a list of cases, and takes out those worth a test of their own.
struct tagPROBEINFO;
struct tagSYMBOL;

class TupleType {
public:
    unsigned bits;
    __forceinline unsigned Base() const { return bits >> 12 & 0x1f; }
};

class Tuple {
public:
    void *field_0;
    Tuple *next;                                    // 0x4
    unsigned long opcode;                           // 0x8
    unsigned char kind;                             // 0xc
    char field_d[3];
    TupleType type;                                 // 0x10
    int field_14;
    Tuple *prev;                                    // 0x18
    char field_1c[0xc];
    tagPROBEINFO *probe;                            // 0x28
};

// A case of a switch, or a range of values between two cases that go to the default target.
struct casenode_st {
    casenode_st *next;
    casenode_st *prev;
    __int64 low;                                    // 0x8
    __int64 high;                                   // 0x10
    Tuple *target;                                  // 0x18
    int field_1c;
    __int64 before;                                 // 0x20: how often a case before this one was taken
    __int64 count;                                  // 0x28: how often this one was
    __int64 after;                                  // 0x30: and one after it
    __int64 defaultsAfter;                          // 0x38
    unsigned value;                                 // 0x40: its place in the profile: 2 * n a case, odd: between
    int isDefault : 1;                              // 0x44: a range without one single value
    int hasLow : 1;
    int hasHigh : 1;
};

struct tagPOGOVALUEPROBE {
    tagPOGOVALUEPROBE *next;                        // 0x0
    Tuple *label;                                   // 0x4
    Tuple *probe;                                   // 0x8
    int valueId;
    int id;
    casenode_st *cases;                             // 0x14: first the default case, then the others in order
};

struct tagPROBEINFO {
    char field_0[4];
    int type;                                       // 0x4
    char field_8[8];
    unsigned *count;                                // 0x10
    __int64 **values;                               // 0x14
    __int64 **counts;                               // 0x18
    __int64 *totals;                                // 0x1c
    int kind;                                       // 0x20
    int field_24;
    casenode_st *cases;                             // 0x28
    int field_2c;
    __int64 defaultCount;                           // 0x30
};

struct FuncFlags {
    char field_0[0xfc];
    unsigned flags;                                 // 0xfc
};
struct tagFUNCSYM {
    char field_0[0x58];
    FuncFlags *flags;                               // 0x58
};

struct ThreadBlock {
    char field_0[0xdcf4];
    int field_dcf4;                                 // 0xdcf4
    char field_dcf8[0xdd08 - 0xdcf8];
    int optimizeSpeed;                              // 0xdd08
    char field_dd0c[0xdd24 - 0xdd0c];
    tagFUNCSYM *funcSym;                            // 0xdd24
    char field_dd28[0x1073c - 0xdd28];
    int instrument;                                 // 0x1073c: 0 stops the use of the profile
};
__declspec(thread) ThreadBlock tls_0;

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

char *getmem(unsigned, unsigned);
int SzoWantInt64Switch(casenode_st *, Tuple *);
int SzoInt64Switch(casenode_st *, Tuple *, Tuple *, __int64, __int64, __int64, __int64);
void PogoSwQuickSortCounts(tagPROBEINFO *, long, long);
casenode_st *PogoSwFrequentCase(casenode_st *, tagPROBEINFO *, int);
void PogoSwExpandTemplate(tagPROBEINFO *, casenode_st *);

// The marked definitions of these two are in switch.cpp. They are here because their caller relies on ecx after
// the calls.
__declspec(noinline) void PogoSwAdjustForRemovedCase(casenode_st *node, int isDefault)
{
    __int64 count = node->count;
    for (casenode_st *p = node->prev; p->prev; p = p->prev) {
        p->after -= count;
        if (isDefault)
            p->defaultsAfter -= count;
    }
    for (casenode_st *p = node->next; p; p = p->next)
        p->before -= count;
}

__declspec(noinline) void PogoSwUnlinkCase(casenode_st *node)
{
    node->prev->next = node->next;
    if (node->next)
        node->next->prev = node->prev;
}

// The range after the last case is gone: its count goes too.
static __forceinline void ClearLast(tagPROBEINFO *info, unsigned count)
{
    __assume(info != 0);
    (*info->counts)[count - 1] = 0;
}

// @ 0x1021cde0 forced frame align pad; reg _probe$1#1 edx; order 33 9 < 3; order 15 4 < 1; reg _wanted$1 esi; reg _i$1 ebx
casenode_st *PogoSwUseTemplatedProfileInfo(tagPOGOVALUEPROBE *probe, Tuple *sw)
{
    tagPROBEINFO *info = sw->probe;
    casenode_st *last = 0;
    casenode_st *first = 0;
    volatile unsigned ranges = 0;                   // volatile: the original keeps this count up without a use
    __int64 defaultCount = 0;
    casenode_st *prev = probe->cases;
    casenode_st *node = prev->next;
    __int64 remaining = *info->totals;
    __int64 total = remaining;
    Tuple *defaultTarget = prev->target;

    // Give every case its count, and put a node between two cases where the profile saw other values.
    unsigned index = 1;
    for (unsigned i = 0; i < *info->count; i++) {
        unsigned value = (unsigned)(*info->values)[i];
        __int64 count = (*info->counts)[i];
        while (value > index * 2) {
            if (!node) {
                tls_0.instrument = 0;
                return 0;
            }
            index++;
            prev = node;
            node = node->next;
        }
        if (value & 1) {
            defaultCount += count;
            casenode_st *range = (casenode_st *)getmem(0, sizeof(casenode_st));
            range->target = defaultTarget;
            range->count = count;
            range->hasLow = prev != probe->cases;
            __int64 low = range->hasLow ? prev->high + 1 : node->low - 1;
            range->hasHigh = node != 0;
            __int64 high = range->hasHigh ? node->low - 1 : prev->high + 1;
            if (range->hasLow && range->hasHigh) {
                unsigned base = sw->type.Base();
                if (base == 1 && low > high || base == 2 && (unsigned)low > (unsigned)high) {
                    tls_0.funcSym->flags->flags &= ~0x2000;
                    tls_0.instrument = 0;
                    return 0;
                }
            }
            if (!range->hasLow || !range->hasHigh || low != high)
                range->isDefault = 1;
            range->low = low;
            range->high = high;
            range->next = node;
            if (node)
                node->prev = range;
            ranges++;
            range->prev = prev;
            prev->next = range;
            range->value = value;
            range->count = count;
            prev = range;
        } else {
            if (!node) {
                tls_0.instrument = 0;
                return 0;
            }
            node->value = value;
            node->count = count;
            index++;
            prev = node;
            node = node->next;
        }
    }
    unsigned cases = index - 1;
    for (; node; node = node->next)
        cases++;

    __int64 before = 0;
    __int64 defaults = defaultCount;
    for (casenode_st *p = probe->cases->next; p; p = p->next) {
        p->before = before;
        before += p->count;
        remaining -= p->count;
        p->after = remaining;
        if (p->target == defaultTarget)
            defaults -= p->count;
        p->defaultsAfter = defaults;
    }

    __int64 left = total;
    unsigned nodes = ranges + cases;
    node = probe->cases->next;
    if (SzoWantInt64Switch(node, sw->prev)) {
        __int64 lowCount, aboveLow, highCount, belowHigh;
        if ((sw->type.bits & 0x1f000) == 0x1000 && node->isDefault) {
            lowCount = node->count;
            aboveLow = node->after;
            left = total - lowCount;
            defaultCount -= lowCount;
            ranges--;
            PogoSwAdjustForRemovedCase(node, 1);
            PogoSwUnlinkCase(node);
            (*info->counts)[0] = 0;
        } else {
            lowCount = 0;
            aboveLow = node->after + node->count;
        }
        while (node->next)
            node = node->next;
        if (node->isDefault) {
            highCount = node->count;
            belowHigh = node->before;
            left -= highCount;
            defaultCount -= highCount;
            ranges--;
            PogoSwAdjustForRemovedCase(node, 1);
            PogoSwUnlinkCase(node);
            ClearLast(info, *info->count);
        } else {
            highCount = 0;
            belowHigh = node->count + node->before;
        }
        probe->cases->count = SzoInt64Switch(probe->cases->next, sw->prev, defaultTarget, lowCount, aboveLow,
                                             highCount, belowHigh);
    }

    do {
        if (!left || !tls_0.field_dcf4 || FWvmSafe.value || !tls_0.optimizeSpeed || cases <= 2)
            break;
        // Take out up to five cases that are taken much more often than the average one.
        __int64 average = left / nodes;
        __int64 margin = average;
        unsigned wanted = cases / 3;
        if (wanted > 5)
            wanted = 5;
        unsigned count = *info->count;
        if (count == 1) {
            margin = 0;
        } else if (info->kind == 2) {
            __int64 most = 0;
            for (unsigned i = 0; i < count; i++)
                if ((*info->counts)[i] > most)
                    most = (*info->counts)[i];
            if (most - average < average)
                break;
            if (most * 10000 / left <= 5000)
                break;
            wanted = 1;
        }
        PogoSwQuickSortCounts(info, 0, count - 1);
        __int64 taken = 0;
        for (unsigned i = 0; wanted; i++, wanted--) {
            if (i >= *info->count)
                break;
            __int64 often = (*info->counts)[i];
            if (often - average < margin)
                break;
            if (often * 10000 / total <= 1000)
                break;
            unsigned value = (unsigned)(*info->values)[i];
            casenode_st *p = probe->cases->next;
            while (p->value != value)
                p = p->next;
            __int64 gone = p->count;
            left -= gone;
            if (p->target == defaultTarget) {
                defaultCount -= gone;
                ranges--;
            }
            PogoSwAdjustForRemovedCase(p, p->target == defaultTarget);
            casenode_st *out = PogoSwFrequentCase(p, info, p->target == defaultTarget);
            if (last)
                last->next = out;
            else
                first = out;
            out->prev = last;
            last = out;
            if (!out->isDefault) {
                out->before = taken;
                out->after = left;
            }
            taken += gone;
        }
        if (last)
            last->next = 0;
    } while (0);

    info->defaultCount = defaultCount;
    *info->totals = left;
    for (casenode_st *p = probe->cases->next; p; p = p->next)
        if (p->target == defaultTarget)
            PogoSwUnlinkCase(p);
    info->cases = probe->cases;
    PogoSwExpandTemplate(info, probe->cases);
    return first;
}
