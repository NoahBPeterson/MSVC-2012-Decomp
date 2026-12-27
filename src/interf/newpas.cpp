// build: ltcg
// interf.obj: allocate a PAS index covering a range of values.
#include "internal.h"

extern __declspec(thread) int tls_dcf4;
extern __declspec(thread) int tls_ebc0;
extern __declspec(thread) unsigned tls_ec48;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled {
public:
    T value;
};
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
struct PasWord { unsigned lo, hi; };
extern __declspec(thread) PasWord *tls_ec1c;

unsigned ItfNewPASAux(unsigned counter, long a, unsigned b, unsigned c, unsigned d, unsigned e);

// The whole index goes on to ItfNewPASAux, which copies the set of interferences of the old one; `index` is the
// place in the table of fields.
// @ 0x101724a0 forced 0,1,2,3,4,6,5; copyprop L3#26 off; copyprop L4#8 off; copyprop L8#1 off; reg _pas$1 ecx; reg _index$1 edi; reg _delta$1 ebx; reg t220 eax; reg t221 esi; reg t217 eax; reg t219 edx
unsigned __fastcall ItfNewPAS(unsigned pas, long delta, unsigned extra)
{
    unsigned long index = pas;
    if (tls_dcf4 && !FWvmSafe.value && tls_ebc0 && index >= tls_ec48) {
        index -= tls_ec48;
        delta += tls_ec1c[index * 2 + 1].hi;
        return ItfNewPASAux(tls_ec1c[index * 2].hi, delta, extra, tls_ec1c[index * 2].lo, pas, 0);
    }
    return index;
}
