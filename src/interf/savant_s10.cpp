// interf.obj: the PAS map table and the symbol alias info built from it.
// The thread state, the map table entry and the bit vectors are declared here
// the way the surrounding interf sources do (src/interf/pasinterf.cpp, buildpaslists.cpp).
#include "tuple.h"
#include "accessors.h"
#include "context.h"

typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
#pragma pack(pop)
struct tagBV {
    tagSBV *head;
    signed char pool;
};

struct PasField {           // one 16-byte entry of the PAS map table
    unsigned base;          // +0: the PAS index the entry resolves to
    unsigned object;        // +4: the object the entry belongs to
    unsigned size;          // +8
    unsigned offset;        // +0xc
};

#pragma pack(push, 4)
struct tagSBVNEXTPOS {
    tagSBV *node;
    BitWord remaining;
};
#pragma pack(pop)

enum tagMEMPOOL { PERMANENT = 0, INTERF = 8, TEMP = 9 };

struct tagSYM;
struct tagPAS {
    tagPAS *next;
    tagSYM *sym;
};

struct tagSYMBOL {
    tagSYMBOL *next;        // 0x0
    int field_4;            // 0x4 (tagSYMBOL's layout is in src/include/symtab.h)
    char pad_8[8];          // 0x8
    char field_10[0x10];    // 0x10
    unsigned flags;         // 0x20
    char pad_24[4];         // 0x24
    unsigned hash;          // 0x28
    char field_2c[8];       // 0x2c
    unsigned char field_34; // 0x34
    char field_35[6];       // 0x35
    unsigned flags_3b;      // 0x3b
    unsigned char field_3f; // 0x3f
    unsigned char flags_40; // 0x40
};

// A back-end symbol, 0x64 bytes (its layout is in src/interf/sympoints.cpp).
struct tagSYM {
    unsigned field_0;       // 0x0: bitset of the tuple kinds that use it
    tagSYMBOL *fe;          // 0x4: front-end symbol
    unsigned char kind;     // 0x8
    unsigned char flags;    // 0x9
    unsigned char field_a;  // 0xa
    unsigned char flags2;   // 0xb
    tagSYM *owner;          // 0xc
    tagSYM *next;           // 0x10
    char field_14[4];       // 0x14
    unsigned field_18;      // 0x18
    unsigned field_1c;      // 0x1c
    unsigned field_20;      // 0x20
    unsigned field_24;      // 0x24
    unsigned offset;        // 0x28
    char field_2c[0xc];     // 0x2c
    union { void *info; tagPAS *list; };   // 0x38
    union { unsigned bit; tagBV *bits; };  // 0x3c
    char field_40[0x18];    // 0x40
    void *field_58;         // 0x58
    char field_5c[8];       // 0x5c
};

struct SymChunk {
    SymChunk *next;         // 0x0
    tagSYM *end;            // 0x4
    char pad_8[4];          // 0x8
    tagSYM symbols[1];      // 0xc
};
struct tagBESYMTAB {
    char pad_0[0x10];
    SymChunk *head;         // 0x10
};

struct AliasNode {          // entry of the front-end symbol map at thread offset 0x858
    AliasNode *next;        // 0x0
    tagSYMBOL *sym;         // 0x4
    unsigned field_8;       // 0x8
    unsigned pas;           // 0xc
    unsigned field_10;      // 0x10
    unsigned field_14;      // 0x14
};
struct AliasList {          // entry of the per-symbol alias list
    AliasList *next;        // 0x0
    tagSYM *sym;            // 0x4
    unsigned num;           // 0x8
};
struct AliasInfo {          // what a symbol's info pointer points to
    tagBV *bv;              // 0x0
    unsigned num;           // 0x4
    char pad_8[0xc];
};

template<class T, class V> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> g_103e7a98;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> g_103e7a94;

