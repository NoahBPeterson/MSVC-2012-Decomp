// Opens an imported assembly's metadata scope (imeta.obj): the import interface, ALink's import of the assembly, and
// the scopes of the further modules of a multi-module assembly.
struct _GUID;
struct VARIANT {
    unsigned short vt;
    unsigned short reserved1, reserved2, reserved3;
    union {
        unsigned long ulVal;
        __int64 llVal;
    };
};
enum { VT_UI4 = 0x13 };

#define SLOT(n) virtual void __stdcall slot##n() = 0;
struct IUnknownBase {
    virtual long __stdcall QueryInterface(const _GUID &iid, void **out) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};
struct IMetaDataImport : IUnknownBase {};
struct IMetaDataImport2;
struct IMetaDataAssemblyImport : IUnknownBase {
    SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9) SLOT(10) SLOT(11)
    virtual long __stdcall GetAssemblyFromScope(unsigned *assembly) = 0;
};
struct IMetaDataDispenserEx : IUnknownBase {
    SLOT(3)
    virtual long __stdcall OpenScope(const unsigned short *path, unsigned long flags, const _GUID &iid,
                                     IUnknownBase **scope) = 0;
    SLOT(5)
    virtual long __stdcall SetOption(const _GUID &option, const VARIANT *value) = 0;
};
struct IALink : IUnknownBase {
    SLOT(3)
    virtual long __stdcall ImportFile(const unsigned short *path, const unsigned short *target, int smartImport,
                                      unsigned *file, IMetaDataAssemblyImport **import, unsigned long *scopes) = 0;
    SLOT(5) SLOT(6) SLOT(7)
    virtual long __stdcall GetScope(unsigned assembly, unsigned file, unsigned long scope, IMetaDataImport **import) = 0;
};
struct IALink3 : IUnknownBase {
    SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9) SLOT(10) SLOT(11) SLOT(12) SLOT(13) SLOT(14) SLOT(15)
    SLOT(16) SLOT(17) SLOT(18) SLOT(19) SLOT(20) SLOT(21) SLOT(22) SLOT(23) SLOT(24) SLOT(25) SLOT(26) SLOT(27)
    SLOT(28) SLOT(29) SLOT(30) SLOT(31) SLOT(32) SLOT(33) SLOT(34) SLOT(35) SLOT(36) SLOT(37)
    virtual long __stdcall ImportFileEx(const unsigned short *path, const unsigned short *target, int smartImport,
                                        unsigned long openFlags, unsigned *file, IMetaDataAssemblyImport **import,
                                        unsigned long *scopes) = 0;
};
#undef SLOT

// A further module of the assembly.
struct ModuleScope {
    IMetaDataImport *import;            // 0x00
    int field_4;
    unsigned short *name;               // 0x08
    ModuleScope *next;                  // 0x0c
};
struct tagCILMETASCOPE {
    char field_0[0xc];
    unsigned long scopeCount;           // 0x0c
    unsigned file;                      // 0x10
    ModuleScope *modules;               // 0x14
    IMetaDataImport *import;            // 0x18
    void *emit;                         // 0x1c
    IMetaDataAssemblyImport *assemblyImport;    // 0x20
};
struct tagASSEMBLYLIST {
    unsigned field_0;
    unsigned short *name;               // 0x04
    unsigned short *path;               // 0x08
    unsigned token;                     // 0x0c
    tagCILMETASCOPE scope;              // 0x10
};
struct tagMOD {
    char field_0[0x398];
    unsigned char flags_398;            // bit 3: the program is compiled for the Windows Runtime
};
extern __declspec(thread) tagMOD *tls_850;

class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
struct tagFILENAMEMAP;
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern AccessControlled<int, ValidateNoWorkerWrite> SearchAltPathForScope;
extern AccessControlled<tagFILENAMEMAP *, ValidateNoWorkerWrite> WinmdMap;
struct IMetaUnknown;
extern IMetaUnknown *g_103fa950;
extern AccessControlled<IALink *, ValidateNoWorkerWrite> g_103f9984;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103f9990;                  // the runtime is version 1: no generics
extern "C" const _GUID IID_IMetaDataImport, IID_IMetaDataImport2, MetaDataSetUpdate;
struct __declspec(uuid("c8e77f39-3604-4fd4-85cf-38bdeb233ad5")) IALink3;

unsigned short *IMetaGetAlternativeScopeName(unsigned short *path);
unsigned short *IMetaGetStrongAssemblyName(tagCILMETASCOPE *scope, unsigned token, int);
unsigned short *sub_1013c320(IMetaDataImport2 *import);      // the name of the module
unsigned short *sub_1013db70(tagFILENAMEMAP *map, unsigned short *name);
unsigned short *__NMSG_TEXT(unsigned id);
char *getmem(unsigned pool, unsigned size);
void __cdecl error(int id, ...);
__declspec(noreturn) void __cdecl fatal(int id, ...);

