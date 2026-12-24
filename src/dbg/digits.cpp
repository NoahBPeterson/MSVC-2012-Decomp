extern "C" __declspec(dllimport) int __cdecl isdigit(int c);

// Skips the decimal digits at the start of `text`; null when there are none.
// @ 0x101a6910 forced 0,3,4/1,2
unsigned char *sub_101a6910(unsigned char *text)
{
    unsigned char *p = text;
    while (isdigit(*p))
        ++p;
    if (text == p)
        p = 0;
    return p;
}
