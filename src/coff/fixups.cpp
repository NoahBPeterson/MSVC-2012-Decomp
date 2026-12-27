// build: /Ob1
#include "context.h"
struct tagMOD {
    char field_0[0x398];
    unsigned char flags;
};
struct tagSYMBOL;
unsigned long coff_fixup_helper(tagSYMBOL *, unsigned short, unsigned char);

void CoffEmitRelocation(tagSYMBOL *, unsigned long, unsigned long, unsigned short);
struct DATABUF {
    void Fixup(unsigned long, tagSYMBOL *, unsigned short);
    void CoffEmitRelocation(tagSYMBOL *, unsigned long, unsigned long, unsigned short);
};

// Both module modes use IMAGE_REL_AMD64_TOKEN in this build.
// @ 0x1011e540 exact
unsigned short coff_tokenFixupType()
{
    if (tlsContext.module->flags & 2)
        return 0xd;
    return 0xd;
}

// @ 0x100c3fc0 exact
void DATABUF::Fixup(unsigned long offset, tagSYMBOL *sym, unsigned short type)
{
    CoffEmitRelocation(sym, offset, coff_fixup_helper(sym, type, 0), type);
}

// @ 0x100c4130 forced frame align pad
void coff_fixup(unsigned long offset, tagSYMBOL *sym, unsigned short type)
{
    CoffEmitRelocation(sym, offset, coff_fixup_helper(sym, type, 0), type);
}

// @ 0x100c45c0 forced frame align pad
void coff_fixTokenOffset(unsigned long offset, tagSYMBOL *sym, unsigned char useCurrent)
{
    unsigned short type = coff_tokenFixupType();
    CoffEmitRelocation(sym, offset, coff_fixup_helper(sym, type, useCurrent), type);
}

// @ 0x100c4b20 exact
void coff_fixfaroffset48(unsigned long offset, tagSYMBOL *sym)
{
    if (tlsContext.module) {
        coff_fixup(offset, sym, 0xb);     // SECREL: 32-bit section-relative offset
        coff_fixup(offset + 4, sym, 0xa); // SECTION: 16-bit section number
    } else {
        coff_fixup(offset, sym, 0xb);
        coff_fixup(offset + 4, sym, 0xa);
    }
}
