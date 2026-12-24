// build: /Zc:wchar_t-
// Writes a public key or its token as hexadecimal text (imeta.obj).

static __forceinline unsigned short HexDigit(unsigned value)
{
    return (unsigned short)(value < 10 ? value + '0' : value + 'a' - 10);
}

// Returns the length of the text.
// @ 0x1013d6d0 forced 0,1,2,4,5,7,8,3,6
int sub_1013d6d0(const unsigned char *bytes, unsigned count, unsigned short *text)
{
    unsigned i = 0;
    int length = 0;
    for (; i < count; i++) {
        text[length++] = HexDigit(bytes[i] >> 4);
        text[length++] = HexDigit(bytes[i] & 0xf);
    }
    text[length] = 0;
    return length;
}
