// build: /GS /Oi /Zc:wchar_t-
// Finds the reference to an assembly among those a module has already.
typedef unsigned short WCHAR;
struct _GUID;
extern "C" const _GUID IID_IMetaDataAssemblyImport;
extern "C" unsigned __cdecl wcslen(const WCHAR *);
extern "C" int __cdecl wcscmp(const WCHAR *, const WCHAR *);
#pragma intrinsic(wcslen, wcscmp)

struct IMetaDataEmit {
    virtual long __stdcall QueryInterface(const _GUID &, void **) = 0;
};
struct IMetaDataAssemblyImport {
    virtual long __stdcall QueryInterface(const _GUID &, void **) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall GetAssemblyProps() = 0;
    virtual long __stdcall GetAssemblyRefProps(unsigned assembly, const void **key, unsigned long *keySize, WCHAR *name, unsigned long nameSize,
                                               unsigned long *nameLength, void *metadata, const void **hash, unsigned long *hashSize,
                                               unsigned long *flags) = 0;
    virtual long __stdcall GetFileProps() = 0;
    virtual long __stdcall GetExportedTypeProps() = 0;
    virtual long __stdcall GetManifestResourceProps() = 0;
    virtual long __stdcall EnumAssemblyRefs(void **enumerator, unsigned *refs, unsigned long max, unsigned long *count) = 0;
    virtual long __stdcall EnumFiles() = 0;
    virtual long __stdcall EnumExportedTypes() = 0;
    virtual long __stdcall EnumManifestResources() = 0;
    virtual long __stdcall GetAssemblyFromScope() = 0;
    virtual long __stdcall FindExportedTypeByName() = 0;
    virtual long __stdcall FindManifestResourceByName() = 0;
    virtual void __stdcall CloseEnum(void *) = 0;
};

const long FAILED_ = 0x80004005;

long __stdcall GetAssemblyRefFromName(IMetaDataEmit *, unsigned *, const WCHAR *);

const unsigned ASSEMBLY_REF_NIL = 0x23000000;       // the token of no assembly
const unsigned TYPE_REF_NIL = 0x01000000;           // the token of no type

struct MscorlibTokens {
    unsigned assembly;                              // mscorlib, once it was found
    unsigned type;                                  // nothing in c2.dll reads it: the linker left its reader out
};
extern MscorlibTokens g_102e3004;
// @ 0x102e3004 data
MscorlibTokens g_102e3004 = { ASSEMBLY_REF_NIL, TYPE_REF_NIL };

// @ 0x101b4b54 exact
long __stdcall GetAssemblyRefForMSCORLIB(IMetaDataEmit *emit, unsigned *ref)
{
    if (!emit || !ref)
        return FAILED_;
    if (g_102e3004.assembly != ASSEMBLY_REF_NIL) {
        *ref = g_102e3004.assembly;
        return 0;
    }
    long result = GetAssemblyRefFromName(emit, ref, L"mscorlib");
    if (result >= 0)
        g_102e3004.assembly = *ref;
    return result;
}

// @ 0x101b4b9d exact
long __stdcall GetAssemblyRefFromName(IMetaDataEmit *emit, unsigned *ref, const WCHAR *name)
{
    if (!emit || !ref)
        return FAILED_;
    IMetaDataAssemblyImport *import;
    long result = emit->QueryInterface(IID_IMetaDataAssemblyImport, (void **)&import);
    if (result < 0)
        return result;
    void *enumerator = 0;
    unsigned refs[4];
    unsigned long count;
    while (import->EnumAssemblyRefs(&enumerator, refs, 4, &count) >= 0 && count) {
        WCHAR found[32];
        unsigned long length = 0;
        for (unsigned long i = 0; i < count; i++) {
            result = import->GetAssemblyRefProps(refs[i], 0, 0, found, 32, &length, 0, 0, 0, 0);
            if (result < 0)
                return result;
            if (wcslen(name) + 1 == length && !wcscmp(found, name)) {
                *ref = refs[i];
                import->CloseEnum(enumerator);
                import->Release();
                return 0;
            }
        }
    }
    *ref = 0;
    if (enumerator)
        import->CloseEnum(enumerator);
    import->Release();
    return FAILED_;
}
