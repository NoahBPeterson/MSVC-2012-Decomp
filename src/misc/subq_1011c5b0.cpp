// build: /O2
#define VV 1
// build: /O2
// @ 0x1011c5b0 open 79%
struct tagSYMBOL;
struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *sym;
};
class SymbolEmission {
public:
    static int CompareSymListOrder(tagSYMLIST *, tagSYMLIST *);
    static int CompareSymOrderInternal(tagSYMBOL *, tagSYMBOL *);
};

template<class T>
__forceinline T *merge(T *left, T *right, int (*compare)(T *, T *), T **last)
{
    T head;
    T *tail = &head;
    while (left) {
        if (!right)
            break;
        int c;
        if (compare == SymbolEmission::CompareSymListOrder)
            c = SymbolEmission::CompareSymOrderInternal(left->sym, right->sym);
        else
            c = compare(left, right);
        if (c <= 0) {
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
    return head.next;
}

template<class T>
T *MscMergeSort(T *list, int (*compare)(T *, T *), T **last)
{
    T head;
    T *left = 0, *right = 0, *tail = 0;
    head.next = list;
    for (int k = 1; left != head.next && right != head.next; k *= 2) {
        T *prev = &head;
        T *p = head.next;
        while (p) {
            left = p;
            tail = p;
            for (int i = 1; tail->next && i < k; i++)
                tail = tail->next;
            right = tail->next;
            if (!right) {
                prev->next = left;
                break;
            }
            tail->next = 0;
            T *q = right;
            for (int i = 1; q->next && i < k; i++)
                q = q->next;
            p = q->next;
            q->next = 0;
            prev->next = merge(left, right, compare, &tail);
            prev = tail;
        }
    }
    if (last)
        *last = tail;
    return head.next;
}

template tagSYMLIST *MscMergeSort(tagSYMLIST *, int (*)(tagSYMLIST *, tagSYMLIST *), tagSYMLIST **);
