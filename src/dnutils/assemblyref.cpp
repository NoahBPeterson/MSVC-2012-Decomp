// build: /GS /Zc:wchar_t-
// Finds the reference to an assembly in the metadata that is being written.
#include <string.h>
#include <wchar.h>
#pragma intrinsic(wcslen, wcscmp)

struct _GUID;
extern "C" const _GUID IID_IMetaDataAssemblyImport;

struct IUnknownBase {
    virtual long __stdcall QueryInterface(const _GUID &iid, void **object) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};

struct IMetaDataEmit : IUnknownBase {};

// The methods nobody calls here are only place holders.
struct IMetaDataAssemblyImport : IUnknownBase {
    virtual void __stdcall slot3() = 0;
    virtual long __stdcall GetAssemblyRefProps(unsigned token, const void **key, unsigned long *keySize,
                                               unsigned short *name, unsigned long nameSize, unsigned long *nameLength,
                                               void *metadata, const void **hash, unsigned long *hashSize,
                                               unsigned long *flags) = 0;
    virtual void __stdcall slot5() = 0;
    virtual void __stdcall slot6() = 0;
    virtual void __stdcall slot7() = 0;
    virtual long __stdcall EnumAssemblyRefs(void **cursor, unsigned *tokens, unsigned long max,
                                            unsigned long *count) = 0;
    virtual void __stdcall slot9() = 0;
    virtual void __stdcall slot10() = 0;
    virtual void __stdcall slot11() = 0;
    virtual void __stdcall slot12() = 0;
    virtual void __stdcall slot13() = 0;
    virtual void __stdcall slot14() = 0;
    virtual void __stdcall CloseEnum(void *cursor) = 0;
};

extern unsigned g_102e3004;     // the reference to mscorlib; 0x23000000, the empty one, until it was looked up

long __stdcall GetAssemblyRefFromName(IMetaDataEmit *emit, unsigned *token, const unsigned short *name);

// @ 0x101b4b54 exact
long __stdcall GetAssemblyRefForMSCORLIB(IMetaDataEmit *emit, unsigned *token)
{
    if (!emit || !token)
        return 0x80004005;
    if (g_102e3004 != 0x23000000) {
        *token = g_102e3004;
        return 0;
    }
    long hr = GetAssemblyRefFromName(emit, token, L"mscorlib");
    if (hr >= 0)
        g_102e3004 = *token;
    return hr;
}

// @ 0x101b4b9d exact
long __stdcall GetAssemblyRefFromName(IMetaDataEmit *emit, unsigned *token, const unsigned short *name)
{
    if (!emit || !token)
        return 0x80004005;
    IMetaDataAssemblyImport *import;
    long hr = emit->QueryInterface(IID_IMetaDataAssemblyImport, (void **)&import);
    if (hr < 0)
        return hr;
    void *cursor = 0;
    unsigned tokens[4];
    unsigned long count;
    while (import->EnumAssemblyRefs(&cursor, tokens, 4, &count) >= 0 && count) {
        unsigned long length = 0;
        for (unsigned long i = 0; i < count; ++i) {
            unsigned short found[32];
            hr = import->GetAssemblyRefProps(tokens[i], 0, 0, found, 32, &length, 0, 0, 0, 0);
            if (hr < 0)
                return hr;
            if (wcslen(name) + 1 == length && wcscmp(found, name) == 0) {
                *token = tokens[i];
                import->CloseEnum(cursor);
                import->Release();
                return 0;
            }
        }
    }
    *token = 0;
    if (cursor)
        import->CloseEnum(cursor);
    import->Release();
    return 0x80004005;
}
