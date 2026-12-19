// Returns the maximum SIMD vector width in bytes based on target ISA flags.
struct TagModule {
    char pad_00[0x363];
    unsigned char hasSse; // 0x363
    unsigned char hasAvx; // 0x364
};

extern __declspec(thread) TagModule *tls_850;

// @ 0x1004f480 open 71% other: whole body; original accesses tls_850 via add eax,8 / mov eax,[eax+0x848] (inlined TLS struct helper) and places the non-float branch first
int __fastcall MscGetMaximumVectorSize(int isFloat)
{
    if (isFloat)
        return tls_850->hasAvx ? 0x20 : 0x10;
    return tls_850->hasSse ? 0x10 : 0;
}
