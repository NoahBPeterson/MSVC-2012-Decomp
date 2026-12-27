// The library entry for a managed-code helper method name ("Class::name(sig)"),
// defining the method in the module's metadata emitter the first time
// (p2symtab.obj).
// build: /GS /Zc:wchar_t-

#include <stdarg.h>

#pragma pack(push, 1)
struct SymbolMethod {               // the managed-code half of a symbol
    char field_0[0x10];
    unsigned token;                 // 0x10
    char kind;                      // 0x14
    char field_15[8];
};
#pragma pack(pop)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;                 // 0x20
    char field_24[0x30];
    SymbolMethod *method;           // 0x54
};
struct tagCORSIG {
    unsigned len;                   // 0x00
    unsigned char data[1];          // 0x04
};
struct tagCILMETASCOPE;
struct tagSYM;
struct tagMOD {
    char field_0[0x2f4];
    char scope[0x40];               // 0x2f4: a tagCILMETASCOPE
};

extern __declspec(thread) tagMOD *tls_850;   // Module
class NoValidation;
template <class T, class Validate> class AccessControlled {
    T value;
public:
    __forceinline operator T() const { return value; }
};
extern AccessControlled<int, NoValidation> IsCorModule;

char *IMetaMakePrettyName(const unsigned short *type, const unsigned short *method);
void IMetaGetSystemMethod(tagCILMETASCOPE *scope, const unsigned short *type, const unsigned short *name,
                          void *blob, int n, unsigned *token);
int WvmWriteSig(unsigned char *out, unsigned long size, tagSYM *sym);
extern "C" void *__cdecl memcpy(void *dst, const void *src, unsigned n);
extern "C" void *__cdecl _alloca(unsigned n);
extern "C" __declspec(dllimport) int __cdecl _snprintf_s(char *buf, unsigned size, unsigned count, const char *fmt, ...);
tagSYMBOL *__fastcall libentry(const char *name, int type, unsigned long flags);
char *getmem(unsigned pool, unsigned size);
void assert(const unsigned short *file, int line);

// Whether a method of this kind is called on an object.
static __forceinline int HasThis(char kind)
{
    if (kind < 0)
        return 0;
    if (kind <= 2)
        return 1;
    if (kind <= 3)
        return 0;
    if (kind <= 5)
        return 1;
    return 0;
}

// @ 0x100c6230 forced 0,5,6,18,7,8,9,12,14,17,11,15/1,4,2,13,3,10,16; frame align pad
tagSYMBOL *__cdecl GetCorMethodSym(const unsigned short *name, const unsigned short *cls, char kind, char *a4,
                                  tagCORSIG *sig, int nargs, ...)
{
    char pretty[0x400];

    char *nm = IMetaMakePrettyName(name, cls);
    if (a4 != 0) {
        if (_snprintf_s(pretty, 0x400, -1, "%s(%s)", nm, a4) <= 0) {
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2symtab.c", 0x1f6d);
            __assume(0);
        }
        nm = pretty;
    }
    tagSYMBOL *e = libentry(nm, 0, 0);
    if (IsCorModule && (e->flags & 0x200000) == 0) {
        unsigned char *blob = (unsigned char *)_alloca(0x400);
        unsigned token;

        blob[0] = 0;
        if (HasThis(kind))
            blob[0] = 0x20;
        blob[1] = (unsigned char)nargs;
        if (sig->len + 2 >= 0x400) {
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2symtab.c", 0x1f94);
            __assume(0);
        }
        memcpy(blob + 2, sig->data, sig->len);
        int n = sig->len + 2;
        va_list args;
        va_start(args, nargs);
        for (int k = 0; k < nargs; k++)
            n += WvmWriteSig(blob + n, 0x3ff - n, va_arg(args, tagSYM *));
        va_end(args);
        IMetaGetSystemMethod((tagCILMETASCOPE *)tls_850->scope, name, cls, blob, n, &token);
        e->flags |= 0x20000c;
        e->method = (SymbolMethod *)getmem(4, 0x1d);
        e->method->kind = kind;
        e->method->token = token;
    }
    return e;
}
