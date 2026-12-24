// build: ltcg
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

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };

extern AccessControlled<int, ValidateNoWorkerWrite> AlignmentInfo;

// The two callees as in coff/coff.cpp and mdmisc/matches.cpp. They stand here because the whole-program link knows that
// they leave edx alone.
__declspec(noinline) unsigned long __fastcall align_from_coff_scn_align(unsigned long flags)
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

__declspec(noinline) long __fastcall alloalign(long n)
{
    if (n < 0) return 8;
    switch (n) {
    case 0: case 1: return 1;
    case 2: return 2;
    case 3: case 4: return 4;
    default: return 8;
    }
}

#define min(a, b) ((a) < (b) ? (a) : (b))
#define max(a, b) ((a) > (b) ? (a) : (b))

// A bit-field kept in a register before it is tested; `one` is the 1 that the caller holds already.
static __forceinline int Bit(unsigned flags, int one)
{
    int bit = (flags >> 5) & one;
    __assume(bit < 2);
    return bit;
}

// @ 0x10122c70 forced 0,2,4,30,32,33,34,36,39,40,45,48,49,35,37,38,42,43,44,41,1,31,47,3/46,5,6,7,9,8,10,11,12,13,14,15,16,17~,19,20,21,22,23,24,25,26,18,27,28,29; reg _sym$1 ebx; reg _type$1 edi
int __fastcall MdmDataAlignment(tagSYMBOL *sym)
{
    int nibble = (sym->flags_3b >> 5) & 0xf;
    if (nibble == 2)
        return 1 << (sym->flags_40 >> 4);

    int size = sym->field_1c;
    field_0c_block *type = sym->field_c;
    int align = 1;
    int bit = Bit(sym->flags42, align);
    if (bit) {
        align <<= sym->flags_40 >> 4;
    } else if (AlignmentInfo.value == bit) {
        if (Bit(sym->storageFlags, align)) {
            int stored = sym->field_68;
            size = max(8, min(8, stored));
        }
        int natural;
        if (size >= 8 && type->field_43 == 4 && !(sym->field_20 & 0x400))
            natural = 8;
        else
            natural = type->field_43;
        if (size >= 8 && !(sym->field_20 & 0x400))
            align = min(8, natural);
        else
            align = min(max(size, 1), min(4, natural));
        if (align == 3)
            align = 4;
    } else if (nibble == 3) {
        align = alloalign(size);
    } else {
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
                align = coff;
        }
    }
    return align;
}
