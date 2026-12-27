// build: /Zc:wchar_t-
// Metadata field RVA lookup.

struct IMDInternalImport;

struct tagCILMETASCOPE {
    unsigned char field_0[0x18];
    IMDInternalImport *p18;
};

// The metadata import interface. Slots are counted in dwords; only the ones
// called here are named.
struct IMDInternalImport {
    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual void vf2() = 0;
    virtual void vf3() = 0;
    virtual void vf4() = 0;
    virtual void vf5() = 0;
    virtual void vf6() = 0;
    virtual void vf7() = 0;
    virtual void vf8() = 0;
    virtual void vf9() = 0;
    virtual void vf10() = 0;
    virtual void vf11() = 0;
    virtual void vf12() = 0;
    virtual void vf13() = 0;
    virtual void vf14() = 0;
    virtual void vf15() = 0;
    virtual void vf16() = 0;
    virtual void vf17() = 0;
    virtual void vf18() = 0;
    virtual void vf19() = 0;
    virtual void vf20() = 0;
    virtual void vf21() = 0;
    virtual void vf22() = 0;
    virtual void vf23() = 0;
    virtual void vf24() = 0;
    virtual void vf25() = 0;
    virtual void vf26() = 0;
    virtual void vf27() = 0;
    virtual void vf28() = 0;
    virtual void vf29() = 0;
    virtual void vf30() = 0;
    virtual void vf31() = 0;
    virtual void vf32() = 0;
    virtual void vf33() = 0;
    virtual void vf34() = 0;
    virtual void vf35() = 0;
    virtual void vf36() = 0;
    virtual void vf37() = 0;
    virtual void vf38() = 0;
    // slot 39 (0x9c)
    virtual int __stdcall GetRVA(unsigned long token, unsigned long *rva, unsigned long *implFlags) = 0;
    virtual void vf40() = 0;
    virtual void vf41() = 0;
    virtual void vf42() = 0;
    virtual void vf43() = 0;
    virtual void vf44() = 0;
    virtual void vf45() = 0;
    virtual void vf46() = 0;
    virtual void vf47() = 0;
    virtual void vf48() = 0;
    virtual void vf49() = 0;
    virtual void vf50() = 0;
    virtual void vf51() = 0;
    virtual void vf52() = 0;
    virtual void vf53() = 0;
    virtual void vf54() = 0;
    virtual void vf55() = 0;
    virtual void vf56() = 0;
    // slot 57 (0xe4): field properties; the flags come out in the sixth argument
    virtual int __stdcall md_0xe4(unsigned long token, unsigned long, unsigned long,
        unsigned long, unsigned long, unsigned long *flags, unsigned long,
        unsigned long, unsigned long, unsigned long, unsigned long) = 0;
};

void __fastcall assert(const unsigned short *file, int line);

// @ 0x101f01e0 forced 0,4,5,7,8,6,2,3,1
unsigned long __fastcall IMetaGetFieldRVA(tagCILMETASCOPE *scope, unsigned long token)
{
    unsigned long flags;
    unsigned long rva;
    if (scope->p18->md_0xe4(token, 0, 0, 0, 0, &flags, 0, 0, 0, 0, 0) < 0) {
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\imeta.cpp", 0x139a);
        return 0;
    }
    if ((flags & 0x100) == 0)
        return 0;
    if (scope->p18->GetRVA(token, &rva, 0) < 0) {
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\imeta.cpp", 0x139f);
        return 0;
    }
    return rva;
}
