// build: /Zc:wchar_t-
// Gives a local variable its number and adds its type to the signature of the locals.
#include "context.h"
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[8];
    struct tagMOD *mod;
    char field_c[0xc];
    int offset;
    int field_1c;
    unsigned flags;
    int field_24;
    unsigned key;
    char field_2c[9];
    unsigned char field_35;
    char field_36[0xa];
    unsigned char field_40;
    char field_41[0xc];
    unsigned field_4d;
    char field_51[4];
    struct tagCORSIG *signature;
    char field_59[0x49];
    unsigned long localSignature;
};
#pragma pack(pop)
struct tagCORSIG {
    unsigned length;
    unsigned char bytes[1];
};
struct tagMOD {
    char field_0[0x2f4];
    char scope[0xa0];
    unsigned flags;
};
struct tagSYM {
    unsigned type;
    tagSYMBOL *symbol;
    unsigned char kind;
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    tagSYM *owner;
    char field_10[0x1c];
    unsigned index;
    int field_30;
    tagSYM *next;
    int field_38;
    int field_3c;
    unsigned uses;
    char field_44[0x20];
};
extern "C" void *__cdecl memcpy(void *, const void *, unsigned);
#pragma function(memcpy)
#define READER(name, member) static __forceinline unsigned Read_##name() { unsigned *p = &tlsContext.member; __assume(p != 0); return *p; }
READER(capacity, wvmCapacity)
READER(length, wvmLength)
READER(locals, wvmLocals)
__declspec(noreturn) void assert(const unsigned short *, int);
char *getmem(unsigned pool, unsigned size);
int WvmWriteSig(unsigned char *, unsigned long, tagSYM *);
void WvmAttachTypeSigSym(tagSYMBOL *);
static __forceinline unsigned char *Read_buffer() { unsigned char **p = &tlsContext.wvmBuffer; __assume(p != 0); return *p; }
// @ 0x100efa30 forced 0,1,2,7,11,13,15,16,18,3,4,5,14,6,8,17/9,10,12
void WvmAllocLocal(tagSYM *sym)
{
    tagSYMBOL *symbol = sym->owner->symbol;
    unsigned need;
    if (symbol && (symbol->flags & 0x2000000))
        need = symbol->signature->length;
    else {
        unsigned base = sym->owner->type >> 12 & 0x1f;
        if (base == 6 || base == 7)
            need = 5;
        else
            need = 1;
    }
    while (Read_length() + need >= Read_capacity()) {
        tlsContext.wvmCapacity += 0x400;
        unsigned char *larger = (unsigned char *)getmem(8, tlsContext.wvmCapacity);
        memcpy(larger, tlsContext.wvmBuffer, Read_length());
        tlsContext.wvmBuffer = larger;
    }
    tlsContext.wvmLength += WvmWriteSig(tlsContext.wvmLength + Read_buffer(), Read_capacity() - Read_length(), sym);
    if (Read_length() >= Read_capacity())
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\mdmiscw.c", 0x272);
    if (sym->kind == 3) {
        sym->index = Read_locals();
        tlsContext.wvmLocals++;
    } else
{
        unsigned index = tlsContext.wvmLocals;
        tlsContext.wvmLocals = index + 1;
        sym->symbol->offset = index;
    }
    if (tlsContext.module->flags & 0x1000)
        WvmAttachTypeSigSym(symbol);
}
