// Populates a COFF relocation record and inserts it into the relocation hash when symbol index is zero.
struct tagSYMBOL;

#pragma pack(push, 2)
struct _IMAGE_RELOCATION {
    unsigned long VirtualAddress;   // 0x00
    unsigned long SymbolTableIndex; // 0x04
    unsigned short Type;            // 0x08
};
#pragma pack(pop)

void __fastcall HashRelocInsert(tagSYMBOL *sym, _IMAGE_RELOCATION *reloc);
extern __declspec(thread) _IMAGE_RELOCATION *tls_58f8;

// @ 0x1011a580 open 77% frame: whole body; original reserves a dead push ecx/pop ecx frame slot and moves HashRelocInsert after the epilogue
void __fastcall CoffEmitRelocationCommon(
    _IMAGE_RELOCATION *reloc, tagSYMBOL *sym, unsigned long va, unsigned long symIdx, unsigned short type)
{
    tls_58f8 = reloc;
    reloc->VirtualAddress = va;
    reloc->SymbolTableIndex = symIdx;
    reloc->Type = type;
    if (!symIdx)
        HashRelocInsert(sym, reloc);
}
