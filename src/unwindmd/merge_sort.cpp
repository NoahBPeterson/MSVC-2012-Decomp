#include "unwind.h"
template<class T> T *merge(T *, T *, int (*)(T *, T *), T **);

// The wrap-list specialization never returns the tail to its caller.
// @ 0x10192b30 forced 0,1,2,3,4,7,13,14,15,16,5,6,8,9,11,12,10; frame align pad; reg width ebx; reg right edi; reg p esi; reg last edx
template<class T>
T *MscMergeSort(T *list, int (*compare)(T *, T *), T **)
{
    T head;
    T *tail = 0, *left = 0, *right = 0;
    head.next = list;
    for (int width = 1; left != head.next && right != head.next; width *= 2) {
        T *prev = &head;
        T *p = head.next;
        while (p) {
            T *q = p;
            left = p;
            for (int i = 1; q->next && i < width; ++i)
                q = q->next;
            right = q->next;
            if (!right) {
                prev->next = left;
                tail = q;
                break;
            }
            q->next = 0;
            q = right;
            for (int i = 1; q->next && i < width; ++i)
                q = q->next;
            p = q->next;
            q->next = 0;
            T *merged = merge(left, right, compare, &tail);
            T *last = tail;
            prev->next = merged;
            prev = last;
        }
    }
    return head.next;
}
template tagWRAPLST *MscMergeSort(tagWRAPLST *, int (*)(tagWRAPLST *, tagWRAPLST *), tagWRAPLST **);
