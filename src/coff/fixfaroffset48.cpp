// Writes the two relocations of a 48-bit far offset, or hands them to the metadata fixups.
#include "context.h"
#include "fesymbol.h"
struct tagMOD;
struct tagSYMEXTRA {
    int field_0[3];
    long field_c;
    unsigned long field_10;
};
#pragma pack(push, 2)
struct _IMAGE_RELOCATION {
    unsigned long address;
    long index;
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
    unsigned long start;
    char field_8[8];
    tagCOFF_RELOC *relocs;
    void Fixup(unsigned long, tagSYMBOL *, unsigned short);
    void FixFarOffset48(unsigned long, tagSYMBOL *);
};
tagCOFF_RELOC *CoffGetNextRelocCommon(tagCOFF_RELOC *);
unsigned short coff_tokenFixupType();
void HashRelocInsert(tagSYMBOL *, _IMAGE_RELOCATION *);
static __forceinline void AddReloc(DATABUF *buf, unsigned long offset, tagSYMBOL *sym, unsigned short type)
{
    long index;
    if (type == coff_tokenFixupType())
        index = sym->storage == 4 ? sym->extra->field_c : (long)sym->token_51;
    else
        index = sym->index;
    unsigned long address = buf->start + offset;
    tagCOFF_RELOC *chunk = buf->relocs = CoffGetNextRelocCommon(buf->relocs);
    _IMAGE_RELOCATION *record = &chunk->records[chunk->count - 1];
    tlsContext.newReloc = record;
    record->address = address;
    record->index = index;
    record->type = type;
    if (!index)
        HashRelocInsert(sym, record);
}
// @ 0x1011e400 forced 0,2,6,7,8,9,13,14,15,16,17/1,3,4,5,10,11,12; reg t284 esi; reg _offset$2 ecx
void DATABUF::FixFarOffset48(unsigned long offset, tagSYMBOL *sym)
{
    if (tlsContext.managed) {
        Fixup(offset, sym, 0xb);
        Fixup(offset + 4, sym, 0xa);
        return;
    }
    AddReloc(this, offset, sym, 0xb);
    AddReloc(this, offset + 4, sym, 0xa);
}
