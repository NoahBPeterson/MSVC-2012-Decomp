// Checks whether a tuple can be moved across the given range.
class Tuple {
public:
    int pad_00;
    Tuple *next; // 0x04
};

int __fastcall ItfMovableInRange(Tuple *t, Tuple *rangeEnd, Tuple *target);

class ValidateNoWorkerWrite {};

template <class T, class V>
class AccessControlled {
public:
    T value;
};

extern __declspec(thread) int tls_dcf4;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

// @ 0x101acb80 forced 0,1,6,2,3,4,5
int __fastcall MscMovableInRange(Tuple *t, Tuple *rangeEnd, Tuple *target)
{
    if (t == rangeEnd->next)
        return 1;
    if (!tls_dcf4 || FWvmSafe.value)
        return 0;
    return ItfMovableInRange(t, rangeEnd, target);
}
