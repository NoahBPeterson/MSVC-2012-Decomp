// Printing a COR signature in the emitted listing.
// A signature: its size, then its bytes.
struct tagCORSIG {
    unsigned long size;
    unsigned char data[1];
};

int __cdecl LiPrint(const char *fmt, ...);
int __fastcall WvmCorsigCompressedDataSize(unsigned char *p);
unsigned long __fastcall CorSigUncompressToken(const unsigned char *p, unsigned int *token);
unsigned long __fastcall CorSigUncompressData(const unsigned char *p, unsigned long *value);

extern const char g_10018a00[];     // "r8"
extern const char g_10028538[];     // ","
extern const char g_1002bb34[];     // ">"
extern const char g_1002d550[];     // "i8"
extern const char g_1002d568[];     // "u8"
extern const char g_1003b15c[];     // "void"
extern const char g_1003b164[];     // "bool"
extern const char g_1003b16c[];     // "char"
extern const char g_1003b174[];     // "i1"
extern const char g_1003b178[];     // "u1"
extern const char g_1003b17c[];     // "i2"
extern const char g_1003b180[];     // "u2"
extern const char g_1003b184[];     // "i4"
extern const char g_1003b188[];     // "u4"
extern const char g_1003b18c[];     // "r4"
extern const char g_1003b190[];     // "string"
extern const char g_1003b198[];     // "ptr."
extern const char g_1003b1a0[];     // "byref."
extern const char g_1003b1a8[];     // "class (token:0x%X)"
extern const char g_1003b1bc[];     // "valueType (token:0x%X)"
extern const char g_1003b1d4[];     // "simpleType."
extern const char g_1003b1e0[];     // "array"
extern const char g_1003b1e8[];     // "genericInst (token:0x%X) <"
extern const char g_1003b204[];     // "szarray (token:0x%X)"
extern const char g_1003b21c[];     // "fnptr"
extern const char g_1003b224[];     // "Required C Binding Modifier(token:0x%X)."
extern const char g_1003b250[];     // "Optional C Binding Modifier(token:0x%X)."
extern const char g_1003b27c[];     // "Unknown COM+ Object Signature"

// @ 0x101f5c80 forced 0,9,1,2,3,4,5,6,8,7,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,10,35,36,37
void __fastcall WvmMdPrintSig(tagCORSIG *sig, unsigned long at)
{
    for (;;) {
        switch (sig->data[at] & ~0x40) {
        case 0x01: LiPrint(g_1003b15c); return;
        case 0x02: LiPrint(g_1003b164); return;
        case 0x03: LiPrint(g_1003b16c); return;
        case 0x04: LiPrint(g_1003b174); return;
        case 0x05: LiPrint(g_1003b178); return;
        case 0x06: LiPrint(g_1003b17c); return;
        case 0x07: LiPrint(g_1003b180); return;
        case 0x08: LiPrint(g_1003b184); return;
        case 0x09: LiPrint(g_1003b188); return;
        case 0x0a: LiPrint(g_1002d550); return;
        case 0x0b: LiPrint(g_1002d568); return;
        case 0x0c: LiPrint(g_1003b18c); return;
        case 0x0d: LiPrint(g_10018a00); return;
        case 0x0e: LiPrint(g_1003b190); return;
        case 0x0f:                          // a pointer to what follows
            LiPrint(g_1003b198);
            at++;
            break;
        case 0x10:                          // a reference to what follows
            LiPrint(g_1003b1a0);
            at++;
            break;
        case 0x12:
            LiPrint(g_1003b1a8, sig->data + 1 + at);
            return;
        case 0x11:
            LiPrint(g_1003b1bc, sig->data + 1 + at);
            return;
        case 0x16:
            LiPrint(g_1003b1d4);
            at++;
            break;
        case 0x14: LiPrint(g_1003b1e0); return;
        case 0x15: {                        // an instantiation: the type, then its arguments
            unsigned long data;
            at += 2;
            at += CorSigUncompressToken(sig->data + at, (unsigned int *)&data);
            LiPrint(g_1003b1e8, data);
            at += CorSigUncompressData(sig->data + at, &data);
            unsigned long count = data;
            while (count) {
                WvmMdPrintSig(sig, at);
                at += WvmCorsigCompressedDataSize(sig->data + at);
                if (--count)
                    LiPrint(g_10028538);
            }
            LiPrint(g_1002bb34);
            return;
        }
        case 0x1d:
            LiPrint(g_1003b204, sig->data + 1 + at);
            return;
        case 0x1b: LiPrint(g_1003b21c); return;
        case 0x1f: {
            unsigned char *p = sig->data + 1 + at;
            LiPrint(g_1003b224, p);
            at += 1 + WvmCorsigCompressedDataSize(p);
            break;
        }
        case 0x20: {
            unsigned char *p = sig->data + 1 + at;
            LiPrint(g_1003b250, p);
            at += 1 + WvmCorsigCompressedDataSize(p);
            break;
        }
        default:
            LiPrint(g_1003b27c);
            return;
        }
    }
}
