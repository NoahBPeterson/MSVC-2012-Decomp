// build: /Zc:wchar_t-
// Writes bytes (or a repeated fill byte) into a DATABUF, updating its dirty flag.
extern "C" void *__cdecl memset(void *dst, int val, unsigned int n);
void __fastcall CoffSmallMemcpy(char *dst, const char *src, unsigned int len);
__declspec(noreturn) void __fastcall assert(const unsigned short *file, int line);

struct DATABUF {
    int field_00;              // 0x00
    unsigned int pos;          // 0x04
    unsigned int cap;          // 0x08
    char *buf;                 // 0x0c
    char pad_10[0x04];
    unsigned char flags;       // 0x14
    void Write(const char *src, unsigned int len, int isFill, unsigned char flag);
};

static const unsigned short kCoffEmitFile[] = L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\coffemit.c";

// @ 0x101197d0 forced 0,1,3,5,6,7/4,2
void DATABUF::Write(const char *src, unsigned int len, int isFill, unsigned char flag)
{
    if (len == 0)
        return;
    flags = (unsigned char)((flags & ~0x20) | ((flag & 1) << 5));
    if (len > cap - pos)
        assert(kCoffEmitFile, 0xc68);
    if (isFill)
        memset(buf + pos, src[0], len);
    else
        CoffSmallMemcpy(buf + pos, src, len);
    pos += len;
}
