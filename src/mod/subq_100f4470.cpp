// ModReplaceL2Ssr from mod.obj: puts a symbol into the place of another one in the module's symbol table.
#include "context.h"

struct tagMODULE {
    char field_0[0x398];
    unsigned char flags398;         // 0x398
};
#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *hashNext;            // 0x00
    char *name;                     // 0x04
    tagMODULE *module;              // 0x08
    char field_c[0x1c];
    unsigned long key;              // 0x28
    char field_2c[8];
    unsigned char symbolClass;      // 0x34
    char field_35[6];
    unsigned flags;                 // 0x3b
};
#pragma pack(pop)

struct tagL2SYMTAB { tagSYMBOL *buckets[0x4000]; };
struct tagL2REPLACEDSYMTAB { tagSYMBOL *buckets[0x200]; };
extern tagL2SYMTAB L2Symtab;
extern tagL2REPLACEDSYMTAB L2ReplacedSymtab;
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
struct tagMOD;
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> g_103e81b4;               // the module whose symbols are kept in a list

class FESYMMAP {
public:
    int RemoveEntry(tagSYMBOL *symbol);
};

void ModMergeL2Ssr(tagSYMBOL *to, tagSYMBOL *from);
tagSYMBOL *get_import_helper(tagSYMBOL *symbol, int);
tagSYMBOL *remove_import(tagSYMBOL *symbol);
void ModDeleteSsrInNameSymtab(tagSYMBOL *symbol);
void ModRemoveFromSsrList(tagSYMBOL *symbol);
void ModDeleteSsrInL2Symtab(tagSYMBOL *symbol);
unsigned long SSSetKey(tagSYMBOL *symbol, unsigned long key);
int SsrFree(tagSYMBOL *symbol);
int ModNewSymHasMoreMetaInfo(tagSYMBOL *old, tagSYMBOL *replacement);
void ModPatchSegmentName(tagSYMBOL *symbol);
void ModAddToSsrList(tagSYMBOL *symbol);
unsigned SSSetIsWpaNoRestrict(tagSYMBOL *symbol, unsigned value);

static __forceinline unsigned Flag(tagSYMBOL *symbol, int bit)
{
    unsigned flag = symbol->flags >> bit & 1;
    __assume(symbol != 0);
    return flag;
}

static __forceinline void SwapNames(tagSYMBOL *old, tagSYMBOL *replacement)
{
    char *name = old->name;
    old->name = replacement->name;
    replacement->name = name;
    ModPatchSegmentName(replacement);
}

static __forceinline void FreeSymbol(tagSYMBOL *symbol)
{
    (*(FESYMMAP *)tlsContext.symbolMap).RemoveEntry(symbol);
    SSSetKey(symbol, 0);
    SsrFree(symbol);
}

// @ 0x100f4470 forced 0,1,2,4,3,5,6,7,15,8,9,10,11,12,13,14~/16,17,18,19,20,21,22,23,25,26,27,28,29,30,31,24; counts entry=1000 fill L5#1=1000/0 L5#2=0/0 L7=0/0 L9=0/0 L19=1000/0 L21#1=0/0 L21#2=0/0 L27=900/100 L34=1000/0 L38=500/500 L44#1=400/100 L44#2=50/50 L45=450/0 L46=0/0 L56#1=1000/0 L56#2=0/0 L56#3=0/0 L59=500/500; speed off; frame align on; conv ?get_import_helper@@YIPAUtagSYMBOL@@PAU1@H@Z dead=1; conv ?SSSetIsWpaNoRestrict@@YIIPAUtagSYMBOL@@I@Z dead=0; conv ?ModDeleteSsrInL2Symtab@@YIXPAUtagSYMBOL@@@Z dead=0
tagSYMBOL *__fastcall ModReplaceL2Ssr(tagSYMBOL *old, tagSYMBOL *replacement, int keepOld)
{
    ModMergeL2Ssr(replacement, old);
    unsigned hasHelper = Flag(old, 11);
    if (hasHelper &&
        !Flag(replacement, 10)) {
        tagSYMBOL *helper = get_import_helper(old, 0);
        if (helper) {
            remove_import(helper);
            if (old->module != replacement->module)
                SwapNames(old, replacement);
            ModDeleteSsrInNameSymtab(helper);
            ModReplaceL2Ssr(helper, replacement, 1);
            ModRemoveFromSsrList(old);
            old->flags &= ~0x800;
            ModDeleteSsrInL2Symtab(old);
            FreeSymbol(old);
            return replacement;
        }
    } else if (old->flags & 0x400) {
        if (!hasHelper &&
            (replacement->flags & 0x400))
            remove_import(old);
    }

    tagSYMBOL **link = &L2Symtab.buckets[(old->key >> 16 ^ old->key) & 0x3fff];
    tagSYMBOL *entry = *link;
    while (entry != old) {
        link = &entry->hashNext;
        entry = entry->hashNext;
    }
    *link = replacement;
    replacement->hashNext = entry->hashNext;
    SSSetKey(replacement, entry->key);
    if (old->module == replacement->module) {
        ModRemoveFromSsrList(entry);
        FreeSymbol(old);
    } else {
        if (keepOld) {
            unsigned bucket = entry->key & 0x1ff;
            entry->hashNext = L2ReplacedSymtab.buckets[bucket];
            L2ReplacedSymtab.buckets[bucket] = entry;
            unsigned char symbolClass = old->symbolClass;
            if (symbolClass == 4 ||
                symbolClass == 1) {
                if (ModNewSymHasMoreMetaInfo(old, replacement)) {
                    if (symbolClass == 4)
                        old->flags |= 0x400000;
                    else
                        SSSetIsWpaNoRestrict(old, 1);
                    replacement->name = old->name;
                }
            }
        }
        if (!((replacement->flags ^ old->flags) & 0x400) ||
            ((old->module->flags398 & 2) &&
             old->symbolClass == 4))
            SwapNames(old, replacement);
    }
    if (replacement->module == ((tagMODULE *)g_103e81b4.value))
        ModAddToSsrList(replacement);
    return replacement;
}