char *__fastcall getmem(unsigned pool, unsigned bytes);
extern "C" void *__cdecl memcpy(void *dst, const void *src, unsigned bytes);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
tagSBV *__fastcall SbvAlloc(tagBV *bv);
unsigned long __fastcall SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
void __fastcall SbvFree(tagBV *bv);
tagSBV *__fastcall SbvGetOrAddNode(tagBV *bv, unsigned long bit);
int __fastcall ItfPasInterf(unsigned a, unsigned b);
tagPAS *__fastcall AddToPas(tagPAS *list, tagSYM *sym, int pool);
unsigned __fastcall SSSetPASIndex(tagSYMBOL *sym, unsigned index);
unsigned __fastcall SSGetPASIndex(tagSYMBOL *sym);
void __fastcall ItfSetSymNum(tagSYM *sym, unsigned num);
tagSYM *__fastcall SymMakeUserVar(tagSYMBOL *sym);
int __fastcall IsUsedUnaliasedGlobal(tagSYMBOL *sym);
int __fastcall IsKnownRestrictUserVar(tagSYMBOL *sym);

static __forceinline tagBV *NewVector(tagMEMPOOL pool)
{
    tagBV *set = BvAllocPbv(pool);
    set->pool = (signed char)pool;
    return set;
}

// The word of `bit` in the sparse tree of `bv`, made when it is not there.
static __forceinline tagSBV *GetOrAddNode(tagBV *bv, unsigned bit)
{
    unsigned base = bit & ~63u;
    tagSBV **link = &bv->head;
    tagSBV *node = *link;
    while (node) {
        if (node->firstBit >= base) {
            if (node->firstBit == base)
                return node;
            break;
        }
        link = &node->next;
        node = *link;
    }
    node = SbvAlloc(bv);
    node->firstBit = base;
    node->next = *link;
    *link = node;
    return node;
}

static __forceinline void AddBit(tagBV *bv, unsigned bit)
{
    tagSBV *node = GetOrAddNode(bv, bit);
    node->bits |= BIT_masks[bit & 63];
}

CHECKED_READ(tls_ebc4)
CHECKED_READ(tls_ec48)
CHECKED_READ(fieldsCapacity)
CHECKED_READ(setsCapacity)
CHECKED_READ(pasMap)
CHECKED_READ(sets)

static __forceinline tagBV *setOf(tagBV **sets, unsigned index)
{
    __assume(sets != 0);
    return sets[index];
}

