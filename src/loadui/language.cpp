// build: /GS /Zc:wchar_t-
// Loads the message library of one language: <directory>\<language>\<file>.
#define _DLL                                               // what /MD defines
#include <stdlib.h>
#include <string.h>
struct HINSTANCE__;
extern "C" __declspec(dllimport) HINSTANCE__ *__stdcall LoadLibraryExW(const wchar_t *, void *, unsigned long);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();

static __forceinline long ResultFromError(unsigned long error)
{
    return (long)error <= 0 ? (long)error : (long)((error & 0xffff) | 0x80070000);
}

// The directory by value and the rest by reference: probably a lambda of VCUtil::LoadUILibrary and what it captures.
struct LanguageLoader {
    const wchar_t *directory;
    const wchar_t *&file;
    unsigned long &flags;
    HINSTANCE__ **&library;
    wchar_t *&language;
    wchar_t *&path;
    unsigned &length;
    void sub_101b3ae0(const wchar_t *text, int base, long *result);
};

// @ 0x101b3ae0 exact
void LanguageLoader::sub_101b3ae0(const wchar_t *text, int base, long *result)
{
    if (!*text)
        return;
    wchar_t *end;
    unsigned long id = wcstoul(text, &end, base);
    if (*end)
        return;
    wchar_t number[6];
    _itow_s((wchar_t)id, number, 6, 10);
    wchar_t full[260];
    if (wcsncpy_s(full, 260, directory, (size_t)-1))
        return;
    if (wcsncat_s(full, 260, number, (size_t)-1))
        return;
    if (wcsncat_s(full, 260, L"\\", (size_t)-1))
        return;
    if (wcsncat_s(full, 260, file, (size_t)-1))
        return;
    HINSTANCE__ *module = LoadLibraryExW(full, 0, flags);
    if (module) {
        *library = module;
        if (language)
            *language = (wchar_t)id;
        if (path)
            wcscpy_s(path, length, full);
        *result = 0;
    } else if (*result == 0x80070002) {
        *result = ResultFromError(GetLastError());
    }
}
