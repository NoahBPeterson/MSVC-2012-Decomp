// Puts an emitted symbol into its data buffer when symbol emission is deferred, and attaches the buffers to their segments.
#include "fesymbol.h"
struct DATABUF;
void CoffAppendSymbolToDataBuf(DATABUF *, tagSYMBOL *);
void CoffAttachDataBuffersToSegments();
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
struct SymbolEmission {
    static AccessControlled<bool, ValidateNoWorkerWrite> DeferSymbolEmission;
};

// @ 0x1022c8a0 exact
void sub_1022c8a0(tagSYMBOL *symbol, DATABUF *buffer)
{
    if (SymbolEmission::DeferSymbolEmission.value && symbol->emitted)
        CoffAppendSymbolToDataBuf(buffer, symbol);
    CoffAttachDataBuffersToSegments();
}