// @ 0x10055470 forced 0,63,64,67,68,72,73,1,2,3,4,5,6,7,10,11,23,24,25,46,47,26,27,28,12,13,29,30,32,33,34,35,48,69,70,71,21,22,9,8,36,38,39,49,50,41,42,40,43,44,14,15,17,20,18,19,37,45,51,52,53,55,56,57,59,60,61,62,58,54,16,65,66/31; frame align pad; speed off; reg _index$1 esi; reg t1381 edx; reg _aliased$1 ebx; reg s1593 eax; reg s1597 eax; reg s1569 edx; reg s1582 edx; reg t1352 edi; swap 349; swap 351; swap 353; swap 399; swap 412; counts entry=1000 L2#1=99/1 L12#1=99/1 L28#1=99/1 L39#1=9/1 fill; prio t1352 last
unsigned __fastcall ItfNewPASAux(unsigned obj, long off, unsigned size, unsigned base,
                                unsigned index, unsigned oldObj)
{
    if (oldObj == 0) {
        int i = Read_tls_ebc4(&tlsContext) - Read_tls_ec48(&tlsContext);
        if (i >= 0) {
            do {
                if (((PasField *)Read_pasMap(&tlsContext))[i].object == obj && ((PasField *)Read_pasMap(&tlsContext))[i].offset == off && ((PasField *)Read_pasMap(&tlsContext))[i].size == size)
                    return tlsContext.tls_ec48 + i;
            } while (--i >= 0);
        }
    }

    if (Read_tls_ebc4(&tlsContext) - Read_tls_ec48(&tlsContext) + 1 == Read_fieldsCapacity(&tlsContext)) {
        unsigned grow = (Read_fieldsCapacity(&tlsContext) >> 2) + 1;
        PasField *grown = (PasField *)getmem(PERMANENT, (Read_fieldsCapacity(&tlsContext) + grow) * sizeof(PasField));
        memcpy(grown, ((PasField *&)tlsContext.pasMap), Read_fieldsCapacity(&tlsContext) * sizeof(PasField));
        ((PasField *&)tlsContext.pasMap) = grown;
        tlsContext.fieldsCapacity += grow;
    }

    ++tlsContext.tls_ebc4;
    unsigned slot = Read_tls_ebc4(&tlsContext) - Read_tls_ec48(&tlsContext);
    unsigned pas = Read_tls_ebc4(&tlsContext);
    ((PasField *&)tlsContext.pasMap)[slot].base = base;
    ((PasField *&)tlsContext.pasMap)[slot].object = obj;
    ((PasField *&)tlsContext.pasMap)[slot].offset = off;
    ((PasField *&)tlsContext.pasMap)[slot].size = size;

    if (pas == Read_setsCapacity(&tlsContext)) {
        unsigned grow = (Read_setsCapacity(&tlsContext) >> 2) + 1;
        tagBV **grown = (tagBV **)getmem(PERMANENT, (Read_setsCapacity(&tlsContext) + grow) * sizeof(tagBV *));
        memcpy(grown, tlsContext.tls_ebc8, Read_setsCapacity(&tlsContext) * sizeof(tagBV *));
        tlsContext.tls_ebc8 = grown;
        tlsContext.setsCapacity += grow;
    }

    tagBV *set = NewVector(TEMP);
    tagSBVNEXTPOS pos;
    int i = Read_tls_ebc4(&tlsContext) - Read_tls_ec48(&tlsContext);
    if (oldObj != 0) {
        for (; i >= 0; --i) {
            if (((PasField *&)tlsContext.pasMap)[i].object == oldObj)
                SbvSetBit(set, tlsContext.tls_ec48 + i);
        }
        if (setOf(tlsContext.tls_ebc8, index)) {
            for (unsigned bit = SbvNextEx(setOf(tlsContext.tls_ebc8, index), &pos); bit != ~0u;
                 bit = SbvNextEx(0, &pos)) {
{
                tagSBV *node = SbvGetOrAddNode(set, bit);
                node->bits |= BIT_masks[bit & 63];
                }
            }
        }
        SbvSetBit(set, pas);
    } else {
        for (; i >= 0; --i) {
            if (((PasField *&)tlsContext.pasMap)[i].object == obj && ItfPasInterf(pas, tlsContext.tls_ec48 + i))
                SbvSetBit(set, tlsContext.tls_ec48 + i);
        }
        if (setOf(tlsContext.tls_ebc8, index)) {
            for (unsigned bit = SbvNextEx(setOf(tlsContext.tls_ebc8, index), &pos); bit != ~0u;
                 bit = SbvNextEx(0, &pos)) {
                if (bit < Read_tls_ec48(&tlsContext) || ((PasField *&)tlsContext.pasMap)[bit - Read_tls_ec48(&tlsContext)].object != obj)
{
                    tagSBV *node = SbvGetOrAddNode(set, bit);
                    node->bits |= BIT_masks[bit & 63];
                    }
            }
        }
    }

    if (set->head) {
        for (unsigned bit = SbvNextEx(set, &pos); bit != ~0u; bit = SbvNextEx(0, &pos)) {
            if (!tlsContext.tls_ebc8[bit]) {
                tagBV *bv = NewVector(PERMANENT);
                tlsContext.tls_ebc8[bit] = bv;
            }
            if (!tlsContext.tls_ebc8[pas]) {
                tagBV *bv = NewVector(PERMANENT);
                tlsContext.tls_ebc8[pas] = bv;
            }
            AddBit(tlsContext.tls_ebc8[bit], pas);
            AddBit(tlsContext.tls_ebc8[pas], bit);
        }
    }
    SbvFree(set);

    SbvSetBit(tlsContext.symSets, pas);
    if (SbvTestBit(tlsContext.tls_ebfc, index))
        SbvSetBit(tlsContext.tls_ebfc, pas);
    tagBV *aliased = tlsContext.activeSymSets;
    if (SbvTestBit(aliased, index))
        SbvSetBit(aliased, pas);
    return pas;
}

