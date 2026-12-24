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

// tuple.obj's Tuple::MakeIntConst (0x100ae7a0).
__forceinline Tuple *Tuple::MakeIntConst(TupleType type, __int64 value)
{
    Tuple *p = tls_7bc;
    if (p) {
        tls_7bc = p->next;
        memset(p, 0, sizeof(IntConstTuple));
    } else {
        p = (Tuple *)getmem(0, sizeof(IntConstTuple));
    }
    __assume(p != 0);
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

// The merge of two sorted runs: stable, a tie takes the left run's element.
template<class T>
__forceinline T *merge(T *left, T *right, int (*compare)(T *, T *), T **last)
{
    T *head = MscDummy(left);
    T *tail = head;
    while (left) {
        if (!right)
            break;
        if (compare(left, right) <= 0) {
            tail->next = left;
            tail = left;
            left = left->next;
        } else {
            tail->next = right;
            tail = right;
            right = right->next;
        }
    }
    if (right)
        tail->next = right;
    else
        tail->next = left;
    while (tail->next)
        tail = tail->next;
    *last = tail;
    return head->next;
}

// A bottom-up merge sort of a linked list: runs of 1, 2, 4, ... elements merged in pairs until one run is left. Every
// caller passes 0 for the last argument, which was to receive the list's tail: the original does not read it.
// @ 0x1016ede0 open 81% regalloc: with `frame align on`, `counts entry=1000 bi@5.0=0:0:0 bi@17.0=0:0:0 bi@29.0=0:0:0 fill`, merge's `bi@25.0=0:0:0` and the block order forced, the blocks line up with the original's; the registers and stack slots (0x2c, ours 0x24) still differ
template<class T>
T *MscMergeSort(T *list, int (*compare)(T *, T *), T **)
{
    T *head = MscDummy(list);
    T *left = 0, *right = 0;
    head->next = list;
    for (int k = 1; left != head->next && right != head->next; k *= 2) {
        T *prev = head;
        T *p = head->next;
        while (p) {
            T *q = left = p;
            for (int i = 1; q->next && i < k; i++)
                q = q->next;
            right = q->next;
            if (!right) {
                prev->next = left;
                break;
            }
            q->next = 0;
            q = right;
            for (int i = 1; q->next && i < k; i++)
                q = q->next;
            p = q->next;
            q->next = 0;
            T *tail;
            prev->next = merge(left, right, compare, &tail);
            prev = tail;
        }
    }
    return head->next;
}
template Tuple *MscMergeSort<Tuple>(Tuple *, int (*)(Tuple *, Tuple *), Tuple **);
