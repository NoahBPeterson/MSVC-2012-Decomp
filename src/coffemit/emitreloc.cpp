// Populates a COFF relocation record and inserts it into the relocation hash when symbol index is zero.
#include "context.h"
struct tagSYMBOL;

#pragma pack(push, 2)
struct _IMAGE_RELOCATION {
    unsigned long VirtualAddress;   // 0x00
    unsigned long SymbolTableIndex; // 0x04
    unsigned short Type;            // 0x08
};
#pragma pack(pop)

void __fastcall HashRelocInsert(tagSYMBOL *sym, _IMAGE_RELOCATION *reloc);

// @ 0x1011a580 forced 0,2,1; frame align pad
void __fastcall CoffEmitRelocationCommon(
    _IMAGE_RELOCATION *reloc, tagSYMBOL *sym, unsigned long va, unsigned long symIdx, unsigned short type)
{
    tlsContext.newReloc = reloc;
    reloc->VirtualAddress = va;
    reloc->SymbolTableIndex = symIdx;
    reloc->Type = type;
    if (!symIdx)
        HashRelocInsert(sym, reloc);
}
