// Data alignment of a symbol.
// @ 0x10122c70 open 84%

#pragma pack(push, 1)
struct tagSYMBOL {
    char pad_0[0x0c];
    unsigned long field_c;      // +0x0c
    char pad_10[0x1c - 0x10];   // +0x10
    int field_1c;               // +0x1c
    int field_20;               // +0x20
    char pad_24[0x3b - 0x24];   // +0x24
    unsigned long flags_3b;     // +0x3b
    unsigned char storageFlags; // +0x3f
    unsigned char flags_40;     // +0x40: alignmentLog2 in the high nibble
    char pad_41;                // +0x41
    unsigned char flags42;      // +0x42
    char pad_43[0x68 - 0x43];   // +0x43
    int field_68;               // +0x68
};
#pragma pack(pop)

#pragma pack(push, 1)
struct field_0c_block {
    char pad_0[0x43];
    int field_43;               // +0x43
    char pad_47[5];             // +0x47
    unsigned char field_4c;     // +0x4c
    char pad_4d[5];             // +0x4d
    int field_52;               // +0x52
};
#pragma pack(pop)

extern int AlignmentInfo[];              // 0x103fa664: element 0 is the alignment override
extern int __fastcall alloalign(int);
extern unsigned __fastcall align_from_coff_scn_align(unsigned);

int __fastcall MdmDataAlignment(tagSYMBOL *sym)
{
    int align = 1;                         // edx: the running alignment power of two
    int nibble = (sym->flags_3b >> 5) & 0xf;

    if (nibble == 2)
        return 1 << (sym->flags_40 >> 4);  // block at 0x10122d16

    int bit42 = (sym->flags42 >> 5) & align;   // eax, with edx still 1
    if (bit42 != 0)
        return 1 << (sym->flags_40 >> 4);      // block at 0x10122d2f

    int size_field = sym->field_1c;            // esi
    field_0c_block *type = (field_0c_block *)(void *)sym->field_c;   // edi

    if (AlignmentInfo[0] == bit42) {           // eax is 0 here: the rare cold block
        int four = 4;                          // ecx
        int t = (sym->storageFlags >> 5) & 1;  // eax
        int esi_local = size_field;
        if (t != 0) {
            esi_local = sym->field_68;
            if (esi_local > t)
                esi_local = t;
            if (esi_local < t)
                esi_local = t;
        }
        int edi_local;
        if (esi_local >= t && (sym->field_20 & 0x400) == 0 && type->field_43 == four)
            edi_local = t;
        else
            edi_local = type->field_43;
        if (esi_local >= t && (sym->field_20 & 0x400) == 0 && edi_local > t)
            return t;
        int edx2;
        if (esi_local < t || (sym->field_20 & 0x400) != 0) {
            int ebx_local = esi_local > 1 ? esi_local : 1;
            int eax_local = edi_local > four ? four : edi_local;
            edx2 = ebx_local >= eax_local ? edi_local : ebx_local;
        } else
            edx2 = edi_local;
        if (edx2 == 3)
            edx2 = four;
        return edx2;
    }

    if (nibble == 3)
        return alloalign(size_field);            // block at 0x10122d24

    align <<= (sym->flags_40 >> 4);            // edx = 1 << alignmentLog2

    unsigned char kind = type->field_4c;       // al
    bool test_path;
    if (kind == 0xe)
        test_path = true;
    else if (kind == 0xa)
        test_path = true;
    else if (kind > 0xf) {
        if (kind <= 0x14)
            test_path = true;
        else
            test_path = false;
    } else
        test_path = false;

    if (!test_path) {
        if (size_field >= 0x40) {
            if (align < 0x10)
                align = 0x10;
        } else if (size_field < 8) {
            if (size_field >= 2 && align < 4)
                align = 4;
        } else {
            if (align < 8)
                align = 8;
        }
    }

    unsigned long type_flags = type->field_52; // ecx
    if (type_flags & 0xf00000) {
        unsigned coff = align_from_coff_scn_align(type_flags);
        if (align < (int)coff)
            return align;
        return (int)coff;
    }
    return align;
}
