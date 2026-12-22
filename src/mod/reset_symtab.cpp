#include "mod.h"
struct tagL2REPLACEDSYMTAB { tagSYMBOL *buckets[512]; };
extern tagL2REPLACEDSYMTAB L2ReplacedSymtab;
extern __declspec(thread) char tls_0[];
unsigned SSGetIsWpaNoRestrict(tagSYMBOL *);
int SsrFree(tagSYMBOL *);
void ModAddPendingNativeSymsReplacedByManaged(tagSYMBOL *);

// @ 0x10117d60 forced 0,1,2,3,10,11,12,13,14,16,15,17,19,20,21,22,4,6,7,9,5~,8,18; reg table ebx; reg next eax
void ModResetReplacedSymtab()
{
    for (int i = 0; i < 512; ++i) {
        tagSYMBOL *sym = L2ReplacedSymtab.buckets[i];
        L2ReplacedSymtab.buckets[i] = 0;
        while (sym) {
            tagSYMBOL *next = sym->nextL2;
            unsigned bucket = sym->key & 1023;
            tagSYMLIST **table = (tagSYMLIST **)(tls_0 + 0x858);
            tagSYMLIST *entry = table[bucket], *prev = 0;
            while (entry && entry->symbol != sym) {
                prev = entry;
                entry = entry->next;
            }
            if (entry) {
                if (prev)
                    prev->next = entry->next;
                else
                    table[bucket] = entry->next;
            }
            if (sym->key)
                sym->key = 0;
            if ((sym->kind == 4 || sym->kind == 1) &&
                (sym->kind == 4 ? (sym->typeInfo >> 22) & 1 : SSGetIsWpaNoRestrict(sym)))
                ModAddPendingNativeSymsReplacedByManaged(sym);
            else
                SsrFree(sym);
            sym = next;
        }
    }
}
