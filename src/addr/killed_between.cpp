#include "fleet/tuple_s012.h"
#include "context.h"
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
int ItfPartialInterf(Tuple *, Tuple *);

// @ 0x101b0270 forced 0,9,10,12,13,1,2,3,4,5,6,7,8,11
int AdrKilledBetween(Tuple *address, Tuple *start, Tuple *end, tagSYM *)
{
    for (Tuple *t = start->next; t != end; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR) {
            Tuple *dst = t->dst;
            if (!dst)
                continue;
            int enabled = tlsContext.optimizing;
            do {
                if (!enabled || FWvmSafe.value || ItfPartialInterf(dst, address))
                    return 1;
                dst = dst->next;
            } while (dst);
        }
    }
    return 0;
}
