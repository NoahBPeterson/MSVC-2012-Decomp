// build: /Oi
#include "symtab.h"
extern "C" unsigned __cdecl strlen(const char *);
extern __declspec(thread) tagSYMTAB *tls_f704;
extern tagSYMTAB Symtab0;
tagSYMBOL *symtablook(tagSYMTAB *, unsigned long);
tagSYMBOL *newnametabwithname(char *, tagSYMTAB *, unsigned, long, unsigned short,
                              tagMEMPOOL, int, unsigned long, unsigned char, int);
template<class T, class V> class AccessControlled { public: T value; };

// @ 0x1012d3b0 forced 0,1,3,2; frame align pad; reg t140 eax; reg t141 eax
tagSYMBOL *SsrInitSymLookup(tagFUNC *func, tagSYMBOL *sym, int key)
{
    tagSYMBOL *result;
    if (tls_850 != (tagGLOBALSTATE *)sym->module) {
        tls_850 = (tagGLOBALSTATE *)sym->module;
        result = symtablook(&Symtab0, key);
        tls_850 = (tagGLOBALSTATE *)func->symbol->module;
    } else {
        result = symtablook(func->symbols, key);
    }
    return result;
}

int share_namestring(tagSYMBOL *sym, int);
void remove_segment(tagSYMBOL *sym);

int compare_il_version_compatibility(int a, int b);
extern const unsigned short g_10018870[];

int SsrIsExternGlobal(tagSYMBOL *sym);