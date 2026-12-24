// build: ltcg /GS /Zc:wchar_t-
// loadui.obj: load the library with the texts of the messages, in the first language there is one for.
#define _DLL                                               // what /MD defines
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

struct HINSTANCE__;
#define IMPORT extern "C" __declspec(dllimport)
struct FindData {                                          // WIN32_FIND_DATAW
    unsigned long attributes;
    char field_4[0x28];
    wchar_t name[260];                                     // 0x2c
    wchar_t shortName[14];
};
IMPORT HINSTANCE__ *__stdcall LoadLibraryExW(const wchar_t *, void *, unsigned long);
IMPORT unsigned long __stdcall GetLastError();
IMPORT unsigned long __stdcall GetEnvironmentVariableW(const wchar_t *, wchar_t *, unsigned long);
IMPORT HINSTANCE__ *__stdcall GetModuleHandleW(const wchar_t *);
IMPORT void *__stdcall GetProcAddress(HINSTANCE__ *, const char *);
IMPORT void *__stdcall EncodePointer(void *);
IMPORT void *__stdcall DecodePointer(void *);
IMPORT void *__stdcall GetProcessHeap();
IMPORT void *__stdcall HeapAlloc(void *, unsigned long, size_t);
IMPORT int __stdcall HeapFree(void *, unsigned long, void *);
IMPORT unsigned short __stdcall GetUserDefaultUILanguage();
IMPORT void *__stdcall FindFirstFileW(const wchar_t *, FindData *);
IMPORT int __stdcall FindNextFileW(void *, FindData *);
IMPORT int __stdcall FindClose(void *);

typedef int (__stdcall *SetLanguages)(unsigned long flags, const wchar_t *languages, unsigned long *count);
typedef int (__stdcall *GetLanguages)(unsigned long flags, unsigned long *count, wchar_t *languages,
                                      unsigned long *size);

static __forceinline long ResultFromError(unsigned long error)
{
    return (long)error <= 0 ? (long)error : (long)((error & 0xffff) | 0x80070000);
}

// The directory by value and the rest by reference (language.cpp).
struct LanguageLoader {
    const wchar_t *directory;
    const wchar_t *&file;
    unsigned long &flags;
    HINSTANCE__ **&library;
    wchar_t *&language;
    wchar_t *&path;
    unsigned &length;
    __forceinline LanguageLoader(const wchar_t *d, const wchar_t *&f, unsigned long &g, HINSTANCE__ **&l,
                                 wchar_t *&n, wchar_t *&p, unsigned &s)
        : directory(d), file(f), flags(g), library(l), language(n), path(p), length(s) {}
    void sub_101b3ae0(const wchar_t *text, int base, long *result);
};

extern void *g_1030401c;                                   // the two functions of kernel32, encoded; new in Vista
extern void *g_10304020;

static __forceinline void *FindFunction(void *&encoded, const char *name)
{
    if (encoded)
        return DecodePointer(encoded);
    HINSTANCE__ *kernel = GetModuleHandleW(L"kernel32.dll");
    if (!kernel)
        return 0;
    void *function = GetProcAddress(kernel, name);
    encoded = EncodePointer(function);
    return function;
}

namespace VCUtil {
// @ 0x102234c0 open 73%
long __fastcall LoadUILibrary(const wchar_t *directory, const wchar_t *file, unsigned long flags,
                              HINSTANCE__ **library, wchar_t *path, unsigned length, wchar_t *language,
                              wchar_t *(__fastcall *)(wchar_t *, wchar_t *))
{
    if (!directory || !*directory)
        return 0x80070057;
    *library = 0;
    wchar_t base[260];
    if (wcsncpy_s(base, 260, directory, (size_t)-1))
        return 0x80004005;
    if (base[wcslen(base) - 1] != '\\' && wcsncat_s(base, 260, L"\\", (size_t)-1))
        return 0x80004005;

    LanguageLoader loader(base, file, flags, library, language, path, length);
    long result = 0x80070002;
    wchar_t wanted[6] = L"";
    unsigned long n = GetEnvironmentVariableW(L"VSLANG", wanted, 6);
    if (n && n < 6) {
        loader.sub_101b3ae0(wanted, 10, &result);
        if (result == 0)
            return 0;
    }

    SetLanguages setLanguages = (SetLanguages)FindFunction(g_1030401c, "SetThreadPreferredUILanguages");
    if (setLanguages) {
        // Languages that a console can show.
        if (!GetEnvironmentVariableW(L"VS_UNICODE_OUTPUT", 0, 0) && !setLanguages(0x100, 0, 0))
            return 0x80004005;
        unsigned long size = 0, count = 0;
        GetLanguages getLanguages = (GetLanguages)FindFunction(g_10304020, "GetThreadPreferredUILanguages");
        if (getLanguages) {
            if (!getLanguages(0x34, &count, 0, &size))
                return 0x80004005;
            wchar_t *languages = (wchar_t *)HeapAlloc(GetProcessHeap(), 0, size * 2);
            if (!languages)
                return 0x8007000e;
            if (!getLanguages(0x34, &count, languages, &size))
                return 0x80004005;
            for (wchar_t *next = languages; *next; next += 5) {
                loader.sub_101b3ae0(next, 16, &result);
                if (result == 0)
                    break;
            }
            HeapFree(GetProcessHeap(), 0, languages);
            if (result == 0)
                return 0;
        }
    } else {
        unsigned short id = GetUserDefaultUILanguage();
        if ((id & 0x3ff) == 1 || (id & 0x3ff) == 0xd)      // Arabic and Hebrew: English instead
            id = 0x409;
        unsigned short ids[3];
        ids[0] = id;
        ids[1] = (id & 0x3ff) | 0x400;
        ids[2] = 0x409;
        for (unsigned i = 0; i < 3; ++i) {
            wchar_t number[6];
            _itow_s(ids[i], number, 6, 10);
            loader.sub_101b3ae0(number, 10, &result);
            if (result == 0)
                return 0;
        }
    }

    loader.sub_101b3ae0(L"1033", 10, &result);
    if (result == 0)
        return 0;

    // Any other language there is a directory of.
    wchar_t full[260];
    if (wcsncpy_s(full, 260, base, (size_t)-1) || wcsncat_s(full, 260, L"*", (size_t)-1))
        return 0x80070003;
    FindData data;
    void *find = FindFirstFileW(full, &data);
    if (find == (void *)-1)
        return ResultFromError(GetLastError());
    size_t baseLength = wcslen(base);
    while (FindNextFileW(find, &data)) {
        if (!(data.attributes & 0x10) || !wcscmp(data.name, L".") || !wcscmp(data.name, L".."))
            continue;
        unsigned short id;
        wchar_t rest;
        if (swscanf_s(data.name, L"%hu%c", &id, &rest, 1) == -1)
            continue;
        full[baseLength] = 0;
        if (wcsncat_s(full, 260, data.name, (size_t)-1) || wcsncat_s(full, 260, L"\\", (size_t)-1)
            || wcsncat_s(full, 260, file, (size_t)-1))
            continue;
        HINSTANCE__ *module = LoadLibraryExW(full, 0, flags);
        if (module) {
            *library = module;
            if (language)
                *language = id;
            if (path)
                wcscpy_s(path, length, full);
            result = 0;
            break;
        }
    }
    FindClose(find);
    return result;
}
}

// A stand-in for the one caller: the link puts its constants into the function.
long LoadMessages(const wchar_t *directory, HINSTANCE__ **library, wchar_t *path)
{
    return VCUtil::LoadUILibrary(directory, L"clui.dll", 0x60, library, path, 260, 0, 0);
}
