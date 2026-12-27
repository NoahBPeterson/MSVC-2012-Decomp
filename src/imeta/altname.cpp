// build: /Oi /Zc:wchar_t-
// IMetaGetAlternativeScopeName from imeta.obj.
char *getmem(unsigned pool, unsigned size);

extern "C" {
__declspec(dllimport) unsigned short *__cdecl wcsrchr(const unsigned short *, unsigned short);
__declspec(dllimport) int __cdecl wcscat_s(unsigned short *, unsigned long, const unsigned short *);
__declspec(dllimport) unsigned long __stdcall GetCurrentDirectoryW(unsigned long, unsigned short *);
unsigned long __cdecl wcslen(const unsigned short *);
}

// @ 0x101efc10 exact
unsigned short *IMetaGetAlternativeScopeName(unsigned short *name)
{
    // Skip past the last ':', '\' or '/' separator to the file-name part.
    unsigned short *cur = name;
    unsigned short *p = wcsrchr(cur, L':');
    if (p) cur = p + 1;
    p = wcsrchr(cur, L'\\');
    if (p) cur = p + 1;
    p = wcsrchr(cur, L'/');
    if (p) cur = p + 1;
    unsigned long dirLen = GetCurrentDirectoryW(0, 0);
    unsigned long total = wcslen(cur) + dirLen + 2;
    unsigned short *buf = (unsigned short *)getmem(0x20, total * 2);
    GetCurrentDirectoryW(dirLen, buf);
    wcscat_s(buf, total, L"\\");
    wcscat_s(buf, total, cur);
    return buf;
}