// The two calls below in their inlined form: the compiler opened them up on the busy path only.
static __forceinline void SetPasIndex(tagSYMBOL *fe, unsigned pas)
{
    AliasNode **link = &((AliasNode **)tlsContext.symbolMap)[fe->hash & 0x3ff];
    AliasNode *node = *link;
    while (node && node->sym != fe)
        node = node->next;
    if (!node) {
        node = (AliasNode *)getmem(PERMANENT, sizeof(AliasNode));
        node->sym = fe;
        node->next = *link;
        *link = node;
    }
    node->pas = pas;
}

static __forceinline AliasNode *FindNode(tagSYMBOL *fe)
{
    AliasNode *node = ((AliasNode **)tlsContext.symbolMap)[fe->hash & 0x3ff];
    while (node && node->sym != fe)
        node = node->next;
    return node;
}

static __forceinline unsigned GetPasIndex(tagSYMBOL *fe)
{
    AliasNode *node = FindNode(fe);
    return node ? node->pas : 0;
}

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
static __forceinline void SetSymNum(tagSYM *sym, unsigned num)
{
    sym->bit = num;
    for (AliasList *p = tlsContext.tls_ecec; p; p = p->next) {
        if (p->sym == sym) {
            p->num = num;
            return;
        }
    }
    AliasList *added = (AliasList *)getmem(PERMANENT, sizeof(AliasList));
    added->sym = sym;
    added->num = num;
    added->next = tlsContext.tls_ecec;
    tlsContext.tls_ecec = added;
}

