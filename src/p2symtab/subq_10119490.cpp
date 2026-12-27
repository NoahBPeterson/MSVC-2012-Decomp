// build: /Zc:wchar_t-
#include <string.h>
#pragma intrinsic(strlen, strcpy, strcat)

extern "C" __declspec(dllimport) char *__cdecl __unDName(char *, const char *, int,
                                  void *(__cdecl *)(unsigned), void (__cdecl *)(void *), unsigned short);

void *__cdecl undname_getmem(unsigned size);
void __cdecl undname_freemem(void *memory);
__declspec(noreturn) void assert(const unsigned short *, int);

struct ThreadState {
    char field_0[0x1858];
    char name[0x1020];                   // 0x1858: the undecorated name
    char adjustor[0x1020];               // 0x2878: the adjustor part of it
};
extern __declspec(thread) ThreadState tls_0;

static __forceinline char *Undecorated()
{
    ThreadState *state = &tls_0;
    __assume(state != 0);
    return state->name;
}

static __forceinline char *Adjustor()
{
    ThreadState *state = &tls_0;
    __assume(state != 0);
    return state->adjustor;
}

// @ 0x10119490 forced 0,1,12,14,22,2,11,3,6,7,8,10,15,16,17,18,19,21,9,4,13/20,5
// Undecorates name into the thread's buffer; an "`adjustor{N}'" thunk gets "[thunk]:" in front.
// a2 != 0 = listing form (shorter flags).
char *__fastcall cxx_undname_aux(char *name, int a2, int a3)
{
    char *out = Undecorated();
    int size = 0x1020;
    char *adj = 0;

    if (a2 == 0 && a3 != 0) {
        __unDName(out, name, size, undname_getmem, undname_freemem, 0);
        adj = strstr(Undecorated(), "`adjustor");
        if (adj != 0) {
            char *quote = strchr(Undecorated(), '\'');
            if (quote == 0)
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2symtab.c", 0xb42);
            quote[1] = 0;
            if (strlen(adj) >= 0x1020)
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2symtab.c", 0xb46);
            strcpy_s(Adjustor(), 0x1020, adj);
            adj = Adjustor();
            strcpy_s(Undecorated(), 0x1020, "[thunk]:");
            out = Undecorated() + 8;
            size = 0x1018;
        }
    }
    unsigned flags;
    if (a2 != 0)
        flags = 0x80;
    else
        flags = 0x1000;
    flags |= 0x800;
    __unDName(out, name, size, undname_getmem, undname_freemem, flags);
    if (adj != 0) {
        char *total = Undecorated();
        if (strlen(total) + strlen(adj) > 0x101e)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2symtab.c", 0xb5b);
        strcat_s(total, 0x1020, adj);
    }
    return Undecorated();
}
