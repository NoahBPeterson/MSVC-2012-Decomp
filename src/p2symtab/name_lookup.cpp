// build: /Oi /Zc:wchar_t-
#include "symtab.h"
#include "context.h"
extern "C" unsigned __cdecl strlen(const char *);
extern tagSYMTAB Symtab0;
tagSYMBOL *symtablook(tagSYMTAB *, unsigned long);
tagSYMBOL *newnametabwithname(char *, tagSYMTAB *, unsigned, long, unsigned short,
                              tagMEMPOOL, int, unsigned long, unsigned char, int);
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg, AllowCompatibleILVersions;

// @ 0x10090a00 forced 0,2,3/1; reg _size$1 edi; reg t130 esi; shrinkwrap off
tagSYMBOL *newname(unsigned kind, long size, unsigned short type, tagMEMPOOL pool,
                   int storage, unsigned long flags)
{
    tagSYMTAB *table = pool == 4 ? &Symtab0 : tlsContext.funcSymtab;
    return newnametabwithname(0, table, kind, size, type, pool, storage, flags, 0, 1);
}

// @ 0x10120180 forced 0,2,3,4,5,6,7,12,14,15,8,11,13,1/9,10
int share_namestring(tagSYMBOL *sym, int)
{
    char *name = sym->name;
    if (!name)
        return 0;
    unsigned limit = ((tagGLOBALSTATE *)tlsContext.module)->maxSharedName;
    if (limit && strlen(name) > limit)
        return 0;
    switch (sym->field_34) {
    case 1:
        if ((sym->flags_3b & 0x1e0) == 0x20) {
            if (*name == '?')
                return 1;
        }
        return 0;
    case 4:
    case 9:
        return 1;
    default:
        return 0;
    }
}

// @ 0x10118570 forced 0,1,14/2,3,4,5,6,7,9,8,10,11,12,13
void remove_segment(tagSYMBOL *sym)
{
    if (!Ltcg.value)
        return;
    tagMOD *module = sym->module;
    if (!(module->charflags & 1))
        return;
    tagSYMBOL *p = module->segments;
    if (!p)
        return;
    tagSYMBOL *prev = 0;
    do {
        if (p == sym)
            break;
        prev = p;
        p = p->nextSegment;
    } while (p);
    if (p) {
        if (prev)
            prev->nextSegment = sym->nextSegment;
        else
            module->segments = sym->nextSegment;
        if (module->lastSegment == sym)
            module->lastSegment = prev;
        sym->nextSegment = 0;
    }
}

// @ 0x1012e170 forced 0,12,13/1,2,3,4,5,6,7,8,9,10,11
int compare_il_version_compatibility(int a, int b)
{
    if (AllowCompatibleILVersions.value) {
        if ((a == 20080116 || a == 20081106 || a == 20081201) &&
            (b == 20080116 || b == 20081106 || b == 20081201))
            return 0;
        if ((a == 20100610 || a == 20100826) && (b == 20100610 || b == 20100826))
            return 0;
    }
    return a - b;
}

// @ 0x1007b020 forced 0,1,12,13,2,3,4,6,7,11,5/8,9,10
int SsrIsExternGlobal(tagSYMBOL *sym)
{
    if (sym->field_34 != 1)
        return 0;
    switch ((sym->storageFlags >> 1) & 7) {
    case 1:
    case 3:
        return 0;
    case 2:
    case 4:
    case 6:
        switch ((sym->flags_3b >> 5) & 15) {
        case 1:
        case 3:
        case 4:
            return 0;
        case 2:
            return 1;
        default:
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2symtab.c", 0xf1d);
        }
        break;
    default:
        return 0;
    }
}
