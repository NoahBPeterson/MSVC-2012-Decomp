// COFF symbol and relocation helpers.
#include "context.h"

struct tagSYMBOL;

extern void coff_setsection(tagSYMBOL *);
extern void IfilePutNbytes(const char *, unsigned int, int);

#pragma pack(push, 1)
struct tagSYMBOL {
    char pad[0x18];
    unsigned long section_size; // +0x18
    char pad2[0x34 - 0x1c];
    unsigned char subclass;    // +0x34
    unsigned char classtype;   // +0x35
    char pad3[5];
    int flags;                 // +0x3b, deliberately unaligned like the original
};
#pragma pack(pop)

struct tagMOD {
    char pad[0x398];
    unsigned char flags;
};

// Nothing to do for an object file. The linker keeps one empty function, enop_v, for these and those of emit.obj.
struct DATABUF;
void coff_entry(tagSYMBOL *, DATABUF *) {}
void coff_entryend(tagSYMBOL *) {}

// @ 0x101b64e0 exact
unsigned short __fastcall coff_type(tagSYMBOL *s)
{
    if (s->subclass == 3) {
        unsigned char c = (unsigned char)(s->classtype - 0x54);
        if (c <= 2)
            return 0x20;
    }
    if (s->subclass == 4) {
        int f = s->flags;
        if (!(f & 0x400))
            return 0x20;
        if ((tlsContext.module->flags & 2) && tlsContext.managed != 0)
            return 0x20;
        if (f & 0x800)
            return 0x20;
    }
    return 0;
}

// @ 0x101b6240 forced 0,10,12,13,14,15,16,17,18,19,20,21,22,23,24,11,1,2,3,4,5,6,7,8,9
unsigned long align_from_coff_scn_align(unsigned long flags)
{
    unsigned long a = flags & 0xf00000;
    if (a > 0x800000) {
        switch (a) {
        case 0x900000: return 0x100;
        case 0xa00000: return 0x200;
        case 0xb00000: return 0x400;
        case 0xc00000: return 0x800;
        case 0xd00000: return 0x1000;
        default: return 0x2000;
        }
    }
    if (a == 0x800000) return 0x80;
    switch (a) {
    case 0x100000: return 1;
    case 0x200000: return 2;
    case 0x300000: return 4;
    case 0x400000: return 8;
    case 0x500000: return 0x10;
    case 0x600000: return 0x20;
    default: return 0x40;
    }
}

// @ 0x101b6300 exact
unsigned char coff_comdat_type(unsigned char c)
{
    switch (c) {
    case 2: return 2;
    case 1: return 1;
    case 3: return 3;
    case 4: return 4;
    case 5: return 5;
    case 6: return 6;
    case 7: return 7;
    case 8: return 8;
    default: __assume(0);
    }
}

struct DATABUF {
    int field0, field4, field8, fieldc, field10, field14, field18;
    int field1c, field20, field24, field28, field2c;
    void FixTokenOffset(unsigned long, tagSYMBOL *, unsigned char);
    void CoffEmitRelocation(tagSYMBOL *, unsigned long, unsigned long, unsigned short);
};

extern unsigned short coff_tokenFixupType();
extern unsigned long coff_fixup_helper(tagSYMBOL *, unsigned short, unsigned char);

// @ 0x101b6210 exact
void DATABUF::FixTokenOffset(unsigned long off, tagSYMBOL *sym, unsigned char c)
{
    unsigned short t = coff_tokenFixupType();
    // The relocation type is pushed before evaluating the nested call.
    CoffEmitRelocation(sym, off, coff_fixup_helper(sym, t, 1), t);
}
