#include "context.h"
struct tagSYMBOL {
    char field_0[0x24];
    unsigned index;
};
#pragma pack(push, 2)
struct _IMAGE_RELOCATION {
    unsigned address, index;
    unsigned short type;
};
#pragma pack(pop)
struct tagCOFF_RELOC {
    int count, capacity;
    tagCOFF_RELOC *next;
    _IMAGE_RELOCATION records[1];
};
struct DATABUF {
    DATABUF *next;
    unsigned start;
    char field_8[8];
    tagCOFF_RELOC *relocs;
    void FixX8664Offset32nb(unsigned long, tagSYMBOL *);
};
tagCOFF_RELOC *CoffGetNextRelocCommon(tagCOFF_RELOC *);
void HashRelocInsert(tagSYMBOL *, _IMAGE_RELOCATION *);
struct FixupState {
    unsigned long offset;
    short type;
    unsigned short kind;
    DATABUF *buf;
};

// @ 0x100c4080 exact
void code_fixaddr32nb(unsigned long offset, tagSYMBOL *sym, unsigned short type, unsigned short)
{
    (*(FixupState *)tlsContext.fixup).offset = offset;
    (*(FixupState *)tlsContext.fixup).type = type;
    (*(FixupState *)tlsContext.fixup).kind = 3;
    (*(FixupState *)tlsContext.fixup).buf->FixX8664Offset32nb(offset, sym);
    _IMAGE_RELOCATION *reloc = tlsContext.newReloc;
    tlsContext.newReloc = 0;
    tlsContext.lastReloc = reloc;
}

// @ 0x100c3e70 exact
void code_fixrelative(unsigned long offset, tagSYMBOL *sym)
{
    (*(FixupState *)tlsContext.fixup).offset = offset;
    (*(FixupState *)tlsContext.fixup).type = -1;
    DATABUF *buf = (*(FixupState *)tlsContext.fixup).buf;
    unsigned index = sym->index;
    unsigned address = buf->start + offset;
    tagCOFF_RELOC *chunk = buf->relocs = CoffGetNextRelocCommon(buf->relocs);
    _IMAGE_RELOCATION *record = &chunk->records[chunk->count - 1];
    tlsContext.newReloc = record;
    record->address = address;
    record->index = index;
    record->type = 4;
    if (!index)
        HashRelocInsert(sym, record);
    _IMAGE_RELOCATION *reloc = tlsContext.newReloc;
    tlsContext.newReloc = 0;
    tlsContext.lastReloc = reloc;
}

// @ 0x100c3f00 forced 0,1,6,7,8,2,3,4,5
void value(__int64 number, int size)
{
    switch (size) {
    case 0: return;
    case 1: *tlsContext.codeCursor = (char)number; break;
    case 2: *(short *)tlsContext.codeCursor = (short)number; break;
    case 4: *(long *)tlsContext.codeCursor = (long)number; break;
    default: *(__int64 *)tlsContext.codeCursor = number; break;
    }
    tlsContext.codeCursor += size;
}
