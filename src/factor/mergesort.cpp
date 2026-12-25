// build: /O2
// The merge sort that puts the operands of a commutative operator in order (factor.obj). The profile had it compiled for
// speed and inlined Tuple::MakeIntConst and the merge.
extern "C" void *__cdecl memset(void *, int, unsigned);
__forceinline void *__cdecl operator new(unsigned, void *p) { return p; }
inline void __cdecl operator delete(void *, void *) {}
char *getmem(unsigned, unsigned);

class TupleType {
public:
    unsigned bits;              // bits 0..11: the size in bytes; bits 12..16: the base type (2 and 4: unsigned)
    __forceinline TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    Tuple *next;                // +0x04
    unsigned long opcode;       // +0x08
    unsigned char kind;         // +0x0c
    unsigned char flags;
    unsigned char allocationFlags;  // +0x0e: bit 0 once the tuple is allocated
    unsigned char condition;
    TupleType type;             // +0x10
    char field_14[0x10];
    __forceinline Tuple(unsigned char k) : kind(k) {}
    static Tuple *MakeIntConst(TupleType type, __int64 value);
};

class IntConstTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    int field_24;
    __int64 ival;               // +0x28
    __forceinline IntConstTuple() : Tuple(7) {}
};
extern TupleType g_103e7354;                // an integer type, set at startup
extern __declspec(thread) Tuple *tls_7bc;   // recycled tuples of 0x30 bytes

// tuple.obj's Tuple::MakeIntConst (0x100ae7a0), but with one store of the value at the end. With a store in each arm, as
// that function's own source has it, the unsigned arm stores its 0 as an immediate, where the original has it in registers.
__forceinline Tuple *Tuple::MakeIntConst(TupleType type, __int64 value)
{
    Tuple *p = tls_7bc;
    if (p) {
        tls_7bc = p->next;
        memset(p, 0, sizeof(IntConstTuple));
    } else {
        p = (Tuple *)getmem(0, sizeof(IntConstTuple));
    }
    p->allocationFlags |= 1;
    IntConstTuple *t = ::new(p) IntConstTuple;
    t->opcode = 0x4f7;
    t->type = type;
    int shift = (8 - (type.bits & 0xfff)) * 8;
    unsigned base = (type.bits >> 12) & 0x1f;
    if (base == 2 || base == 4)
        value &= ~0ULL >> shift;
    else
        value = (value << shift) >> shift;
    t->ival = value;
    return t;
}

// The dummy element that a list of tuples hangs from while it is sorted: a fresh integer constant, made again for each
// merge.
__forceinline Tuple *MscDummy(Tuple *) { return Tuple::MakeIntConst(g_103e7354, 0); }

// The merge of two sorted runs: stable, a tie takes the left run's element. `end` receives the last element.
template<class T>
__forceinline T *merge(T *a, T *b, int (*compare)(T *, T *), T **end)
{
    T *merged = MscDummy(a);
    T *last = merged;
    while (a) {
        if (!b)
            break;
        if (compare(a, b) <= 0) {
            last->next = a;
            last = a;
            a = a->next;
        } else {
            last->next = b;
            last = b;
            b = b->next;
        }
    }
    if (b)
        last->next = b;
    else
        last->next = a;
    while (last->next)
        last = last->next;
    *end = last;
    return merged->next;
}

// A bottom-up merge sort of a linked list: runs of 1, 2, 4, ... elements merged in pairs until one run is left. Every
// caller passes 0 for the last argument, which was to receive the list's tail: the original does not read it.
// The other instantiations: src/misc/subq_1011c5b0.cpp, src/unwindmd/merge_sort.cpp.
// @ 0x1016ede0 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,44,40,41,42,43,46,45; lines docs/forced/1016ede0.txt
template<class T>
T *MscMergeSort(T *list, int (*compare)(T *, T *), T **)
{
    T *head = MscDummy(list);
    head->next = list;
    T *left = 0, *right = 0;
    for (int width = 1; left != head->next && right != head->next; width *= 2) {
        T *prev = head;
        T *run = head->next;
        while (run) {
            T *q = run;
            left = run;
            for (int i = 1; q->next && i < width; ++i)
                q = q->next;
            right = q->next;
            if (!right) {
                prev->next = left;
                right = 0;                  // it is null already; keeps the compiler from reading it back
                break;
            }
            q->next = 0;
            q = right;
            for (int i = 1; q->next && i < width; ++i)
                q = q->next;
            run = q->next;
            q->next = 0;
            T *last;
            prev->next = merge(left, right, compare, &last);
            prev = last;
        }
    }
    return head->next;
}
template Tuple *MscMergeSort<Tuple>(Tuple *, int (*)(Tuple *, Tuple *), Tuple **);
