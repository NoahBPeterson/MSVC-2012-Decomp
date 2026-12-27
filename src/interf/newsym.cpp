// interf.obj: make a PAS index for a symbol.
#include "internal.h"

extern __declspec(thread) int tls_index;
extern __declspec(thread) int tls_dcf4;
extern __declspec(thread) int tls_ebc0;
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;                              // FWvmSafe, an AccessControlled<int>

struct tagSYMBOL;
struct SymBack { int field_0; tagSYMBOL *sym; };
unsigned SSGetPASIndex(tagSYMBOL *symIndex);
unsigned ItfNewPASAux(unsigned counter, long a, unsigned b, unsigned c, unsigned d, unsigned e);

// @ 0x10047180 forced 0,1,2,3,4,6,5
unsigned __fastcall ItfNewSymPAS(tagSYM *sym, unsigned pas)
{
    unsigned index = SSGetPASIndex(((SymBack *)sym->field_c)->sym);
    if (tls_dcf4 && !FWvmSafe.value && tls_ebc0 && sym->field_c->field_10)
        return ItfNewPASAux(index, (unsigned)sym->field_28, pas, index, index, 0);
    return index;
}
