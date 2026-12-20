// Record a relocation for a code fixup, then hand it over for the next instruction.
struct tagSYMBOL { char field_0[0x24]; unsigned long symbolIndex; };

#pragma pack(push, 2)
struct _IMAGE_RELOCATION {
    unsigned long VirtualAddress;
    unsigned long SymbolTableIndex;
    unsigned short Type;
};
#pragma pack(pop)
struct tagCOFF_RELOC {
    unsigned used;
    unsigned capacity;
    tagCOFF_RELOC *next;
    _IMAGE_RELOCATION entries[1];
};
tagCOFF_RELOC *CoffGetNextRelocCommon(tagCOFF_RELOC *);
void __fastcall HashRelocInsert(tagSYMBOL *sym, _IMAGE_RELOCATION *reloc);

struct DATABUF {
    int field_0;
    unsigned long baseOffset;
    char field_8[8];
    tagCOFF_RELOC *relocations;
};

extern __declspec(thread) unsigned long tls_115d4;
extern __declspec(thread) short tls_115d8;
extern __declspec(thread) DATABUF *tls_115dc;
extern __declspec(thread) _IMAGE_RELOCATION *tls_58f8;
extern __declspec(thread) _IMAGE_RELOCATION *tls_115d0;

// @ 0x100c3e70 open 80% schedule: tls_115d4 store is placed after the tls_115d8 store and tls_115dc load, original stores it first
void __fastcall code_fixrelative(unsigned long off, tagSYMBOL *sym)
{
    tls_115d4 = off;
    tls_115d8 = -1;
    unsigned long index = sym->symbolIndex;
    unsigned long va = tls_115dc->baseOffset + off;
    DATABUF *buf = tls_115dc;
    buf->relocations = CoffGetNextRelocCommon(buf->relocations);
    _IMAGE_RELOCATION *reloc = &buf->relocations->entries[buf->relocations->used - 1];
    tls_58f8 = reloc;
    reloc->VirtualAddress = va;
    reloc->SymbolTableIndex = index;
    reloc->Type = 4;
    if (!index)
        HashRelocInsert(sym, reloc);
    tls_115d0 = tls_58f8;
    tls_58f8 = 0;
}
