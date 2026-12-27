// build: /Zc:wchar_t-
// und_name_aux (p2symtab.obj): the name to show for a symbol.
extern "C" {
unsigned __cdecl strlen(const char *);
__declspec(dllimport) char *__cdecl strchr(const char *, int);
__declspec(dllimport) int __cdecl strcpy_s(char *, unsigned, const char *);
__declspec(dllimport) int __cdecl strcat_s(char *, unsigned, const char *);
}
#pragma intrinsic(strlen)

struct tagMOD;
struct tagSYMBOL {
    char field_0[4];
    char *name;              // 0x04
    tagMOD *module;          // 0x08
    char field_c[0x14];
    union {
        unsigned flags;      // 0x20
        struct {
            unsigned : 2;
            unsigned scope : 3;
        };
    };
    char field_24[0x10];
    unsigned char kind;      // 0x34
};
struct tagMOD {
    char field_0[0x388];
    unsigned flags_388;      // 0x388: bit 2: the module has managed code
    char field_38c[0xc];
    unsigned flags_398;      // 0x398
};
enum { NAME_SIZE = 0x1020 };
struct ThreadState {
    char field_0[0x850];
    tagMOD *module;                  // 0x850
    char field_854[0x1004];
    char copy[NAME_SIZE];            // 0x1858
    char managedName[NAME_SIZE];     // 0x2878
};
extern __declspec(thread) ThreadState tls_0;

__declspec(noreturn) void assert(const unsigned short *file, int line);
char *cxx_undname_aux(char *name, int, int);

// The name up to the first '@', in the thread's buffer.
static __forceinline char *CutAtSign(int line)
{
    char *at = strchr(tls_0.copy, '@');
    if (!at)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2symtab.c", line);
    *at = 0;
    return tls_0.copy;
}

// A decorated name that does not undecorate, of managed code: "?A.B..ctor@@..." is A::B::.ctor.
static __forceinline char *ManagedName(char *name)
{
    int hasPart = 0;
    unsigned room = NAME_SIZE;
    if (strlen(name) >= NAME_SIZE)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2symtab.c", 0xa13);
    strcpy_s(tls_0.copy, NAME_SIZE, name + 1);
    char *next = CutAtSign(0xa16);
    char *part = next;
    char *dot;
    tls_0.managedName[0] = 0;
    do {
        dot = strchr(next, '.');
        if (dot) {
            *dot = 0;
            next = dot + 1;
        }
        if (!hasPart) {
            if (room <= strlen(part))
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2symtab.c", 0xa23);
            hasPart = 1;
        } else {
            if (room <= strlen(part) + 2)
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2symtab.c", 0xa26);
            strcat_s(tls_0.managedName, room, "::");
            room -= 2;
        }
        strcat_s(tls_0.managedName, room, part);
        room -= strlen(part);
        if (dot) {
            part = next;
            if (*next == '.')
                next++;
        }
    } while (dot && room > 0);
    if (!room)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2symtab.c", 0xa38);
    return tls_0.managedName;
}

static __forceinline bool InScope(tagSYMBOL *sym, unsigned scope)
{
    unsigned flags = sym->flags;
    __assume(sym != 0);          // an assertion of the original: keeps the tests apart
    return (flags & 0x1c) == scope;
}

// A function that only this module, or only this scope, sees.
static __forceinline bool IsLocalFunction(tagSYMBOL *sym)
{
    if (sym->kind != 4)
        return false;
    return InScope(sym, 0x10) || InScope(sym, 4);
}

static __forceinline char *PlainName(tagSYMBOL *sym, char *name)
{
    unsigned flags = sym->flags;
    if (flags & 0x200000) {
        int kind = sym->kind;
        if (kind == 1 || (kind == 4 && (flags & 0xc) == 0xc))
            return name;
    }
    if (IsLocalFunction(sym)) {
        if (tls_0.module->flags_398 & 2) {
            if (strlen(name) >= NAME_SIZE)
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2symtab.c", 0xacf);
            strcpy_s(tls_0.copy, NAME_SIZE, name);
        } else if (InScope(sym, 0x10)) {
            if (strlen(name) >= NAME_SIZE)
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2symtab.c", 0xadb);
            strcpy_s(tls_0.copy, NAME_SIZE, name);
        } else {
            if (strlen(name) - 1 >= NAME_SIZE)
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2symtab.c", 0xae2);
            strcpy_s(tls_0.copy, NAME_SIZE, name + 1);
        }
        return CutAtSign(0xaed);
    }
    if ((tls_0.module->flags_398 & 2) && (tls_0.module->flags_398 & 1))
        return name;
    if (sym->kind == 4 && InScope(sym, 0xc))
        return name;
    return name;
}

static __forceinline char *NameOf(tagSYMBOL *sym, int a2, int a3)
{
    char *name = sym->name;
    char *result;
    if (!name)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2symtab.c", 0xa01);
    if (*name != '?') {
        result = PlainName(sym, name);
    } else {
        result = cxx_undname_aux(name, a2, a3);
        if (!*result)
            result = name;
        if (*result == '?' && (tls_0.module->flags_388 & 4))
            result = ManagedName(name);
    }
    return result;
}

// @ 0x101193c0 forced 0,1,2,9,10,11,8,3,4,5,6,7,18,19,14,15,16,20,17,12,13/22,46,47,48,50,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,70,72,69,21,24,71,23,51,49,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,42,43,45,44,41; lines docs/forced/101193c0.txt
char *und_name_aux(tagSYMBOL *sym, int a2, int a3)
{
    tagMOD *saved = tls_0.module;
    if (!saved)
        tls_0.module = sym->module;
    char *result = NameOf(sym, a2, a3);
    tls_0.module = saved;
    return result;
}
