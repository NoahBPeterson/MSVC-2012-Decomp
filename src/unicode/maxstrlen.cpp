// build: /GS
// unicode.obj: the most bytes a string needs in a code page.

extern "C" __declspec(dllimport) int __stdcall GetCPInfo(unsigned codepage, void *info);

struct CPINFO {
    unsigned maxCharSize;
    unsigned char leadByte[12];
    unsigned char defaultChar[2];
};

// The characters of the string times the code page's widest character, and a terminator.
// @ 0x1012e880 exact
int UncMaxStrLenInCodepage(const unsigned short *str, int codepage)
{
    CPINFO info;
    GetCPInfo(codepage, &info);
    const unsigned short *start = str + 1;     // p stops one past the terminator
    const unsigned short *p = str;
    while (*p++)
        ;
    return (int)(p - start) * info.maxCharSize + 1;
}
