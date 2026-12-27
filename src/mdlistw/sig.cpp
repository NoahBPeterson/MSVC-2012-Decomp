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


// @ 0x101f5c80 forced 0,9,1,2,3,4,5,6,8,7,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,10,35,36,37
void __fastcall WvmMdPrintSig(tagCORSIG *sig, unsigned long at)
{
    for (;;) {
        switch (sig->data[at] & ~0x40) {
        case 0x01: LiPrint("void"); return;
        case 0x02: LiPrint("bool"); return;
        case 0x03: LiPrint("char"); return;
        case 0x04: LiPrint("i1"); return;
        case 0x05: LiPrint("u1"); return;
        case 0x06: LiPrint("i2"); return;
        case 0x07: LiPrint("u2"); return;
        case 0x08: LiPrint("i4"); return;
        case 0x09: LiPrint("u4"); return;
        case 0x0a: LiPrint("i8"); return;
        case 0x0b: LiPrint("u8"); return;
        case 0x0c: LiPrint("r4"); return;
        case 0x0d: LiPrint("r8"); return;
        case 0x0e: LiPrint("string"); return;
        case 0x0f:                          // a pointer to what follows
            LiPrint("ptr.");
            at++;
            break;
        case 0x10:                          // a reference to what follows
            LiPrint("byref.");
            at++;
            break;
        case 0x12:
            LiPrint("class (token:0x%X)", sig->data + 1 + at);
            return;
        case 0x11:
            LiPrint("valueType (token:0x%X)", sig->data + 1 + at);
            return;
        case 0x16:
            LiPrint("simpleType.");
            at++;
            break;
        case 0x14: LiPrint("array"); return;
        case 0x15: {                        // an instantiation: the type, then its arguments
            unsigned long data;
            at += 2;
            at += CorSigUncompressToken(sig->data + at, (unsigned int *)&data);
            LiPrint("genericInst (token:0x%X) <", data);
            at += CorSigUncompressData(sig->data + at, &data);
            unsigned long count = data;
            while (count) {
                WvmMdPrintSig(sig, at);
                at += WvmCorsigCompressedDataSize(sig->data + at);
                if (--count)
                    LiPrint(",");
            }
            LiPrint(">");
            return;
        }
        case 0x1d:
            LiPrint("szarray (token:0x%X)", sig->data + 1 + at);
            return;
        case 0x1b: LiPrint("fnptr"); return;
        case 0x1f: {
            unsigned char *p = sig->data + 1 + at;
            LiPrint("Required C Binding Modifier(token:0x%X).", p);
            at += 1 + WvmCorsigCompressedDataSize(p);
            break;
        }
        case 0x20: {
            unsigned char *p = sig->data + 1 + at;
            LiPrint("Optional C Binding Modifier(token:0x%X).", p);
            at += 1 + WvmCorsigCompressedDataSize(p);
            break;
        }
        default:
            LiPrint("Unknown COM+ Object Signature");
            return;
        }
    }
}
