// build: /Zc:wchar_t- /GS
// IMetaGetStrongAssemblyName from imeta.obj.

struct tagCILMETASCOPE;

struct ASSEMBLYMETADATA {
    unsigned short usMajorVersion;
    unsigned short usMinorVersion;
    unsigned short usBuildNumber;
    unsigned short usRevisionNumber;
    unsigned short *szLocale;
    unsigned long cbLocale;
    unsigned long *rProcessor;
    unsigned long ulProcessor;
    void *rOS;
    unsigned long ulOS;
};

struct IMetaDataAssemblyImport {
    virtual long __stdcall slot0() = 0;
    virtual long __stdcall slot1() = 0;
    virtual long __stdcall slot2() = 0;
    virtual long __stdcall GetAssemblyProps(unsigned token, const void **ppbPublicKeyOrToken,
        unsigned long *pcbPublicKeyOrToken, unsigned long *pulHashAlgId, unsigned short *szName, unsigned long cchName,
        unsigned long *pchName, ASSEMBLYMETADATA *pMetaData, unsigned long *pdwAssemblyFlags) = 0;
    virtual long __stdcall GetAssemblyRefProps(unsigned token, const void **ppbPublicKeyOrToken,
        unsigned long *pcbPublicKeyOrToken, unsigned short *szName, unsigned long cchName,
        unsigned long *pchName, ASSEMBLYMETADATA *pMetaData, const void **ppbHashValue,
        unsigned long *pcbHashValue, unsigned long *pdwAssemblyRefFlags) = 0;
};

struct tagCILMETASCOPE {
    char field_0[0x18];
    void *field_18;
    void *field_1c;
    IMetaDataAssemblyImport *asmimport; // 0x20
};

template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> g_103f9994; // locale buffer
extern AccessControlled<unsigned, ValidateNoWorkerWrite> g_103f9998;        // locale buffer capacity

char *getmem(unsigned pool, unsigned size);
int sub_1013d6d0(const unsigned char *src, unsigned cb, unsigned short *dst);

namespace LegacyActivationShim {
int StrongNameTokenFromPublicKey(unsigned char *publicKeyBlob, unsigned long cbPublicKeyBlob,
                                 unsigned char **strongNameToken, unsigned long *cbStrongNameToken);
void StrongNameFreeBuffer(unsigned char *strongNameToken);
}

extern "C" {
__declspec(dllimport) int __cdecl _snwprintf_s(unsigned short *, unsigned, unsigned, const unsigned short *, ...);
__declspec(dllimport) int __cdecl wcsncpy_s(unsigned short *, unsigned, const unsigned short *, unsigned);
__declspec(dllimport) int __cdecl wcscat_s(unsigned short *, unsigned, const unsigned short *);
unsigned int __cdecl wcslen(const unsigned short *);
}

// @ 0x1013d410 forced 0,2,10,15,16,17,19,20,22,23,24,26,28,21,3,8,9,1,25/11,12,13,14,4,5,6,7,18,27; frame align pad
unsigned short *IMetaGetStrongAssemblyName(tagCILMETASCOPE *scope, unsigned token, int flag)
{
    unsigned short buf[0x1000];
    unsigned long cch = 0;
    unsigned long cbKey = 0;
    unsigned long flags = 0;
    const void *key;

    if (g_103f9994.value == 0) {
        g_103f9994.value = (unsigned short *)getmem(0x20, 0x3c);
        g_103f9998.value = 0x1e;
    }
    ASSEMBLYMETADATA md = {};

    if ((token & 0xff000000) == 0x20000000) {
        scope->asmimport->GetAssemblyProps(token, 0, &cbKey, 0, buf, 0x1000, &cch, &md, &flags);
        cch--;
        if (md.cbLocale != 0) {
            if (md.cbLocale > g_103f9998.value)
                g_103f9994.value = (unsigned short *)getmem(0x20, md.cbLocale * 2);
            md.szLocale = g_103f9994.value;
        } else {
            md.szLocale = 0;
        }
        scope->asmimport->GetAssemblyProps(token, &key, &cbKey, 0, 0, 0, 0, &md, 0);
    } else {
        scope->asmimport->GetAssemblyRefProps(token, 0, &cbKey, buf, 0x1000, &cch, &md, 0, 0, &flags);
        cch--;
        if (md.cbLocale != 0) {
            if (md.cbLocale > g_103f9998.value)
                g_103f9994.value = (unsigned short *)getmem(0x20, md.cbLocale * 2);
            md.szLocale = g_103f9994.value;
        } else {
            md.szLocale = 0;
        }
        scope->asmimport->GetAssemblyRefProps(token, &key, &cbKey, 0, 0, 0, &md, 0, 0, 0);
    }
    const unsigned short *culture = md.szLocale;
    if (culture == 0 || *culture == 0)
        culture = L"neutral";
    cch += _snwprintf_s(buf + cch, 0x1000 - cch, (unsigned)-1, cbKey != 0 ? L", Version=%hu.%hu.%hu.%hu, Culture=%ws, PublicKeyToken=" : L", Version=%hu.%hu.%hu.%hu, Culture=%ws",
                        md.usMajorVersion, md.usMinorVersion, md.usBuildNumber, md.usRevisionNumber, culture);
    unsigned long at = cch;
    if (cbKey != 0) {
        if (!(flags & 1)) {
            at += sub_1013d6d0((const unsigned char *)key, cbKey, buf + at);
            cch = at;
        } else {
            unsigned char *tokenBuf = 0;
            unsigned long cbToken = 0;
            LegacyActivationShim::StrongNameTokenFromPublicKey((unsigned char *)key, cbKey, &tokenBuf, &cbToken);
            at = cch;
            at += sub_1013d6d0(tokenBuf, cbToken, buf + at);
            *(volatile unsigned long *)&cch = at;   // keeps the sum in the register of `at`, as the original has it
            LegacyActivationShim::StrongNameFreeBuffer(tokenBuf);
            at = cch;
        }    }
    if (flags & 0x100) {
        wcscat_s(buf + at, 0x1000 - at, L", Retargetable=Yes");
        at = cch;
        at += 0x12; // wcslen(L", Retargetable=Yes")
    }
    ++at;
    cch = at;
    unsigned short *out = (unsigned short *)getmem(0x20, at * 2);
    wcsncpy_s(out, cch, buf, (unsigned)-1);
    return out;
}
