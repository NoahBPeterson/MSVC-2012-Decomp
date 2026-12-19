// Maps a section alignment byte count to its COFF SCN_ALIGN flag.

// @ 0x101219c0 open 87% layout: whole body; original splits at 0x80 under PGO, assumes power-of-two in the 0x20/0x40 cold path, and flips the sete/setne branchless 4096/8192 tail
unsigned long __fastcall coff_scn_align(unsigned int align)
{
    if (align <= 0x80) {
        switch (align) {
        case 1: return 0x100000;
        case 2: return 0x200000;
        case 4: return 0x300000;
        case 8: return 0x400000;
        case 16: return 0x500000;
        case 32: return 0x600000;
        case 64: return 0x700000;
        case 128: return 0x800000;
        }
    }
    switch (align) {
    case 256: return 0x900000;
    case 512: return 0xa00000;
    case 1024: return 0xb00000;
    case 2048: return 0xc00000;
    default: return align == 4096 ? 0xd00000 : 0xe00000;
    }
}
