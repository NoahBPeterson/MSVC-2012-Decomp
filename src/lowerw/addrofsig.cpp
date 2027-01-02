// WvmGetAddrOfSig (lowerw.obj): the signature of "address of" a value whose signature is given.
#include "corsig.h"
#include <string.h>

// A signature blob: a 4-byte length followed by that many bytes.

char *getmem(unsigned pool, unsigned size);
unsigned char *WvmCorsigSkipCMod(tagCORSIG *sig);       // past the leading custom modifiers

// @ 0x101f2f60 exact
tagCORSIG *WvmGetAddrOfSig(tagCORSIG *sig, int byRef)
{
    tagCORSIG *out = (tagCORSIG *)getmem(0, sig->length + 5);
    out->length = sig->length + 1;
    unsigned char *type = WvmCorsigSkipCMod(sig);
    int prefix = (int)(type - sig->data);
    int element = 0xf + (byRef != 0);           // ELEMENT_TYPE_PTR or ELEMENT_TYPE_BYREF
    __assume(element);                          // keeps the sum an int, as the original has it
    out->data[prefix] = (unsigned char)element;
    if (prefix > 0)
        memcpy(out->data, sig->data, prefix);
    memcpy(&out->data[prefix + 1], type, sig->length - prefix);
    return out;
}
