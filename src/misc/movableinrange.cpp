// misc.obj: whether a tuple may move within a range.

class Tuple {
public:
    char field_0[4];
    Tuple *next;                         // 0x04
};

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

extern __declspec(thread) int tls_dcf4;  // the pass that may move tuples
int ItfMovableInRange(Tuple *first, Tuple *last, Tuple *other);

// A tuple at the start of the range always may; any other only in a pass that moves tuples, when the
// whole-program view of volatile accesses is off.
// @ 0x101acb80 forced 0,1,6,2,3,4,5
int MscMovableInRange(Tuple *t, Tuple *range, Tuple *other)
{
    if (t == range->next)
        return 1;
    if (tls_dcf4 && !FWvmSafe.value)
        return ItfMovableInRange(t, range, other);
    return 0;
}
