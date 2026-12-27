// build: ltcg
// Choosing how a switch is made: a row of tests, a jump table, or a test in the middle and the same again for both halves.
#include "context.h"
struct tagPROBEINFO;

class TupleType {
public:
    unsigned bits;
};

class Tuple {
public:
    void *vtable;              // 0x00
    Tuple *next;               // 0x04
    unsigned opcode;           // 0x08
    unsigned char kind;        // 0x0c
    unsigned char flags;       // 0x0d
    unsigned char field_e;     // 0x0e
    unsigned char condition;   // 0x0f
    TupleType type;            // 0x10
    int field_14;              // 0x14
    Tuple *prev;               // 0x18

    static Tuple *MakeBranch(unsigned long opcode, unsigned char condition, Tuple *label, Tuple *a, Tuple *b,
                             void (*insert)(Tuple *, Tuple *), Tuple *where);
    static void InsertAfter(Tuple *where, Tuple *t);
    static void InsertListAfter(Tuple *where, Tuple *list);
    static void InsertListAfter(Tuple *where, Tuple *list, Tuple *tail);
    static void Unlink(Tuple *t);
    static void Free(Tuple *t);
};

// A case node of a switch's case list: the values low to high go to the label.
struct casenode_st {
    casenode_st *next;         // 0x00
    casenode_st *prev;         // 0x04
    __int64 low;               // 0x08
    __int64 high;              // 0x10
    Tuple *label;              // 0x18
    int field_1c;              // 0x1c
    __int64 field_20;          // 0x20
    __int64 field_28;          // 0x28
    __int64 field_30;          // 0x30
    __int64 count;             // 0x38
};

struct tagFUNC {
    char field_0[0xe4];
    unsigned flags;            // 0xe4
};

int SwSelectType(casenode_st *cases, unsigned __int64 range, unsigned long ranges, long n, unsigned labels, Tuple *value);
int SwNoDefPossibleCollapseCount(casenode_st *cases, Tuple *label);
casenode_st *SwCopyNodeList(casenode_st *cases, Tuple *label);
long SwTidyCases(casenode_st *node, int merge);
int SwUseIgnore(int kind, casenode_st *cases, unsigned __int64 range, unsigned long ranges, long n, unsigned labels,
                int kind2, casenode_st *cases2, unsigned __int64 range2, unsigned long ranges2, long n2, unsigned labels2);
Tuple *SwLinearSearch(casenode_st *cases, Tuple *label, long n, Tuple *value, Tuple *where, __int64 count, __int64 total);
Tuple *PogoSwDeadSwitch(Tuple *where);
void PogoSwAdjustBinarySplit(casenode_st *middle);

// The link knows these callees: some do not read all of their arguments, some leave registers alone, and none keeps the
// address of a local that it fills in. The bodies are only as long as that needs.
unsigned long SumOfCases(casenode_st *cases, long n);
__declspec(noinline) void SwNumCases(casenode_st *cases, long n, unsigned long *span, unsigned __int64 *range,
                                     unsigned long *ranges, unsigned *labels)
{
    *span = SumOfCases(cases, n);
    *range = cases->high - cases->low;
    *ranges = SumOfCases(cases, 0);
    *labels = SumOfCases(cases, 1);
}
Tuple *MakeTest(Tuple *value, Tuple *where, __int64 low);
__declspec(noinline) Tuple *SwBinarySearch(casenode_st *middle, Tuple **greater, Tuple *value, Tuple *where)
{
    *greater = MakeTest(value, where, middle->high);
    return MakeTest(value, *greater, middle->low);
}
Tuple *MakeJumpTable(casenode_st *cases, Tuple *label, long n, Tuple *value, Tuple *where, int flag, tagPROBEINFO *probe,
                     __int64 count, __int64 total);
__declspec(noinline) Tuple *SwJumpTable(casenode_st *cases, Tuple *label, long n, unsigned long, unsigned long,
                                        Tuple *value, Tuple *where, int flag, tagPROBEINFO *probe, __int64 count,
                                        __int64 total)
{
    return MakeJumpTable(cases, label, n, value, where, flag, probe, count, total);
}
long SplitIndex(casenode_st *cases, long n);
casenode_st *SwCaseIndex(casenode_st *cases, long index);
__declspec(noinline) void SwSplitList(casenode_st *cases, long, long n, unsigned __int64, casenode_st **middle, long *index)
{
    long k = SplitIndex(cases, n) - 1;
    *index = k;
    if (k == n)
        *index = n / 2;
    *middle = SwCaseIndex(cases, *index);
}
__declspec(noinline) void Tuple::InsertListAfter(Tuple *where, Tuple *list, Tuple *tail)
{
    Tuple *after = where->next;
    where->next = list;
    list->prev = where;
    if (!after)
        return;
    if (!tail) {
        tail = list;
        while (Tuple *next = tail->next)
            tail = next;
    }
    tail->next = after;
    after->prev = tail;
}

