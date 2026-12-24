// Wide-string helpers in misc.obj.
#include <cwchar>

extern int g_102fa364;                  // the source string used by the wcsncpy_s instantiation

extern "C" __declspec(dllimport) size_t __cdecl strnlen(const char *, size_t);
extern "C" __declspec(dllimport) size_t __cdecl wcsnlen(const wchar_t *, size_t);
extern "C" __declspec(dllimport) int __cdecl wcsncpy_s(wchar_t *, size_t, const wchar_t *, size_t);

// The number of chars the source has, or the limit.
// @ 0x1014f240 forced 0,2,3,1
size_t __fastcall sub_1014f240(const char *s, size_t n)
{
    if (!s)
        return 0;
    return strnlen(s, n);
}

// The number of wchar_t the source has, or the limit.
// @ 0x101d70e0 exact
size_t __fastcall sub_101d70e0(const wchar_t *s, size_t n)
{
    if (!s)
        return 0;
    return wcsnlen(s, n);
}

// @ 0x101d4bb0 exact
template <class T> unsigned __fastcall GetStringByteCount(const unsigned char *s, unsigned n)
{
    unsigned half = n >> 1;
    unsigned r = (unsigned)sub_101d70e0((const wchar_t *)s, half);
    return r == half ? r + r : r + r + 2;
}

template unsigned __fastcall GetStringByteCount<unsigned short>(const unsigned char *, unsigned);

// The compiler's own instantiation of wcsncpy_s for a 0x400-wide buffer.
// @ 0x101d5300 exact
int __fastcall sub_101d5300(wchar_t *dest)
{
    return wcsncpy_s(dest, 0x400, (const wchar_t *)g_102fa364, (size_t)-1);
}
