// Emits the distance between two symbols: a constant within one section, fixups across sections.
#include "context.h"
struct tagSYMBOL {
    char field_0[0xc];
    int section;                    // 0x0c
    char field_10[8];
    unsigned offset;                // 0x18
};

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
        if (a->section != b->section) {
            tlsContext.tls_115dc->Fixup(0, a, 0x10);
            tlsContext.tls_115dc->Fixup(0, b, 0xf);
        }
    }
    if (a->section == b->section)
        value((unsigned __int64)a->offset - b->offset, 4);
    else
        value(0, 4);
}