// Another caller: the tail is not always 0.
void InsertRange(Tuple *where, Tuple *first, Tuple *last)
{
    Tuple::InsertListAfter(where, first, last);
}

// @ 0x10165880 forced counts entry=232 @1=226 @2=6 @17=226 @18=0 @25=0 @26=0 @33=0 @34=0 @49=0 @50=0 @61=0 @62=0 @85=0 @86=0 @89=0 @90=0 @101=0 @102=0 @121=192 @122=0 @125=0 @126=0 @133=24 @134=0 @137=0 @138=0 @153=10 @154=0 @157=0 @158=0 @161=10 @162=0 v@1=2:192,4:24,5:10 vflags@1=2; frame align on; speed off
Tuple *SwChooseMethod(casenode_st *cases, Tuple *label, long n, Tuple *value, Tuple *where, tagPROBEINFO *probe,
                      __int64 count, __int64 total, int flag)
{
    if (n == 0)
        return Tuple::MakeBranch(0x547, 0, label, 0, 0, Tuple::InsertListAfter, where);

    unsigned long span, ranges;
    unsigned __int64 range;
    unsigned labels;
    SwNumCases(cases, n, &span, &range, &ranges, &labels);
    int kind = SwSelectType(cases, range, ranges, n, labels, value);
    if (tlsContext.noDefault && SwNoDefPossibleCollapseCount(cases, label)) {
        casenode_st *copy = SwCopyNodeList(cases, label);
        Tuple *assume = label->next;
        if (tlsContext.profileMode == 1)
            assume = assume->next;
        Tuple *second = assume->next;
        Tuple::Unlink(assume);
        Tuple::Unlink(second);
        long n2 = SwTidyCases(copy, 1);
        if (n2 == 0) {
            Tuple::Free(assume);
            Tuple::Free(second);
            return Tuple::MakeBranch(0x547, 0, copy->label, 0, 0, Tuple::InsertListAfter,
                                     tlsContext.profileMode == 2 ? PogoSwDeadSwitch(where) : where);
        }
        tlsContext.noDefault = 0;
        unsigned long span2, ranges2;
        unsigned __int64 range2;
        unsigned labels2;
        SwNumCases(copy->next, n2, &span2, &range2, &ranges2, &labels2);
        int kind2 = SwSelectType(copy->next, range2, ranges2, n2, labels2, value);
        if (SwUseIgnore(kind2, copy->next, range2, ranges2, n2, labels2, kind, cases, range, ranges, n, labels)) {
            if (tlsContext.profileMode == 2)
                count += copy->count;
            n = n2;
            cases = copy->next;
            kind = kind2;
            Tuple::Free(assume);
            Tuple::Free(second);
        } else {
            if (tlsContext.profileMode == 1)
                Tuple::InsertAfter(label->next, assume);
            else
                Tuple::InsertAfter(label, assume);
            Tuple::InsertAfter(assume, second);
            tlsContext.noDefault = 1;
        }
    }

    switch (kind) {
    case 0:
        if (tlsContext.profileMode && !tlsContext.switchCost)
            tlsContext.switchCost = 1;
        return SwLinearSearch(cases, label, n, value, where, count, total);
    case 1:
        tlsContext.tls_dcd0->flags |= 0x8000;
        if (tlsContext.profileMode && !tlsContext.switchCost)
            tlsContext.switchCost = 2;
        return SwJumpTable(cases, label, n, 0, 0, value, where, flag, probe, count, total);
    default: {
        casenode_st *middle;
        long index;
        Tuple *greater;
        SwSplitList(cases, 0, n, 0, &middle, &index);
        Tuple *less = SwBinarySearch(middle, &greater, value, where);
        if (tlsContext.profileMode && !tlsContext.switchCost)
            tlsContext.switchCost = 3;
        if (tlsContext.profileMode == 2) {
            PogoSwAdjustBinarySplit(middle);
            Tuple *made = SwChooseMethod(cases, label, index, value, less, probe, count - middle->count, middle->field_20, 0);
            Tuple::InsertListAfter(made, greater, 0);
            return SwChooseMethod(middle->next, label, n - index - 1, value, greater, probe, middle->count,
                                  middle->field_30, 0);
        }
        Tuple *made = SwChooseMethod(cases, label, index, value, less, 0, 0, 0, 0);
        Tuple::InsertListAfter(made, greater, 0);
        return SwChooseMethod(middle->next, label, n - index - 1, value, greater, 0, 0, 0, 0);
    }
    }
}

// The caller, SwGenSwitch: its flag is not always 0.
Tuple *ChooseFirst(casenode_st *cases, Tuple *label, long n, Tuple *value, Tuple *where, tagPROBEINFO *probe,
                   __int64 count, __int64 total, int flag)
{
    return SwChooseMethod(cases, label, n, value, where, probe, count, total, flag);
}

// Other code holds the address of the thread's state, so a write to it may change a case node.
CContext *CurrentState()
{
    return &tlsContext;
}
