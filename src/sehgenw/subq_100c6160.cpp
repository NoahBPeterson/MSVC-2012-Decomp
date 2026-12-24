// build: ltcg
// @ 0x100c6160 forced 0,1,2,3,4,5,7,8,9,10,11,13,6/12; frame align pad; conv ?GetCorMethodSym@@YAPAUtagSYMBOL@@PBG0DPADPAUtagCORSIG@@HZZ align; conv ?MakeCodeAddr@Tuple@@SIPAV1@KPAUtagSYMBOL@@@Z align
// WvmEhMakeComCall: build a call to System.Runtime.InteropServices.Marshal.<name>()
// and make its result the definition of dst.
#include <wchar.h>
#pragma intrinsic(wcscmp)

struct tagSYMBOL;
struct tagCORSIG;
struct tagSYM;
class Tuple;

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

// Named by address: in a linked file the check also compares the padding behind a literal.
extern const wchar_t g_1001ac90[];      // L"GetExceptionPointers"
extern const wchar_t g_1001acc8[];      // L"System.Runtime.InteropServices.Marshal"

typedef void (__fastcall *Insert)(Tuple *, Tuple *);

struct tagSYM {
    char field_0[9];
    unsigned char flags;
    char field_a[2];
    tagSYM *root;               // 0x0c
    tagSYM *nextEquiv;          // 0x10
    int field_14;
    Tuple *def;                 // 0x18
    char field_1c[8];
    long size;                  // 0x24
    long offset;                // 0x28
};

class Tuple {
public:
    void *vtable;               // 0x00
    Tuple *next;                // 0x04
    int opcode;                 // 0x08
    unsigned char kind;         // 0x0c
    char field_d[3];
    TupleType type;             // 0x10
    int field_14;
    Tuple *prev;                // 0x18
    int field_1c;
    unsigned short line;        // 0x20
    unsigned short field_22;
    tagSYM *sym;                // 0x24
    int field_28;
    tagSYM *label;              // 0x2c
    Tuple *src;                 // 0x30
    Tuple *dst;                 // 0x34
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeCodeAddr(unsigned long op, tagSYMBOL *sym);
    static Tuple *MakeCall(unsigned long opcode, TupleType type, Tuple *dst, Tuple *callee,
                           unsigned char convention, Insert insert, Tuple *where);
};

char *getmem(unsigned pool, unsigned size);
tagSYMBOL *__cdecl GetCorMethodSym(const unsigned short *, const unsigned short *, char, char *, tagCORSIG *, int, ...);

// Its body stands in sym/setdef.cpp. It is here because the linked caller keeps the call in edx over the call.
__declspec(noinline) void SymSetSyDef(tagSYM *sym, Tuple *def)
{
    for (tagSYM *s = sym->root; s; s = s->nextEquiv)
        if (s == sym || (s->offset < sym->size + sym->offset && sym->offset < s->size + s->offset))
            s->def = def;
}

Tuple *__fastcall WvmEhMakeComCall(Tuple *dst, unsigned short *name, Insert insert, Tuple *where)
{
    unsigned char *sig = (unsigned char *)getmem(0, 5);
    Tuple *call;

    sig[4] = 8;
    *(int *)sig = 1;
    if (wcscmp((const wchar_t *)name, g_1001ac90) == 0) {
        sig[4] = 0x18;
        *(int *)sig = 1;
    }
    call = Tuple::MakeCall(0x545, dst->type, dst,
        Tuple::MakeCodeAddr(0x505, GetCorMethodSym((const unsigned short *)g_1001acc8,
                                               name, 3, 0, (tagCORSIG *)sig, 0)),
        0xc, insert, where);
    if (dst->kind == 1) {
        tagSYM *s = dst->sym;
        if (s->root->nextEquiv == 0)
            s->def = call;
        else
            SymSetSyDef(s, call);
    }
    return call;
}
