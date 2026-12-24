// The run-time library's look at the image it is linked into: is an address in a section that cannot be written?
// build: /O2 /GS

typedef unsigned char byte;

struct DosHeader {
    unsigned short magic;
    char field_2[0x3a];
    long ntHeader;
};

struct NtHeaders {
    unsigned long signature;
    unsigned short machine;
    unsigned short sectionCount;
    char field_8[0xc];
    unsigned short optionalSize;
    unsigned short field_16;
    unsigned short optionalMagic;
};

struct Section {
    char name[8];
    unsigned long virtualSize;
    unsigned long virtualAddress;
    char field_10[0x14];
    unsigned long characteristics;
};

extern "C" DosHeader g_10000000;       // __ImageBase
extern "C" unsigned long __cdecl _exception_code();
#pragma intrinsic(_exception_code)

// @ 0x101b5b50 exact
extern "C" int __cdecl _ValidateImageBase(byte *base)
{
    if (((DosHeader *)base)->magic != 0x5a4d)
        return 0;
    NtHeaders *nt = (NtHeaders *)(base + ((DosHeader *)base)->ntHeader);
    if (nt->signature != 0x4550)
        return 0;
    return nt->optionalMagic == 0x10b;
}

// @ 0x101b5a40 exact
extern "C" Section *__cdecl _FindPESection(byte *base, unsigned long rva)
{
    NtHeaders *nt = (NtHeaders *)(base + ((DosHeader *)base)->ntHeader);
    Section *section;
    unsigned i;
    for (i = 0, section = (Section *)((byte *)&nt->optionalMagic + nt->optionalSize); i < nt->sectionCount; ++i, ++section) {
        if (rva >= section->virtualAddress && rva < section->virtualAddress + section->virtualSize)
            return section;
    }
    return 0;
}

// @ 0x101b5a90 exact
extern "C" int __cdecl _IsNonwritableInCurrentImage(byte *target)
{
    __try {
        if (!_ValidateImageBase((byte *)&g_10000000))
            return 0;
        Section *section = _FindPESection((byte *)&g_10000000, target - (byte *)&g_10000000);
        if (!section)
            return 0;
        return (section->characteristics & 0x80000000) == 0;
    } __except (_exception_code() == 0xc0000005) {
        return 0;
    }
}
