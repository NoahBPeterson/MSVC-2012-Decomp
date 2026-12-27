// build: /Zc:wchar_t-
// Writes the metadata signature of a symbol's type.
class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;
};
#pragma pack(pop)
struct tagSYMLINK {
    unsigned type;
    tagSYMBOL *symbol;
    char field_8[0x1c];
    unsigned index;
};
struct tagSYM {
    TupleType type;
    int field_4;
    int field_8;
    tagSYMLINK *link;
};
struct tagCORSIG {
    unsigned length;
    unsigned char bytes[1];
};
struct tagCILMETASCOPE;
struct tagMOD {
    char field_0[0x2f4];
    char scope[4];
};
struct TLSSTATE { char field_0[0x848]; tagMOD *module; };
extern __declspec(thread) TLSSTATE tls_8;
extern "C" void *__cdecl memcpy(void *, const void *, unsigned);
#pragma function(memcpy)
__declspec(noreturn) void assert(const unsigned short *, int);
char *getmem(unsigned pool, unsigned size);
tagCORSIG *ModGetCorSig(tagSYMBOL *, int);
void IMetaCreateUniqStruct(tagCILMETASCOPE *, tagCORSIG *, int, unsigned);
int WvmWriteCEEType(unsigned char *, int, TupleType);
// @ 0x100efb40 forced 0,1,2,5,12,6,7,8,3/10,4,9,11; conv ?WvmWriteCEEType@@YIHPAEHVTupleType@@@Z dead=1; conv ?IMetaCreateUniqStruct@@YIXPAUtagCILMETASCOPE@@PAUtagCORSIG@@HI@Z dead=2; frame align pad; ftail L8 off; reg t225 ecx
int WvmWriteSig(unsigned char *out, unsigned long size, tagSYM *sym)
{
    tagSYMLINK *link = sym->link;
    if (link->symbol && (link->symbol->flags & 0x2000000)) {
        tagCORSIG *sig = ModGetCorSig(link->symbol, 0);
        if (sig->length >= size)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\mdmiscw.c", 0x203);
        memcpy(out, sig->bytes, sig->length);
        return sig->length;
    }
    unsigned base = link->type >> 12 & 0x1f;
    if (base == 6 || base == 7) {
        unsigned index = link->index;
        tagCORSIG *sig = (tagCORSIG *)getmem(0, 9);
        TLSSTATE *state = &tls_8;
        __assume(state != 0);
        IMetaCreateUniqStruct((tagCILMETASCOPE *)state->module->scope, sig, 0, index);
        if (sig->length >= size)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\mdmiscw.c", 0x213);
        memcpy(out, sig->bytes, sig->length);
        return sig->length;
    }
    return WvmWriteCEEType(out, size, sym->type);
}
