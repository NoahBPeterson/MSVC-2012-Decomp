// Gives the type signature of an operand, or makes one from its type.
#include "tuple.h"
#include "accessors.h"
CHECKED_READ(def)
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
struct tagSYMLINK {
    int field_0;
    int field_4;
    int field_8;
    void *field_c;
    int field_10;
};
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    union { tagSYMLINK *owner; tagSYM *first; };
    tagSYM *next;
    int field_14;
    Tuple *def;
    int field_1c;
    int number;
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
    int field_38;
    Tuple *last;
};
struct tagCORSIG { int length; unsigned char data[1]; };
// Whether the leaf's kind is one of the kinds in the mask.
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
char *getmem(unsigned size, unsigned pool);
int WvmWriteCEEType(unsigned char *at, int, TupleType type);
tagCORSIG *WvmGetAddrOfSig(tagCORSIG *sig, int byref);
tagCORSIG *WvmGetCorsigFromSymbol(tagSYM *sym, unsigned char address);
// @ 0x101f2fe0 forced conv ?WvmWriteCEEType@@YIHPAEHVTupleType@@@Z dead=1; reg _isAddress$1 al
tagCORSIG *WvmGetCorsigFromLeafTuple(Tuple *t)
{
    unsigned char address = 0;
    if (In(t->kind, 6) && Read_def(t->sym))
        t = t->sym->def->src;
    tagCORSIG *sig = 0;
    if (!In(t->kind, 0x180)) {
        bool isAddress = t->kind == 3;
        address = isAddress;
        sig = WvmGetCorsigFromSymbol(t->sym->first, isAddress);
    }
    if (!sig) {
        sig = (tagCORSIG *)getmem(8, 5);
        sig->length = 1;
        WvmWriteCEEType(sig->data, 0, t->type);
        if (address)
            sig = WvmGetAddrOfSig(sig, 0);
    }
    return sig;
}
