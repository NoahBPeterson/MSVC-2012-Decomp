// Emits a fixup referencing the image base symbol and writes a zero 4-byte placeholder value.
#include "context.h"
struct tagSYMBOL;

class DATABUF {
public:
    void Fixup(unsigned long offset, tagSYMBOL *sym, unsigned short type);
};

void __fastcall value(__int64 val, int size);

// @ 0x100c3f80 exact
void __fastcall labelimagebase(tagSYMBOL *sym)
{
    if (tlsContext.fixups)
        tlsContext.tls_115dc->Fixup(0, sym, 3);
    value(0, 4);
}
