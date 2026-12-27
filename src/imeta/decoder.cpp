// build: /Oi
// DecoderInit from imeta.obj: fills a COR_ILMETHOD_DECODER for a method header.
#include <string.h>

struct COR_ILMETHOD_SECT {
    unsigned char flags;
    const COR_ILMETHOD_SECT *Next() const;
};
struct tagCOR_ILMETHOD_FAT {
    unsigned char first;
    unsigned char field_1;
    unsigned short field_2;
    unsigned field_4;
    const COR_ILMETHOD_SECT *GetSect() const;
    bool IsFat() const;
};
struct tagCOR_ILMETHOD_TINY {
    unsigned char first;
    bool IsTiny() const;
};
struct FatHeader {
    unsigned char first;
    unsigned char field_1;
    unsigned short field_2;
    unsigned field_4;
    unsigned field_8;
};
struct COR_ILMETHOD_DECODER {
    FatHeader header;
    const unsigned char *field_c;
    unsigned field_10[2];
    const COR_ILMETHOD_SECT *eh;
    const COR_ILMETHOD_SECT *field_1c;
};

// @ 0x101f20c0 exact
void __fastcall sub_101f20c0(COR_ILMETHOD_DECODER *decoder, const unsigned char *code);
void __fastcall sub_101f20c0(COR_ILMETHOD_DECODER *decoder, const unsigned char *code)
{
    memset(decoder, 0, sizeof(*decoder));
    // Tiny header: one byte, kind 2, size in the high six bits.
    if (((tagCOR_ILMETHOD_TINY *)code)->IsTiny()) {
        decoder->header.field_2 = 8;
        decoder->field_c = code + 1;
        decoder->header.field_4 = code[0] >> 2;
        decoder->header.field_1 &= 0xf0;
        decoder->header.first = 2;
        return;
    }
    if (!((tagCOR_ILMETHOD_FAT *)code)->IsFat()) return;
    decoder->header = *(FatHeader *)code;
    decoder->field_c = code + (code[1] >> 4) * 4;
    if ((code[1] & 0xf0) >= 0x30) {
        const COR_ILMETHOD_SECT *sect = ((tagCOR_ILMETHOD_FAT *)code)->GetSect();
        decoder->field_1c = sect;
        // An EH section (kind 1) is recorded, with the following section after it.
        if (sect && (sect->flags & 0x3f) == 1) {
            decoder->eh = sect;
            decoder->field_1c = sect->Next();
        }
    }
}
