// build: ltcg /GS
// Finds the L2 SSR for a symbol: the one of the same name that it can be merged with.
#include <string.h>
#pragma intrinsic(strcmp)

struct tagMOD {
    int field_0;
    unsigned short *name;               // 0x04
    char field_8[0x390];
    unsigned char flags;                // 0x398
};

// Bits of tagSYMBOL::flags
enum {
    SYM_COMDAT     = 0x20,
    SYM_VFTABLE    = 0x80000,           // the address point is 8 bytes behind the start
};

#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *nextL2;                  // 0x00
    char *name;                         // 0x04
    tagMOD *module;                     // 0x08
    int segment;                        // 0x0c
    int field_10[3];
    int size;                           // 0x1c
    unsigned flags;                     // 0x20
    int field_24;
    unsigned long key;                  // 0x28
    int field_2c[2];
    unsigned char kind;                 // 0x34
    unsigned char field_35;
    char field_36[5];
    unsigned typeKind : 5;              // 0x3b
    unsigned scope : 4;
    unsigned : 1;
    unsigned bit10 : 1;
    unsigned isManaged : 1;
    unsigned : 3;
    unsigned bit15 : 1;
    unsigned : 1;
    unsigned bit17 : 1;
    unsigned : 6;
    unsigned char isRestrict : 1;       // 0x3f
    unsigned char : 4;
    unsigned char isArray : 1;
    unsigned char isUnion : 1;
    unsigned char : 1;
    char field_40[2];
    unsigned char : 1;                  // 0x42
    unsigned char alignLog2 : 4;
    unsigned char isAligned : 1;
    unsigned char : 2;
    char field_43[8];
    unsigned char storageClass;         // 0x4b
    signed char subKind;                // 0x4c
    char field_4d[5];
    unsigned field_52;                  // 0x52
    char field_56[6];
    unsigned field_5c;                  // 0x5c
};
#pragma pack(pop)

struct tagHASHBUCKET {
    tagHASHBUCKET *next;
    unsigned long hash;
    tagSYMBOL *symbol;
};
struct tagL2NAMESYMTAB { tagHASHBUCKET *buckets[0x33d91]; };
struct tagL2REPLACEDSYMTAB { tagSYMBOL *buckets[0x200]; };
extern tagL2NAMESYMTAB L2NameSymtab;
extern tagL2REPLACEDSYMTAB L2ReplacedSymtab;

__declspec(noreturn) void assert(const unsigned short *, int);
void __cdecl warning(unsigned level, int number, ...);
unsigned short *und_namew(tagSYMBOL *sym, int how);
int ModSymbolsNotCompatible(tagSYMBOL *a, tagSYMBOL *b);
// ModKeepNewDef as in new_definition.cpp (its marker is there), written with this file's layout of the symbol:
// with the body here the whole-program link knows that it leaves ecx alone.
__declspec(noinline) int ModKeepNewDef(tagSYMBOL *candidate, tagSYMBOL *current)
{
    unsigned char kind = candidate->kind;
    if ((kind == 1 && candidate->scope != 2) || (kind == 4 && candidate->scope == 5)) {
        if ((candidate->flags & 0x200000) && !(current->flags & 0x200000))
            return 1;
        if (current->kind == 4 && current->bit17 && !candidate->bit17)
            return 1;
    }
    if (candidate->flags & 0x20000) {
        if (candidate->size > current->size || (candidate->size == current->size && !(current->flags & 0x20000)))
            return 1;
    }
    return 0;
}
int ModKeepNewRef(tagSYMBOL *candidate, tagSYMBOL *current);
unsigned long SSSetKey(tagSYMBOL *sym, unsigned long key);
void ModMergeL2Ssr(tagSYMBOL *to, tagSYMBOL *from);
tagSYMBOL *ModReplaceL2Ssr(tagSYMBOL *old, tagSYMBOL *replacement, int keepOld);
int SsrFree(tagSYMBOL *sym);
void MscSwapSsrToBeAllocatedSegs(tagSYMBOL *a, tagSYMBOL *b);
void LtcgAddToDifferentSizeSymbolList(tagSYMBOL *a, tagSYMBOL *b);
int ModIsBuildtinVectorSymbol(tagSYMBOL *a, tagSYMBOL *b);
int ModIsNativeAndManagedPointersToMembers(tagSYMBOL *a, tagSYMBOL *b);
int ModManagedGlobalDefIsNativeOnly(tagSYMBOL *sym);
int ModManagedGlobalRefLinkWithNativeOnlyGlobalDef(tagSYMBOL *sym);
void ModFormatSsrTypeInfo(unsigned short *out, unsigned size, tagSYMBOL *sym);
tagSYMBOL *get_import_helper(tagSYMBOL *sym, int);

// Fields read through accessors with an assertion: the original reads them again at each use.
#define FIELD_READ(name, field) \
    static __forceinline unsigned name(tagSYMBOL *sym) { unsigned v = sym->field; __assume(sym != 0); return v; }
