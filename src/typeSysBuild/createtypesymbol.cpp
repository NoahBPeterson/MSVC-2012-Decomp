// build: ltcg /GS /Zc:wchar_t-
// Makes a type symbol named by the narrow form of a wide name.
struct tagMOD {
    tagMOD *next;
    void *symtab;
};
struct tagSYMBOL {
    tagSYMBOL *link;
    char *name;
};
enum tagSSR_TYPE { SSR_1 = 1 };
enum tagMEMPOOL { POOL_27 = 0x27 };
tagSYMBOL *newsym(tagSSR_TYPE, tagMEMPOOL);
char *pstrdup(const char *, tagMEMPOOL);
unsigned long newkey();
unsigned long SSSetKey(tagSYMBOL *, unsigned long);
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;
struct ThreadState {
    char field_0[0x850];
    tagMOD *module;
    void *symtab;
};
__declspec(thread) ThreadState tls_0;
namespace TypeSystem {
class Builder {
public:
    void MemoizeSymbolInHashTables(tagSYMBOL *);
};
}

typedef unsigned size_t;
#define _TRUNCATE ((size_t)-1)
int __cdecl wcstombs_s(size_t *converted, char *dst, size_t size, const unsigned short *src, size_t count);
// The secure template: the size comes from the array.
template<size_t N> __declspec(noinline) int __cdecl wcstombs_s(size_t *converted, char (&dst)[N], const unsigned short *src, size_t count)
{
    return wcstombs_s(converted, dst, N, src, count);
}
extern AccessControlled<TypeSystem::Builder *, ValidateNoWorkerWrite> g_103f33b8;
namespace TypeSystem {
class LookupContext {
    tagSYMBOL *CreateTypeSymbol(unsigned short *name);
};
// @ 0x101a2830 forced 0,4/1,2,3; frame align pad
tagSYMBOL *LookupContext::CreateTypeSymbol(unsigned short *wide)
{
    size_t converted = 0;
    char name[0x400];
    wcstombs_s(&converted, name, wide, _TRUNCATE);
    tagMOD *mod = tls_0.module;
    if (!mod) {
        mod = ModListHead.value;
        if (mod)
            tls_0.symtab = mod->symtab;
        tls_0.module = mod;
    }
    tagSYMBOL *sym = newsym(SSR_1, POOL_27);
    sym->name = pstrdup(name, POOL_27);
    SSSetKey(sym, newkey());
    g_103f33b8.value->MemoizeSymbolInHashTables(sym);
    tls_0.module = mod;
    return sym;
}
}
