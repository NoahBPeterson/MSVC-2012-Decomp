// Puts an emitted symbol into its data buffer when symbol emission is deferred, and attaches the buffers to their segments.
struct DATABUF;
struct tagSYMBOL {
    char field_0[0x36];
    unsigned char emitted : 1;
};
void CoffAppendSymbolToDataBuf(DATABUF *, tagSYMBOL *);
void CoffAttachDataBuffersToSegments();
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
struct SymbolEmission {
    static AccessControlled<bool, ValidateNoWorkerWrite> DeferSymbolEmission;
};

// @ 0x1022c8a0 exact
extern "C" void sub_1022c8a0(tagSYMBOL *symbol, DATABUF *buffer)
{
    if (SymbolEmission::DeferSymbolEmission.value && symbol->emitted)
        CoffAppendSymbolToDataBuf(buffer, symbol);
    CoffAttachDataBuffersToSegments();
}