static __forceinline unsigned short *ReasonText(long hr)
{
    unsigned reason = 0xec;                 // out of memory
    if (hr != 0x8007000e)
        reason = 0xeb;                      // cannot open the file
    return __NMSG_TEXT(reason);
}

// @ 0x1013c0f0 forced 0,1,3,5,7,8,18,19,21,23,28,30,31,39,40,32,33,34,35,37,38,2,22,29,6,20,36/4,9,10,11,12,13,14,15,16,17,24,25,26,27; frame align pad; conv ?IMetaGetStrongAssemblyName@@YIPAGPAUtagCILMETASCOPE@@IH@Z dead=2
void IMetaOpenImportedScope(tagASSEMBLYLIST *assembly, unsigned short *path)
{
    unsigned short *file = path;
    unsigned long flags = 0;
    if (tls_850->flags_398 & 8) {
        flags = 0x1000;
        if (Ltcg.value)
            file = sub_1013db70(WinmdMap.value, file);
    }
    assembly->scope.modules = 0;
    assembly->name = 0;

    long hr;
    if (g_103f9990.value) {
        hr = ((IMetaDataDispenserEx *)g_103fa950)->OpenScope(file, flags, IID_IMetaDataImport, (IUnknownBase **)&assembly->scope.import);
    } else {
        VARIANT update;
        update.vt = VT_UI4;
        update.ulVal = 1;
        if (((IMetaDataDispenserEx *)g_103fa950)->SetOption(MetaDataSetUpdate, &update) < 0)
            fatal(0x161);
        hr = ((IMetaDataDispenserEx *)g_103fa950)->OpenScope(file, flags, IID_IMetaDataImport2, (IUnknownBase **)&assembly->scope.import);
    }
    if (hr < 0) {
        if (SearchAltPathForScope.value) {
            file = IMetaGetAlternativeScopeName(file);
            if (g_103f9990.value)
                hr = ((IMetaDataDispenserEx *)g_103fa950)->OpenScope(file, flags, IID_IMetaDataImport, (IUnknownBase **)&assembly->scope.import);
            else
                hr = ((IMetaDataDispenserEx *)g_103fa950)->OpenScope(file, flags, IID_IMetaDataImport2, (IUnknownBase **)&assembly->scope.import);
        }
        if (hr < 0) {
            error(0x237, path, ReasonText(hr));
            return;
        }
    }

    if (tls_850->flags_398 & 8) {
        IALink3 *link;
        hr = g_103f9984.value->QueryInterface(__uuidof(IALink3), (void **)&link);
        if (hr < 0)
            fatal(0x66, hr);
        hr = link->ImportFileEx(file, 0, 0, 0x1000, &assembly->scope.file, &assembly->scope.assemblyImport,
                                &assembly->scope.scopeCount);
        link->Release();
    } else {
        hr = g_103f9984.value->ImportFile(file, 0, 0, &assembly->scope.file, &assembly->scope.assemblyImport,
                                    &assembly->scope.scopeCount);
    }
    if (hr < 0) {
        error(0x237, path, ReasonText(hr));
        if (assembly->scope.import) {
            assembly->scope.import->Release();
            assembly->scope.import = 0;
        }
        return;
    }
    if (!assembly->scope.assemblyImport) {
        assembly->name = sub_1013c320((IMetaDataImport2 *)assembly->scope.import);
        return;
    }

    unsigned token;
    assembly->scope.assemblyImport->GetAssemblyFromScope(&token);
    assembly->name = IMetaGetStrongAssemblyName(&assembly->scope, token, 0);
    ModuleScope *last = 0;
    for (unsigned long i = 0; i < assembly->scope.scopeCount; i++) {
        IMetaDataImport *import;
        if (g_103f9984.value->GetScope(0x20000000, assembly->scope.file, i, &import) != 1 && import) {
            if (!g_103f9990.value) {
                IMetaDataImport *import2;
                import->QueryInterface(IID_IMetaDataImport2, (void **)&import2);
                import->Release();
                import = import2;
            }
            ModuleScope *module = (ModuleScope *)getmem(0x20, sizeof(ModuleScope));
            module->import = import;
            module->name = sub_1013c320((IMetaDataImport2 *)import);
            module->next = 0;
            if (last)
                last->next = module;
            else
                assembly->scope.modules = module;
            last = module;
        }
    }
}
