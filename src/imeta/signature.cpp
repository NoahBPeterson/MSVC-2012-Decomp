// build: /Zc:wchar_t-
// Copying one type of a signature from one metadata scope to another (imeta.obj). *used counts the bytes written so far.
#include "metadata.h"

unsigned long IMetaCopyElementType(tagCILMETASCOPE *to, tagCILMETASCOPE *from, const unsigned char *sig,
                                   const unsigned char *out, unsigned long size, unsigned long *used, CorElementType *type);
unsigned long IMetaCopySigToken(tagCILMETASCOPE *to, tagCILMETASCOPE *from, const unsigned char *sig,
                                const unsigned char *out, unsigned long size, unsigned long *used);
unsigned long CorSigUncompressSignedInt(const unsigned char *sig, int *data);

// The element types that metadata.h does not name.
enum {
    TYPE_PTR = 0x0f, TYPE_BYREF = 0x10, TYPE_CLASS = 0x12, TYPE_VAR = 0x13, TYPE_TYPEDBYREF = 0x16, TYPE_I = 0x18,
    TYPE_U = 0x19, TYPE_FNPTR = 0x1b, TYPE_OBJECT = 0x1c, TYPE_SZARRAY = 0x1d, TYPE_MVAR = 0x1e
};

// Copies `n` bytes that were just read at sig + at.
#define COPY_BYTES(n)                               \
    {                                               \
        memcpy((void *)(out + *used), sig + at, n); \
        at += n;                                    \
        *used += n;                                 \
    }

// @ 0x101eecb0 forced frame align pad
unsigned long IMetaCopySubSignature(tagCILMETASCOPE *to, tagCILMETASCOPE *from, const unsigned char *sig,
                                    const unsigned char *out, unsigned long size, unsigned long *count)
{
    // restrict: the original keeps *used over memcpy, probably because the whole-program link saw every caller
    unsigned long *__restrict used = count;
    unsigned long data = 0;
    unsigned long at = IMetaCopyElementType(to, from, sig, out, size, used, (CorElementType *)&data);
    int type = data;
    if (type < TYPE_PTR || type == TYPE_I || type == TYPE_U || type == TYPE_TYPEDBYREF || type == TYPE_OBJECT) {
    } else {
        unsigned long n;
        switch (type) {
        default:
            VERIFY_AT(0xafd, 0);
        case ELEMENT_TYPE_VALUETYPE:
        case TYPE_CLASS:
            at += IMetaCopySigToken(to, from, sig + at, out, size - at, used);
            break;
        // a case of its own: with TYPE_PTR's labels the block of both stands further down
        case TYPE_SZARRAY:
            at += IMetaCopySubSignature(to, from, sig + at, out, size - at, used);
            break;
        case TYPE_PTR:
        case TYPE_BYREF:
            at += IMetaCopySubSignature(to, from, sig + at, out, size - at, used);
            break;
        case TYPE_FNPTR:
            n = CorSigUncompressData(sig + at, &data);          // calling convention
            COPY_BYTES(n);
            n = CorSigUncompressData(sig + at, &data);          // number of parameters
            COPY_BYTES(n);
            at += IMetaCopySubSignature(to, from, sig + at, out, size - at, used);
            for (unsigned long left = data; left; left--)
                at += IMetaCopySubSignature(to, from, sig + at, out, size - at, used);
            break;
        case ELEMENT_TYPE_ARRAY: {
            at += IMetaCopySubSignature(to, from, sig + at, out, size - at, used);
            n = CorSigUncompressData(sig + at, &data);          // rank
            VERIFY_AT(0xb31, data != 0);
            COPY_BYTES(n);
            n = CorSigUncompressData(sig + at, &data);          // sizes
            COPY_BYTES(n);
            for (; data; data--) {
                unsigned long bound;
                n = CorSigUncompressData(sig + at, &bound);
                COPY_BYTES(n);
            }
            n = CorSigUncompressData(sig + at, &data);          // lower bounds
            COPY_BYTES(n);
            for (unsigned long left = data; left; left--) {
                int bound;
                n = CorSigUncompressSignedInt(sig + at, &bound);
                COPY_BYTES(n);
            }
            break;
        }
        case TYPE_VAR:
        case TYPE_MVAR: {
            int number;
            n = CorSigUncompressSignedInt(sig + at, &number);
            COPY_BYTES(n);
            break;
        }
        case ELEMENT_TYPE_GENERICINST:
            at += IMetaCopySubSignature(to, from, sig + at, out, size - at, used);
            n = CorSigUncompressData(sig + at, &data);          // number of arguments
            COPY_BYTES(n);
            for (unsigned long left = data; left; left--)
                at += IMetaCopySubSignature(to, from, sig + at, out, size - at, used);
            break;
        }
    }
    VERIFY_AT(0xb83, at <= size);
    return at;
}
