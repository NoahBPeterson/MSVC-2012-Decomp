// build: /GS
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
    unsigned : 8;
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
void __cdecl warning(int, unsigned, ...);
unsigned short *und_namew(tagSYMBOL *sym, int how);
int ModSymbolsNotCompatible(tagSYMBOL *a, tagSYMBOL *b);
int ModKeepNewDef(tagSYMBOL *candidate, tagSYMBOL *current);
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
static __forceinline char *NameOf(tagSYMBOL *sym) { char *name = sym->name; __assume(sym != 0); return name; }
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
FIELD_READ(AlignOf, alignLog2)

// A call of this stays a call in the loop.
int ModDontMergeSymbol(tagSYMBOL *sym);

static __forceinline int DontMerge(tagSYMBOL *s)
{
    char *name = *(char *volatile *)&s->name;       // read before the test, as the original does
    __assume(name != (char *)1);
    if (!name)
        return 1;
    switch (s->kind) {
    case 1:
        if (ScopeOf(s) == 4)
            return 1;
        if ((s->flags & 0x200000) && (s->flags & 0x1000000))
            return 1;
        break;
    case 3:
        return 1;
    case 4:
        if (ScopeOf(s) == 3)
            return 1;
        break;
    case 9:
        switch (s->subKind) {
        case 0: case 9: case 14: case 16: case 18: case 19: case 20:
        case 26: case 27: case 32:
            return 1;
        }
        if (((s->field_52 & 0xa00) && s->subKind == 4) || s->storageClass == 7)
            return 1;
    }
    return 0;
}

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

// @ 0x10121000 open 96% regalloc: with frame align on, sym in ebx, old in edi, entry in esi, hash in edi, counts entry=1000 fill, speed off and the unread arguments of ModFormatSsrTypeInfo and get_import_helper dropped, what is left is the first IsStringClass, which the original keeps in al (the second one is in memory; ours the other way round, and the operands in the other order give the names the other way round too), some registers (sym->name and old->name in strcmp) and the block order. Without forcing, frame align also stays (the frame size, 0x22c, matches)
tagSYMBOL *ModFindL2Ssr(tagSYMBOL *sym, unsigned long hash, int merge)
{
    unsigned short newType[128];
    unsigned short oldType[128];

    if (DontMerge(sym))
        return 0;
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
                unsigned newAlign = AlignOf(sym);
                unsigned oldAlign = AlignOf(old);
                bool isString = IsStringClass(sym) | IsStringClass(old);
                if (newAlign != oldAlign && !isString) {
                    tagMOD *oldModule = old->module;
                    tagMOD *newModule = sym->module;
                    // Locals of 8 bytes: they give the original's frame size.
                    __int64 newBytes = 1i64 << newAlign;
                    __int64 oldBytes = 1i64 << oldAlign;
                    warning(1, 0x2e6, und_namew(sym, 1), newModule->name, oldModule->name,
                            (unsigned)newBytes, (unsigned)oldBytes);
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