#pragma optimize("t", on)
// @ 0x1006f7d0 forced 0,1,2,3,4,10,11,12,13,14,35,36,37,68,6,7,8,9,15,17,18,48,20,38,51,52,21,22,23,24,55,56,57,58,59,66,67,25,60,61,26,27,28,29,30,31,45,63,80,81,46,64,65,47,32,33,5,97,98,99,100,101,106,107,108,109,114,40,41,69,70,87,88,71,72,73,89,90,95,77,78,79,91,92,84,85,86,49,50,16,82,83,62,103,93,94,102,34,96,39/74,75,76,19,42,53,54,43,44,104,105,111,112,113,110; lines docs/forced/1006f7d0.txt
unsigned __fastcall AllocateSymAliasInfoStructs(int mergeAliases)
{
    unsigned cachedPas = 0;
    unsigned cachedNum = 0;
    unsigned next = 1;
    CContext *st = &tlsContext;

    st->tls_ec30 = (tagSYM *)getmem(PERMANENT, sizeof(tagSYM));
    st->tls_ec30->kind = 0xc;
    st->tls_ec34 = (tagSYM *)getmem(PERMANENT, sizeof(tagSYM));
    st->tls_ec34->kind = 0xc;
    st->aliasSym = (tagSYM *)getmem(PERMANENT, sizeof(tagSYM));
    st->aliasSym->kind = 0xc;
    st->scopeSyms = (tagSYM *)getmem(PERMANENT, sizeof(tagSYM));
    st->scopeSyms->kind = 0xc;
    st->liveOutside = NewVector(PERMANENT);
    SymMakeUserVar(g_103e7a94.value);
    SymMakeUserVar(g_103e7a98.value);
    st->symCount = 1;
    st->tls_ecec = 0;
    tlsContext.aggregates = 0;
    tlsContext.tls_ecdc = NewVector(PERMANENT);
    tlsContext.tls_ece4 = 0;

    for (SymChunk *chunk = st->symtab->head; chunk; chunk = chunk->next) {
        for (tagSYM *sym = chunk->symbols; sym < chunk->end; ++sym) {
            unsigned char kind = sym->kind;
            if (kind == 0x10)
                continue;
            unsigned char flags = sym->flags;
            sym->bit = 0;
            if (flags & 2) {
                sym->info = 0;
                if (sym->owner != sym || kind == 0xb)
                    continue;
                if (kind == 0xa)
                    continue;
                SbvSetBit(st->liveOutside, sym->field_20);
                if (sym->fe->field_4 != 0 || sym->kind == 4 || sym->kind == 5) {
                    unsigned pas = st->tls_ec48++;
                    SSSetPASIndex(sym->fe, pas);
                    unsigned num = st->symCount++;
                    ItfSetSymNum(sym, num);
                } else {
                    if (!cachedPas) {
                        cachedPas = st->tls_ec48++;
                        cachedNum = st->symCount++;
                    }
                    SSSetPASIndex(sym->fe, cachedPas);
                    ItfSetSymNum(sym, cachedNum);
                }
                st->aliasSym->list = AddToPas(st->aliasSym->list, sym, 0);
                if (sym->kind == 5) {
                    st->scopeSyms->list = AddToPas(st->scopeSyms->list, sym, 0);
                } else if (sym->kind == 7 || sym->kind == 8) {
                    if (sym->fe && (sym->fe->flags & 0x2000) == 0)
                        st->tls_ec34->list = AddToPas(st->tls_ec34->list, sym, 0);
                    else
                        st->tls_ec30->list = AddToPas(st->tls_ec30->list, sym, 0);
                }
                continue;
            }
            if (kind == 4 || kind == 5 || (kind == 3 && sym->field_18 == 0)) {
                _ReadWriteBarrier();        // the original tests kind and field_18 again
                if ((kind != 3 || sym->field_18 != 0) && sym->owner == sym) {
                    unsigned pas = st->tls_ec48++;
                    SetPasIndex(sym->fe, pas);
                    unsigned num = st->symCount++;
                    SetSymNum(sym, num);
                    if (sym->flags2 & 0x20)
                        AddBit(st->modeOne, GetPasIndex(sym->fe));
                    else if ((sym->field_0 & 0x1f000) == 0x5000)
                        SbvSetBit(st->modeTwo, SSGetPASIndex(sym->fe));
                }
                if (!mergeAliases) {
                    sym->flags |= 8;
                    sym->info = getmem(INTERF, sizeof(AliasInfo));
                    tagBV *bv = NewVector(TEMP);
                    ((AliasInfo *)sym->info)->bv = bv;
                    AddBit(((AliasInfo *)sym->info)->bv, next);
                    ((AliasInfo *)sym->info)->num = next;
                    if (sym->flags2 & 0x20)
                        AddBit(st->tls_ec8c, next);
                    ++next;
                } else {
                    sym->info = 0;
                }
                continue;
            }
            sym->info = 0;
            if (sym->owner != sym)
                continue;
            if (kind == 7 || kind == 8) {
                tagSYMBOL *fe = sym->fe;
                if ((flags & 4) == 0) {
                    if (fe && (fe->flags & 0x2000) == 0) {
                        st->tls_ec34->list = AddToPas(st->tls_ec34->list, sym, 0);
                        st->aliasSym->list = AddToPas(st->aliasSym->list, sym, 0);
                    } else {
                        st->tls_ec30->list = AddToPas(st->tls_ec30->list, sym, 0);
                        SbvSetBit(st->liveOutside, sym->field_20);
                        st->aliasSym->list = AddToPas(st->aliasSym->list, sym, 0);
                    }
                }
                if (sym->fe->field_4 != 0) {
                    unsigned pas = st->tls_ec48++;
                    SSSetPASIndex(sym->fe, pas);
                    unsigned num = st->symCount++;
                    ItfSetSymNum(sym, num);
                    if (sym->flags2 & 0x20)
                        SbvSetBit(st->modeOne, SSGetPASIndex(sym->fe));
                    else if ((sym->field_0 & 0x1f000) == 0x5000)
                        SbvSetBit(st->modeTwo, SSGetPASIndex(sym->fe));
                } else {
                    if (!cachedPas) {
                        cachedPas = st->tls_ec48++;
                        cachedNum = st->symCount++;
                    }
                    SSSetPASIndex(sym->fe, cachedPas);
                    ItfSetSymNum(sym, cachedNum);
                }
                if (mergeAliases)
                    continue;
                if (!IsUsedUnaliasedGlobal(fe) && !IsKnownRestrictUserVar(fe))
                    continue;
                sym->flags |= 8;
                sym->info = getmem(INTERF, sizeof(AliasInfo));
                tagBV *bv = NewVector(TEMP);
                ((AliasInfo *)sym->info)->bv = bv;
                SbvSetBit(((AliasInfo *)sym->info)->bv, next);
                ((AliasInfo *)sym->info)->num = next;
                if (sym->flags2 & 0x20)
                    SbvSetBit(st->tls_ec8c, next);
                ++next;
            }
        }
    }
    st->tls_ec54 = st->symCount;
    return next;
}
#pragma optimize("", on)

