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
#define COPY_BYTES(n)                             \
    {                                             \
        unsigned long end = *used;                \
        memcpy((void *)(out + end), sig + at, n); \
        at += n;                                  \
        *used = end + n;                          \
    }

// @ 0x101eecb0 open 98% regalloc: with `frame align pad` all but the copy of an array's rank agrees: the original leaves `end` there without a register (add ecx, [edi] ... add [edi], eax) and keeps `at` in esi, ours takes esi for `end`; the two one-call cases also stand in the other order. *used read directly there, with prio _out last and recalcload * off, leaves the order of out and *used in the address, and `at`, which the original moves to ecx after that copy. Tried on top: a variable of its own for the rank's end, spilled or recalculated, &out[*used], a pointer that is advanced, every cse and copyprop site off, swap lines, registers and prio of every variable
unsigned long IMetaCopySubSignature(tagCILMETASCOPE *to, tagCILMETASCOPE *from, const unsigned char *sig,
                                    const unsigned char *out, unsigned long size, unsigned long *used)
{
    unsigned long data = 0;
    unsigned long at = IMetaCopyElementType(to, from, sig, out, size, used, (CorElementType *)&data);
    int type = data;
    if (type < TYPE_PTR || type == TYPE_I || type == TYPE_U || type == TYPE_TYPEDBYREF || type == TYPE_OBJECT) {
    } else {
        unsigned long n;
        switch (type) {
        default:
            VERIFY_AT(0xafd, 0);
        case TYPE_PTR:
        case TYPE_BYREF:
        case TYPE_SZARRAY:
            at += IMetaCopySubSignature(to, from, sig + at, out, size - at, used);
            break;
        case ELEMENT_TYPE_VALUETYPE:
        case TYPE_CLASS:
            at += IMetaCopySigToken(to, from, sig + at, out, size - at, used);
            break;
        case TYPE_FNPTR:
            n = CorSigUncompressData(sig + at, &data);          // calling convention
            COPY_BYTES(n);
            n = CorSigUncompressData(sig + at, &data);          // number of parameters
            COPY_BYTES(n);
            at += IMetaCopySubSignature(to, from, sig + at, out, size - at, used);
            for (unsigned long count = data; count; count--)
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
            for (unsigned long count = data; count; count--) {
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
            for (unsigned long count = data; count; count--)
                at += IMetaCopySubSignature(to, from, sig + at, out, size - at, used);
            break;
        }
    }
    VERIFY_AT(0xb83, at <= size);
    return at;
}
