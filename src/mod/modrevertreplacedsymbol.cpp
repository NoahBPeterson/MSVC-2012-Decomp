// Takes a symbol back out of the table of replaced symbols and restores it.
#include "context.h"
struct tagMOD;
#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *link;
    char *name;
    tagMOD *module;
    tagSYMBOL *segment;
    char field_10[0x18];
    unsigned key;
    char field_2c[8];
    unsigned char kind;
    char field_35[6];
    unsigned typeInfo;
};
#pragma pack(pop)
struct tagL2REPLACEDSYMTAB { tagSYMBOL *buckets[0x200]; };
extern tagL2REPLACEDSYMTAB L2ReplacedSymtab;
void MscSwapSsrToBeAllocatedSegs(tagSYMBOL *, tagSYMBOL *);
tagSYMBOL *ModReplaceL2Ssr(tagSYMBOL *, tagSYMBOL *, int);
unsigned SSSetIsWpaNoRestrict(tagSYMBOL *, unsigned);
void ModDeleteSsrInNameSymtab(tagSYMBOL *);
tagSYMBOL *add_import(tagSYMBOL *);
unsigned long ModHashName(const char *);
void ModAddSsrInNameSymtab(tagSYMBOL *, unsigned long);
void ModReplaceSsrInNameSymtab(tagSYMBOL *, tagSYMBOL *);
// @ 0x10118520 forced 0,3,4,1,2,23,24/5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22
int ModRevertReplacedSymbol(tagSYMBOL *sym)
{
    unsigned key = sym->key;
    tagSYMBOL **link = &L2ReplacedSymtab.buckets[(unsigned short)(key & 0x1ff)];
    for (tagSYMBOL *r = L2ReplacedSymtab.buckets[key & 0x1ff]; r; r = r->link) {
        if (r->key == key) {
            if ((sym->kind == 1 && (sym->typeInfo & 0x1e0) == 0x20 && (r->typeInfo & 0x1e0) == 0x20 ||
                 sym->kind == 4 && (sym->typeInfo & 0x1e0) == 0xa0 && (r->typeInfo & 0x1e0) == 0xa0) &&
                sym->segment) {
                tagSYMBOL *segment = r->segment;
                MscSwapSsrToBeAllocatedSegs(sym, r);
                r->segment = sym->segment;
                sym->segment = segment;
            }
            *link = r->link;
            ModReplaceL2Ssr(sym, r, 0);
            if (r->kind == 1 || r->kind == 4) {
                if (r->kind == 4)
                    r->typeInfo &= ~0x400000;
                else
                    SSSetIsWpaNoRestrict(r, 0);
            }
            if ((r->typeInfo & 0x400) && !(r->typeInfo & 0x800)) {
                ModDeleteSsrInNameSymtab(sym);
                tagMOD *saved = tlsContext.module;
                tlsContext.module = r->module;
                add_import(r);
                tlsContext.module = saved;
                ModAddSsrInNameSymtab(r, ModHashName(r->name));
            } else
                ModReplaceSsrInNameSymtab(sym, r);
            return 1;
        }
        link = &r->link;
    }
    return 0;
}
