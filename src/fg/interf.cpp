// Interface-info tuples: find the interface data shared by two tuples, and merge two lists.
#include "fleet/tuple_s033.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// @ 0x101788f0 forced 0,1,2,8,13,7,9,3,4,14,21,16,18,15,20,12,5,6,10,11,19,17,22,23; counts entry=1000 bi@1.0=0:0:0 bi@13.0=0:0:0 fill; speed off; reg kind bl; reg t2 eax; shrinkwrap off
Tuple *__fastcall FgGetInterfInfoToMerge(Tuple *t1, Tuple *t2)
{
    Tuple *result = nullptr;
    Tuple *p1 = t1;
    Tuple *head = t2;
    while (p1) {
        unsigned char kind = p1->kind;
        if (kind == 6 || kind == 0xb) {
            Tuple *p2 = head;
            while (p2) {
                if (kind == 6 && p2->kind == 6 && p1->field_28 == p2->field_28)
                    break;
                _ReadWriteBarrier(); // Keep the second kind check on the mismatch path.
                if (kind == 0xb && p2->kind == 0xb && p1->field_24 == p2->field_24)
                    break;
                p2 = p2->next;
            }
            if (!p2) {
                Tuple *set = Tuple::MakeSymSet(kind == 6 ? p1->field_28 : p1->field_24);
                set->next = result;
                result = set;
            }
        }
        p1 = p1->next;
    }
    return result;
}

// @ 0x10178800 forced 0,1,3,4,5,7,11,12,13,33,34,9,10,17,18,20,21,22,23,25,26,28,2,29,30,35,8,14,16,19,24,31,27,32/6,15; frame align pad; reg _a$1 edi; reg _b$1 esi; counts entry=1000 bi@1.0=0:0:0 fill; speed off
void __fastcall FgMergeInterferenceInfo(Tuple *first, Tuple *a, Tuple *second, Tuple *b, Tuple *stop)
{
    while (a && b) {
        while ((a->kind == 0x1a || a->kind == 0x16) && a != first)
            a = a->prev;
        while ((b->kind == 0x1a || b->kind == 0x19 || b->kind == 0x16 || b == stop) && b != second)
            b = b->prev;
        if (!(a->flags & TUPLE_IS_INSTR))
            break;

        Tuple *list = FgGetInterfInfoToMerge(a->dst, b->dst);
        Tuple *item = list;
        while (list) {
            list = list->next;
            item->next = 0;
            Tuple::AppendDst(b, item);
            item = list;
        }
        list = FgGetInterfInfoToMerge(a->src, b->src);
        item = list;
        while (list) {
            list = list->next;
            item->next = 0;
            Tuple::AppendSrc(b, item);
            item = list;
        }
        while ((a->kind == 0x1a || a->kind == 0x16) && a != first)
            a = a->prev;
        while ((b->kind == 0x1a || b->kind == 0x16) && b != second)
            b = b->prev;
        if (a == first || b == second)
            break;
        a = a->prev;
        b = b->prev;
    }
}