FIELD_READ(KindOf, kind)
FIELD_READ(TypeOf, typeKind)
FIELD_READ(ScopeOf, scope)
FIELD_READ(Bit10Of, bit10)
FIELD_READ(IsManaged, isManaged)
FIELD_READ(Bit15Of, bit15)
FIELD_READ(IsRestrict, isRestrict)
FIELD_READ(IsArray, isArray)
FIELD_READ(IsUnion, isUnion)
FIELD_READ(IsAligned, isAligned)

int ModDontMergeSymbol(tagSYMBOL *sym);

static __forceinline bool IsStringClass(tagSYMBOL *sym)
{
    return sym->field_35 == 0x26 || sym->field_35 == 0x59;
}

static __forceinline void SwapSegments(tagSYMBOL *sym, tagSYMBOL *old)
{
    int segment = sym->segment;
    MscSwapSsrToBeAllocatedSegs(sym, old);
    sym->segment = old->segment;
    old->segment = segment;
}

static __forceinline void SetKey(tagSYMBOL *sym, unsigned long key)
{
    if (sym->key != key)
        sym->key = key;
}

// @ 0x10121000 forced 0,3,4,5,6,7,8,9,10,11,12,21,1,2,119,120,25,27,28,29,30,32,33,34,35,36,37,38,39,43,52,47,49,61,48,121,122,24~,40,41,42,62,63,64,106,107,110,111,112,117,118,31,26,44,45,69,70,84,85,86,87,88,89,90,91,92,71,72,73,74,75,76,78,79,80,81,99,100,101,13,14,23,20~,15,16,17,18,19,46,55,56,57,58,83,102,103,113,104,105,114,53,54,93,94,108,109,77,95,96,97,98,115,116,82,65,66,67,68,50,51,59,60,22~/123,124,125,126,127,128,129,130,131,132,133,134,135,136,137,138,139,140,141,142,143,144,145,146,147,148,149,150,151,152,153,154,155,156,157,158,159,160,161,162,163,164,165,166,167,168,169,170,171; frame align on; speed off; counts entry=100000000 fill L41#1=1/0 L44#1=1/0 L47#2=1/0 L54#1=1/0 L67#1=1/0 L73#1=1/0 L91#1=1/0 L91#3=0/1 L91#4=0/1 L91#5=0/1 L91#6=1/0 L105#1=1/0 L107#2=1/0 L110#1=0/1 L110#2=1/0 L113#1=1/0 L11#2=1/0 v@1=1:100,2:100,4:100,6:100,8:100 v@2=6:100,8:800,21:100; conv ?ModFormatSsrTypeInfo@@YIXPAGIPAUtagSYMBOL@@@Z dead=1; conv ?get_import_helper@@YIPAUtagSYMBOL@@PAU1@H@Z dead=1; prio oldAlign last; reg newAlign ecx; reg t1102 ecx; reg t1103 eax; tailmerge L18,L27 off; headmerge L18,L27 off
tagSYMBOL *ModFindL2Ssr(tagSYMBOL *sym, unsigned long hash, int merge)
{
    unsigned short newType[128];
    unsigned short oldType[128];

    // ModDontMergeSymbol(sym), which the original has inlined here
    char *name = *(char *volatile *)&sym->name;     // volatile: a plain read becomes a compare with memory
    if (!name)
        return 0;
    switch (sym->kind) {
    case 1:
        if (ScopeOf(sym) == 4 || ((sym->flags & 0x200000) && (sym->flags & 0x1000000)))
            return 0;
        break;
    case 3:
        return 0;
    case 4:
        if (ScopeOf(sym) == 3)
            return 0;
        break;
    case 9:
        switch (sym->subKind) {
        case 0: case 9: case 14: case 16: case 18: case 19: case 20:
        case 26: case 27: case 32:
            return 0;
        }
        if (((sym->field_52 & 0xa00) && sym->subKind == 4) || sym->storageClass == 7)
            return 0;
    }

    for (tagHASHBUCKET *entry = L2NameSymtab.buckets[(hash ^ (hash >> 16)) % 0x33d91]; entry; entry = entry->next) {
        if (entry->hash != hash)
            continue;
        tagSYMBOL *old = entry->symbol;
        if (ModDontMergeSymbol(old) || ModSymbolsNotCompatible(sym, old) || strcmp(sym->name, old->name) != 0)
            continue;

        unsigned kind = KindOf(sym);
        if (kind == 4) {
            if (Bit15Of(sym) && ScopeOf(sym) == 5) {
                int keep = ModKeepNewDef(sym, old);
                if (keep && Bit15Of(old) && old->segment)
                    SwapSegments(sym, old);
                if (ScopeOf(old) == 4 || keep) {
                    if (Bit15Of(old) && !IsManaged(old) && !(old->module->flags & 2))
                        assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\mod.c", 0x3c9);
                    if (sym->module == old->module || !ModManagedGlobalDefIsNativeOnly(sym)
                        || !ModManagedGlobalRefLinkWithNativeOnlyGlobalDef(old))
                        return entry->symbol = ModReplaceL2Ssr(old, sym, 1);
                } else if (!(sym->flags & SYM_COMDAT) || !(old->flags & SYM_COMDAT)
                           || !(sym->field_5c & 0x880) || !(old->field_5c & 0x880)) {
                    continue;
                }
            } else if (ScopeOf(sym) == 4) {
                if (IsManaged(old) && !Bit10Of(sym))
                    old = get_import_helper(old, 0);
                if (ScopeOf(old) == 4 && ModKeepNewRef(sym, old))
                    return entry->symbol = ModReplaceL2Ssr(old, sym, 1);
            }
        } else if (kind == 1) {
            unsigned newSize = sym->size;
            unsigned oldSize = old->size;
            if (newSize && oldSize) {
                unsigned oldAlign = old->alignLog2;
                unsigned newAlign = sym->alignLog2;
                bool isString = IsStringClass(sym);
                isString |= IsStringClass(old);
                if (newAlign != oldAlign && !isString) {
                    tagMOD *oldModule = old->module;
                    tagMOD *newModule = sym->module;
                    warning(1, 0x2e6, und_namew(sym, 1), newModule->name, oldModule->name,
                            (unsigned)(1i64 << newAlign), (unsigned)(1i64 << oldAlign));
                }
                if (newSize != oldSize) {
                    if (((TypeOf(sym) == 6 && TypeOf(old) == TypeOf(sym)) || !TypeOf(sym) || !TypeOf(old))
                        && !(sym->flags & SYM_COMDAT) && !(old->flags & SYM_COMDAT)) {
                    } else if (oldSize < newSize && (sym->flags & SYM_VFTABLE) && !(old->flags & SYM_VFTABLE)
                               && newSize == oldSize + 8) {
                    } else if (oldSize > newSize && (old->flags & SYM_VFTABLE) && !(sym->flags & SYM_VFTABLE)
                               && oldSize == newSize + 8) {
                    } else if ((sym->flags & SYM_COMDAT) && (old->flags & SYM_COMDAT)) {
                        LtcgAddToDifferentSizeSymbolList(sym, old);
                    } else {
                        tagMOD *oldModule = old->module;
                        tagMOD *newModule = sym->module;
                        warning(1, 0x2e7, und_namew(sym, 1), newModule->name, oldModule->name, newSize, oldSize);
                    }
                }
                if (TypeOf(sym) && TypeOf(old)) {
                    if ((TypeOf(sym) != TypeOf(old) && !ModIsBuildtinVectorSymbol(sym, old))
                        || IsUnion(sym) != IsUnion(old) || IsAligned(sym) != IsAligned(old)
                        || IsArray(sym) != IsArray(old) || IsRestrict(sym) != IsRestrict(old)) {
                        if (!ModIsNativeAndManagedPointersToMembers(sym, old)
                            && !ModIsNativeAndManagedPointersToMembers(old, sym)) {
                            ModFormatSsrTypeInfo(newType, 128, sym);
                            ModFormatSsrTypeInfo(oldType, 128, old);
                            tagMOD *oldModule = old->module;
                            tagMOD *newModule = sym->module;
                            warning(1, 0x2e8, und_namew(sym, 1), newModule->name, oldModule->name, newType, oldType);
                        }
                    }
                }
            }
            if (ScopeOf(sym) == 1 || ScopeOf(sym) == 3) {
                int keep = ModKeepNewDef(sym, old);
                if (keep && old->segment)
                    SwapSegments(sym, old);
                if (ScopeOf(old) == 2 || (ScopeOf(old) == 3 && (ScopeOf(sym) == 1 || sym->size > old->size)) || keep)
                    return entry->symbol = ModReplaceL2Ssr(old, sym, 1);
                if ((!(sym->flags & SYM_COMDAT) || !(old->flags & SYM_COMDAT))
                    && ScopeOf(sym) == 1 && ScopeOf(old) == 1)
                    continue;
            } else if (ScopeOf(sym) == 2) {
                if (IsManaged(old) && !Bit10Of(sym))
                    old = get_import_helper(old, 0);
                if (ScopeOf(old) == 2 && ModKeepNewRef(sym, old))
                    return entry->symbol = ModReplaceL2Ssr(old, sym, 1);
            }
        } else if (kind == 9) {
            if (sym->storageClass == 7 || old->storageClass == 7 || sym->field_52 != old->field_52)
                continue;
        }

        SSSetKey(sym, old->key);
        ModMergeL2Ssr(old, sym);
        if (merge) {
            if (sym->module == old->module) {
                SetKey(sym, 0);
                SsrFree(sym);
            } else {
                unsigned bucket = sym->key & 0x1ff;
                sym->nextL2 = L2ReplacedSymtab.buckets[bucket];
                L2ReplacedSymtab.buckets[bucket] = sym;
            }
        }
        return old;
    }
    return 0;
}
