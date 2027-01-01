// Whole-program-link (LTCG) timing in ltcg.obj.
#include "fesymbol.h"

extern "C" __declspec(dllimport) unsigned __int64 __stdcall InterlockedCompareExchange64(volatile unsigned __int64 *, unsigned __int64, unsigned __int64);


template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<unsigned __int64, ValidateNoWorkerWrite> g_103e7f78;   // the tick total, changed only through the compare-exchange

// @ 0x1019acd0 exact
void __fastcall LtcgStartFunction(tagSYMBOL *sym)
{
    __int64 add = (unsigned short)sym->ticks;
    unsigned __int64 old;
    do {
        old = g_103e7f78.value;
    } while (InterlockedCompareExchange64(&g_103e7f78.value, old + add, old) != old);
}
