// The run-time half of delay loading, linked in from delayimp.lib: a call through a delay-loaded import that is not
// bound yet comes here with its slot, and the slot gets the address of the function.

// The delay-load directory entry of one DLL, as the PE format documents it; the addresses are relative to the image.
struct DelayDescriptor {
    unsigned attributes;            // 1: the addresses are relative
    unsigned dllName;
    unsigned module;
    unsigned addressTable;
    unsigned nameTable;
    unsigned boundAddressTable;
    unsigned unloadAddressTable;
    unsigned timeStamp;             // of the DLL the addresses were bound to
};

typedef int (__stdcall *ImportedFunction)();

// What a hook is given (the documented DelayLoadInfo).
struct DelayLoadInfo {
    unsigned size;
    const DelayDescriptor *descriptor;
    ImportedFunction *slot;
    const char *dllName;
    int importByName;
    union {
        const char *name;
        unsigned ordinal;
    };
    char *module;
    ImportedFunction function;
    unsigned lastError;
};

enum Notification { StartProcessing, BeforeLoadLibrary, BeforeGetProcAddress, LoadLibraryFailed, GetProcAddressFailed,
                    EndProcessing };

struct ImportByName {
    unsigned short hint;
    char name[1];
};

struct DosHeader {
    char field_0[0x3c];
    int newHeader;
};

struct NtHeaders {
    unsigned signature;
    unsigned short machine, sections;
    unsigned timeStamp;
    char field_c[0x28];
    char *imageBase;
};

typedef ImportedFunction (__stdcall *DelayHook)(unsigned, DelayLoadInfo *);

extern "C" {
extern DelayHook __pfnDliNotifyHook2;
extern DelayHook __pfnDliFailureHook2;
extern char g_10000000[];           // the image itself (__ImageBase)

__declspec(dllimport) void __stdcall RaiseException(unsigned long code, unsigned long flags, unsigned long count,
                                                    const unsigned long *arguments);
__declspec(dllimport) char *__stdcall LoadLibraryExA(const char *name, void *file, unsigned long flags);
__declspec(dllimport) int __stdcall FreeLibrary(char *module);
__declspec(dllimport) unsigned long __stdcall GetLastError();
__declspec(dllimport) ImportedFunction __stdcall GetProcAddress(char *module, const char *name);
__declspec(dllimport) long __stdcall InterlockedExchange(volatile long *target, long value);
}

template <class T> static __forceinline T AtAddress(unsigned relative)
{
    return (T)(g_10000000 + relative);
}

// The descriptor with its relative addresses made into pointers.
struct BoundDescriptor {
    unsigned attributes;
    const char *dllName;
    char **module;
    const ImportedFunction *addressTable;
    const unsigned *nameTable;
    const ImportedFunction *boundTable;
    const ImportedFunction *unloadTable;
    unsigned timeStamp;
};

// @ 0x101b5c86 open 89% other: two instructions differ. The library was compiled with /hotpatch (mov edi, edi at the start), which build lines do not take; and the first test is test dword ptr [ebx], 1, ours test byte ptr (bit-field, volatile and accessor reads load it into a register instead)
extern "C" ImportedFunction __stdcall __delayLoadHelper2(const DelayDescriptor *descriptor, ImportedFunction *slot)
{
    BoundDescriptor bound = {
        descriptor->attributes,
        AtAddress<const char *>(descriptor->dllName),
        AtAddress<char **>(descriptor->module),
        AtAddress<const ImportedFunction *>(descriptor->addressTable),
        AtAddress<const unsigned *>(descriptor->nameTable),
        AtAddress<const ImportedFunction *>(descriptor->boundAddressTable),
        AtAddress<const ImportedFunction *>(descriptor->unloadAddressTable),
        descriptor->timeStamp
    };
    DelayLoadInfo info = { sizeof(DelayLoadInfo), descriptor, slot, bound.dllName, 0, { 0 }, 0, 0, 0 };

    if (!(bound.attributes & 1)) {
        const unsigned long arguments[1] = { (unsigned long)&info };
        RaiseException(0xc06d0057, 0, 1, arguments);
        return 0;
    }

    char *module = *bound.module;
    unsigned index = slot - bound.addressTable;
    unsigned entry = bound.nameTable[index];
    info.importByName = !((entry >> 31) & 1);
    if (info.importByName)
        info.name = AtAddress<const ImportByName *>(entry)->name;
    else
        info.ordinal = (unsigned short)entry;

    ImportedFunction function = 0;
    do {
        if (__pfnDliNotifyHook2) {
            function = __pfnDliNotifyHook2(StartProcessing, &info);
            if (function)
                break;                  // the hook found the function: the slot stays as it is
        }
        if (!module) {
            if (__pfnDliNotifyHook2)
                module = (char *)__pfnDliNotifyHook2(BeforeLoadLibrary, &info);
            if (!module)
                module = LoadLibraryExA(info.dllName, 0, 0);
            if (!module) {
                info.lastError = GetLastError();
                if (__pfnDliFailureHook2)
                    module = (char *)__pfnDliFailureHook2(LoadLibraryFailed, &info);
                if (!module) {
                    const unsigned long arguments[1] = { (unsigned long)&info };
                    RaiseException(0xc06d007e, 0, 1, arguments);
                    return info.function;
                }
            }
            char *previous = (char *)InterlockedExchange((volatile long *)bound.module, (long)module);
            if (previous == module)
                FreeLibrary(module);
        }

        info.module = module;
        if (__pfnDliNotifyHook2)
            function = __pfnDliNotifyHook2(BeforeGetProcAddress, &info);
        if (!function) {
            if (descriptor->boundAddressTable && descriptor->timeStamp) {
                const NtHeaders *headers = (const NtHeaders *)(module + ((const DosHeader *)module)->newHeader);
                if (headers->signature == 0x4550 && headers->timeStamp == bound.timeStamp && module == headers->imageBase)
                    function = bound.boundTable[index];
            }
            if (!function)
                function = GetProcAddress(module, info.name);
            if (!function) {
                info.lastError = GetLastError();
                if (__pfnDliFailureHook2)
                    function = __pfnDliFailureHook2(GetProcAddressFailed, &info);
                if (!function) {
                    const unsigned long arguments[1] = { (unsigned long)&info };
                    RaiseException(0xc06d007f, 0, 1, arguments);
                    function = info.function;
                }
            }
        }
        *slot = function;
    } while (0);

    if (__pfnDliNotifyHook2) {
        info.lastError = 0;
        info.module = module;
        info.function = function;
        __pfnDliNotifyHook2(EndProcessing, &info);
    }
    return function;
}
