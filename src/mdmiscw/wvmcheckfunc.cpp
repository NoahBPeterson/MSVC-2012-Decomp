// build: /GS
// Checks whether a function can be compiled to managed code, and arranges a native version when it cannot.
#include "context.h"
static __forceinline int Bit(unsigned flags, int at)
{
    int found = flags >> at & 1;
    if (found)
        found = 1;
    return found;
}
struct tagCILMETASCOPE;
struct tagMOD {
    char field_0[0x2f4];
    char scope[0xa0];
    unsigned field_394;
    unsigned char field_398;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    int field_0;
    char *name;
    tagMOD *mod;
    char field_c[0x2f];
    unsigned bits;
    char field_3f[0x1d];
    unsigned field_5c;
    char field_60[0x32];
    tagSYMBOL *entry;
    char field_96[8];
    int token;
};
#pragma pack(pop)
struct tagFUNC { tagSYMBOL *sym; };
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> DeferredDiagnosticPragma;
extern "C" int __cdecl memcmp(const void *, const void *, unsigned);
#pragma function(memcmp)
extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned, unsigned long, const char *, int, wchar_t *, int);
__declspec(noreturn) void assert(const unsigned short *, int);
void __cdecl warning(unsigned, int, ...);
int WvmGetUnsupportedMSIL(tagFUNC *);
int WvmGetUnsupportedNativeFromMSIL(tagFUNC *);
void WvmMessage(int, int, tagSYMBOL *);
int GetWarnLevel(int);
void SetUserWarningLevel(short, short);
void ResetUserWarningLevel(short, short);
tagSYMBOL *CiCreateNativeEntrySymbol(tagSYMBOL *, int);
tagSYMBOL *CiChangeManagedEntryToUnmanaged(tagSYMBOL *, tagSYMBOL *, int);
void IMetaDeleteMethodDef(tagCILMETASCOPE *, int, int);
void RemoveOrPatchReloc(tagSYMBOL *, unsigned long, int, int);
static __forceinline void MakeNative(tagSYMBOL *sym)
{
    tagSYMBOL *native = CiCreateNativeEntrySymbol(sym, 0);
    CiChangeManagedEntryToUnmanaged(sym, native, 1);
    if (sym->token)
        IMetaDeleteMethodDef((tagCILMETASCOPE *)tlsContext.module->scope, sym->token, 0);
}
static __forceinline unsigned Reasons() { unsigned *p = &((unsigned &)tlsContext.tls_12418); __assume(p != 0); return *p; }
// @ 0x101ae9f0 forced 0,4,5,15,16,17,41,1,3/2,6,7,8,9,10,28,29,11,12,13,14,18,19,20,21,22,23,24,25,26,27,30,31,32,33,34,35,36,37,38,39,40; conv ?CiCreateNativeEntrySymbol@@YIPAUtagSYMBOL@@PAU1@H@Z dead=1; conv ?IMetaDeleteMethodDef@@YIXPAUtagCILMETASCOPE@@HH@Z dead=2; frame align pad; recalc k0x2c7e9 on
int WvmCheckFunc(tagFUNC *func)
{
    tagSYMBOL *sym = func->sym;
    if (Bit(sym->bits, 17)) {
        if (memcmp(sym->name, "DllMain", 8) == 0) {
            wchar_t name[100];
            MultiByteToWideChar(65001, 0, "DllMain", 7, name, 100);
            name[7] = 0;
            warning(1, 0x2eb, name);
        }
        return 1;
    }
    if (DeferredDiagnosticPragma.value) {
        unsigned saved = ((unsigned &)tlsContext.tls_12418);
        ((unsigned &)tlsContext.tls_12418) |= WvmGetUnsupportedMSIL(func);
        unsigned managed = ((unsigned &)tlsContext.tls_12418) & 0x2c7e9;
        if (managed) {
            if (!(tlsContext.module->field_398 & 1)) {
                ((unsigned &)tlsContext.tls_12418) &= ~0x2c7e9;
                ((unsigned &)tlsContext.tls_12418) |= WvmGetUnsupportedNativeFromMSIL(func);
                if (((unsigned &)tlsContext.tls_12418) & 0x50810) {
                    int level = GetWarnLevel(0x319);
                    if ((tlsContext.module->field_394 >> 7 & 7) < (unsigned)level) {
                        SetUserWarningLevel(0x319, 1);
                        WvmMessage(1, managed, sym);
                        ResetUserWarningLevel(0x319, level);
                    }
                    WvmMessage(0, ((unsigned &)tlsContext.tls_12418), sym);
                    return 0;
                }
            }
            if ((sym->field_5c & 0x10000) && !(sym->mod->field_398 & 1))
                assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\mdmiscw.c", 0xa7e);
        }
        if (tlsContext.tls_12410)
            return 0;
        ((unsigned &)tlsContext.tls_12418) = saved;
        return 1;
    }
    if (!(tlsContext.funcSymbol->field_5c & 0x10000) && !Bit(sym->bits, 20)) {
        MakeNative(sym);
        return 0;
    }
    if (!Bit(sym->bits, 20)) {
        ((unsigned &)tlsContext.tls_12418) |= WvmGetUnsupportedMSIL(func);
        if (!(Reasons() & 0x2c7e9))
            return 1;
    }
    if (!(tlsContext.module->field_398 & 1)) {
        unsigned saved = Reasons();
        ((unsigned &)tlsContext.tls_12418) &= ~0x2c7e9;
        unsigned managed = saved & 0x2c7e9;
        ((unsigned &)tlsContext.tls_12418) |= WvmGetUnsupportedNativeFromMSIL(func);
        if (!(((unsigned &)tlsContext.tls_12418) & 0x50810)) {
            if (!Bit(sym->bits, 20)) {
                MakeNative(sym);
                WvmMessage(1, managed, sym);
                return 0;
            }
            ((unsigned &)tlsContext.tls_12418) = saved;
            return 1;
        }
        if (!Bit(tlsContext.funcSymbol->bits, 20)) {
            int level = GetWarnLevel(0x319);
            SetUserWarningLevel(0x319, 1);
            WvmMessage(1, managed, sym);
            ResetUserWarningLevel(0x319, level);
        }
    }
    unsigned reasons = ((unsigned &)tlsContext.tls_12418);
    WvmMessage(0, reasons, sym);
    if (!Bit(sym->bits, 20) && !(reasons & 0x50810)) {
        tagSYMBOL *native = CiCreateNativeEntrySymbol(sym, 0);
        CiChangeManagedEntryToUnmanaged(tlsContext.funcSymbol, native, 0);
    }
    sym->field_5c &= ~0x20;
    if (!(tlsContext.module->field_398 & 1) && !(reasons & 0x50810) && sym->entry)
        RemoveOrPatchReloc(sym->entry, 0, 0, 0);
    return 0;
}