// ---- ComputeAddressTaken ----

struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *first;          // 0x1c
    Tuple *last;           // 0x20
};
struct tagFUNC {
    tagSYMBOL *sym;        // 0x0
    char pad_4[4];
    tagBLOCK **blocks;     // 0x8
    char pad_c[0xd8];
    unsigned flags;        // 0xe4
};

class ValidateNoWorkerWrite;
struct tagCALLGRAPHNODE;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg, FWvmSafe;
extern const unsigned long SymExtractOpcode[];

// A record reached through a tuple pointer, only partly known.
struct Record {
    void *field_0;           // 0x0
    char pad_4[0xc];
    void *field_10;          // 0x10
    char pad_14[8];
    union { void *field_1c; unsigned field_1cU; };  // 0x1c
    unsigned field_20;       // 0x20
    char pad_24[0xc];
    void *field_30;          // 0x30
    char pad_34[3];
    unsigned char field_37;  // 0x37
};

struct SymList {            // the list at thread offset 0xebe8
    SymList *next;          // 0x0
    tagSYM *field_4;        // 0x4
};

struct SymAddrInfo {        // what a symbol's field 0x58 points to
    char pad_0[4];
    tagSYMBOL *field_4;     // 0x4
    char pad_8[0x82];
    unsigned char field_8a; // 0x8a
};

int __fastcall FoundTooManyUsedUnaliasedGlobals(tagFUNC *, unsigned, unsigned);
int __fastcall IsReadDeterministic(tagSYMBOL *);
void __fastcall AddRestrictUserVar(tagSYM *);
int __fastcall WpaSymIsUserRestrict(tagSYM *);
int __fastcall WpaSymCanBeRestrict(tagSYM *);
int __fastcall SSGetIsWpaNoRestrict(tagSYMBOL *);
void __fastcall AddUsedUnaliasedGlobal(tagSYM *);
void __fastcall ProcessEhAliasing(Tuple *, tagSYM *, tagFUNC *, int, int, int);
void __fastcall ProcessAsmAliasing(Tuple *);
int __fastcall MscCorObjectAccessIntrin(unsigned);
void __fastcall ItfManagedStoreObjectFieldOffset(Tuple *);
void __fastcall set_ipIsNoThrow(char *);
void __fastcall FlagNakedAsmParams();
int __fastcall get_kind(Tuple *);
tagSYM *__fastcall get_sym(Tuple *);
void __fastcall sub_1015d690(Tuple *);
Tuple *__fastcall sub_10069360(Tuple *, Tuple *);
tagSYM *__fastcall SymMakeEquiv(tagSYM *, tagSYM *, unsigned, unsigned);
Tuple *__fastcall FindMemRef(Tuple *, Tuple **);
void __fastcall SetManagedInfoFromTuple(Tuple *);
