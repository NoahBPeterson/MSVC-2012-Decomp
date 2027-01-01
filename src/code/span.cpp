// Emits the distance between two symbols: a constant within one section, fixups across sections.
#include "fesymbol.h"
#include "context.h"

class DATABUF {
public:
    void Fixup(unsigned long offset, tagSYMBOL *sym, unsigned short type);
};

void __fastcall value(__int64 val, int size);

// @ 0x10250fc0 exact
void __fastcall span(tagSYMBOL *a, tagSYMBOL *b, int)
{
    if (tlsContext.fixups) {
        tlsContext.tls_115dc->Fixup(0, a, 0xe);
        if (a->section_c_int != b->section_c_int) {
            tlsContext.tls_115dc->Fixup(0, a, 0x10);
            tlsContext.tls_115dc->Fixup(0, b, 0xf);
        }
    }
    if (a->section_c_int == b->section_c_int)
        value((unsigned __int64)a->offset_u - b->offset_u, 4);
    else
        value(0, 4);
}
