// Data alignment of a symbol.

struct field_0c_block;
#pragma pack(push, 1)
struct tagSYMBOL {
    char pad_0[0x0c];
    field_0c_block *field_c;      // +0x0c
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
    signed char field_4c;       // +0x4c
    char pad_4d[5];             // +0x4d
    int field_52;               // +0x52
};
#pragma pack(pop)

extern int AlignmentInfo[];              // 0x103fa664: element 0 is the alignment override
extern long __fastcall alloalign(long);
extern unsigned long __fastcall align_from_coff_scn_align(unsigned long);

// @ 0x10122c70 open 94% regalloc: one extra stack slot for the type pointer and a different register for alignment across the COFF call
int __fastcall MdmDataAlignment(tagSYMBOL *sym)
{
    int nibble = (sym->flags_3b >> 5) & 0xf;
    if (nibble == 2)
        return 1 << (sym->flags_40 >> 4);

    int size = sym->field_1c;
    field_0c_block *type = sym->field_c;
    int align = 1;
    int bit = (sym->flags42 >> 5) & align;
    if (bit)
        return align << (sym->flags_40 >> 4);

    // The branch above has ruled out a nonzero bit. The override test reuses that zero.
    if (AlignmentInfo[0] == bit) {
        if ((sym->storageFlags >> 5) & 1) {
            // Both comparisons clamp the size to eight, as in the cold path.
            size = sym->field_68;
            if (size > 8)
                size = 8;
            if (size < 8)
                size = 8;
        }
        int natural;
        if (size >= 8 && type->field_43 == 4 && !(sym->field_20 & 0x400))
            natural = 8;
        else
            natural = type->field_43;
        if (size >= 8 && !(sym->field_20 & 0x400)) {
            if (natural > 8)
                return 8;
            align = natural;
        } else {
            int minimum = size > 1 ? size : 1;
            int limit = natural > 4 ? 4 : natural;
            // The cold path repeats the winning clamp after comparing the two limits.
            if (minimum < limit)
                align = size > 1 ? size : 1;
            else
                align = natural > 4 ? 4 : natural;
        }
        return align == 3 ? 4 : align;
    }

    if (nibble == 3)
        return alloalign(size);
    align <<= sym->flags_40 >> 4;
    signed char kind = type->field_4c;
    if (kind != 0xe && kind != 0xa && (kind <= 0xf || kind > 0x14)) {
        if (size >= 64) {
            if (align < 16)
                align = 16;
        } else if (size >= 8) {
            if (align < 8)
                align = 8;
        } else if (size >= 2 && align < 4)
            align = 4;
    }

    unsigned long flags = type->field_52;
    if (flags & 0xf00000) {
        int coff = align_from_coff_scn_align(flags);
        if (align >= coff)
            return coff;
    }
    return align;
}
