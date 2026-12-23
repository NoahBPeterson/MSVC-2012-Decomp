// build: /GS /Zc:wchar_t-
// Converts a UTF-8 string to a newly allocated wide string.
extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned page, unsigned long flags, const char *text, int length, unsigned short *out, int capacity);
extern "C" void *__cdecl memcpy(void *, const void *, unsigned);
char *getmem(unsigned pool, unsigned size);
// @ 0x1019da40 forced 0,2,3,5,6/1,4; frame align pad; reg t132 edi
unsigned short *MscUtf8Decode(unsigned char *text, int length)
{
    unsigned short buffer[0x800];
    if (!text)
        return 0;
    int count = MultiByteToWideChar(65001, 0, (const char *)text, -1, buffer, 0x800);
    unsigned short *wide;
    if (count) {
        wide = (unsigned short *)getmem(8, count * 2);
        memcpy(wide, buffer, count * 2);
    } else {
        count = MultiByteToWideChar(65001, 0, (const char *)text, -1, 0, 0);
        wide = (unsigned short *)getmem(8, count * 2);
        MultiByteToWideChar(65001, 0, (const char *)text, -1, wide, count);
    }
    return wide;
}
