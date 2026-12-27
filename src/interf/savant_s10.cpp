// interf.obj: the PAS map table and the symbol alias info built from it.
// The thread state, the map table entry and the bit vectors are declared here
// the way the surrounding interf sources do (src/interf/pasinterf.cpp, buildpaslists.cpp).
#include "tuple.h"
#include "accessors.h"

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
struct SymTable {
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

// The parts of the interface thread state these functions touch, at their
// offsets in the thread's block.
struct InterferenceState {
    char pad_0[0x6ec];
    int field_6ec;              // 0x6ec
    char pad_6f0[0x858 - 0x6f0];
    AliasNode *aliasTable[0x400];  // 0x858: front-end symbols to their PAS info
    char pad_1858[0xdcf4 - 0x1858];
    int field_dcf4;             // 0xdcf4
    char pad_dcf8[8];
    int field_dd00;             // 0xdd00
    char pad_dd04[0x20];
    tagSYM *current;            // 0xdd24
    char pad_dd28[0xebc4 - 0xdd28];
    unsigned pasTotal;          // 0xebc4: highest PAS index allocated
    tagBV **sets;               // 0xebc8: one bit vector per PAS index
    char pad_ebcc[4];
    unsigned setsCapacity;      // 0xebd0
    char pad_ebd4[0x10];
    int field_ebe4;             // 0xebe4
    void *field_ebe8;           // 0xebe8: list of symbols with a PAS entry
    int field_ebec;             // 0xebec
    char pad_ebf0[8];
    tagBV *field_ebf8;          // 0xebf8
    tagBV *field_ebfc;          // 0xebfc
    tagBV *field_ec00;          // 0xec00
    tagBV *modeTwo;             // 0xec04
    tagBV *modeOne;             // 0xec08
    char pad_ec0c[4];
    tagBV *field_ec10;          // 0xec10
    tagBV *field_ec14;          // 0xec14
    char pad_ec18[4];
    PasField *fields;           // 0xec1c: the map table
    unsigned fieldsCapacity;    // 0xec20
    char pad_ec24[0xc];
    tagSYM *field_ec30;         // 0xec30
    tagSYM *field_ec34;         // 0xec34
    tagSYM *field_ec38;         // 0xec38
    char pad_ec3c[8];
    tagSYM *field_ec44;         // 0xec44
    unsigned pasCount;          // 0xec48: first PAS index held in the map table
    char pad_ec4c[4];
    unsigned symCount;          // 0xec50
    unsigned field_ec54;        // 0xec54
    char pad_ec58[0x18];
    int mergeAliases;           // 0xec70
    char pad_ec74[0x18];
    tagBV *field_ec8c;          // 0xec8c
    char pad_ec90[0x48];
    int field_ecd8;             // 0xecd8
    tagBV *field_ecdc;          // 0xecdc
    char pad_ece0[4];
    int field_ece4;             // 0xece4
    char pad_ece8[4];
    AliasList *aliases;         // 0xecec
    char pad_ecf0[0x108c0 - 0xecf0];
    int field_108c0;            // 0x108c0
    char pad_108c4[0x11534 - 0x108c4];
    SymTable *syms;             // 0x11534
};
extern __declspec(thread) InterferenceState tls_0;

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

CHECKED_READ(pasTotal)
CHECKED_READ(pasCount)
CHECKED_READ(fieldsCapacity)
CHECKED_READ(setsCapacity)
CHECKED_READ(fields)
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
        int i = Read_pasTotal(&tls_0) - Read_pasCount(&tls_0);
        if (i >= 0) {
            do {
                if (Read_fields(&tls_0)[i].object == obj && Read_fields(&tls_0)[i].offset == off && Read_fields(&tls_0)[i].size == size)
                    return tls_0.pasCount + i;
            } while (--i >= 0);
        }
    }

    if (Read_pasTotal(&tls_0) - Read_pasCount(&tls_0) + 1 == Read_fieldsCapacity(&tls_0)) {
        unsigned grow = (Read_fieldsCapacity(&tls_0) >> 2) + 1;
        PasField *grown = (PasField *)getmem(PERMANENT, (Read_fieldsCapacity(&tls_0) + grow) * sizeof(PasField));
        memcpy(grown, tls_0.fields, Read_fieldsCapacity(&tls_0) * sizeof(PasField));
        tls_0.fields = grown;
        tls_0.fieldsCapacity += grow;
    }

    ++tls_0.pasTotal;
    unsigned slot = Read_pasTotal(&tls_0) - Read_pasCount(&tls_0);
    unsigned pas = Read_pasTotal(&tls_0);
    tls_0.fields[slot].base = base;
    tls_0.fields[slot].object = obj;
    tls_0.fields[slot].offset = off;
    tls_0.fields[slot].size = size;

    if (pas == Read_setsCapacity(&tls_0)) {
        unsigned grow = (Read_setsCapacity(&tls_0) >> 2) + 1;
        tagBV **grown = (tagBV **)getmem(PERMANENT, (Read_setsCapacity(&tls_0) + grow) * sizeof(tagBV *));
        memcpy(grown, tls_0.sets, Read_setsCapacity(&tls_0) * sizeof(tagBV *));
        tls_0.sets = grown;
        tls_0.setsCapacity += grow;
    }

    tagBV *set = NewVector(TEMP);
    tagSBVNEXTPOS pos;
    int i = Read_pasTotal(&tls_0) - Read_pasCount(&tls_0);
    if (oldObj != 0) {
        for (; i >= 0; --i) {
            if (tls_0.fields[i].object == oldObj)
                SbvSetBit(set, tls_0.pasCount + i);
        }
        if (setOf(tls_0.sets, index)) {
            for (unsigned bit = SbvNextEx(setOf(tls_0.sets, index), &pos); bit != ~0u;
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
            if (tls_0.fields[i].object == obj && ItfPasInterf(pas, tls_0.pasCount + i))
                SbvSetBit(set, tls_0.pasCount + i);
        }
        if (setOf(tls_0.sets, index)) {
            for (unsigned bit = SbvNextEx(setOf(tls_0.sets, index), &pos); bit != ~0u;
                 bit = SbvNextEx(0, &pos)) {
                if (bit < Read_pasCount(&tls_0) || tls_0.fields[bit - Read_pasCount(&tls_0)].object != obj)
{
                    tagSBV *node = SbvGetOrAddNode(set, bit);
                    node->bits |= BIT_masks[bit & 63];
                    }
            }
        }
    }

    if (set->head) {
        for (unsigned bit = SbvNextEx(set, &pos); bit != ~0u; bit = SbvNextEx(0, &pos)) {
            if (!tls_0.sets[bit]) {
                tagBV *bv = NewVector(PERMANENT);
                tls_0.sets[bit] = bv;
            }
            if (!tls_0.sets[pas]) {
                tagBV *bv = NewVector(PERMANENT);
                tls_0.sets[pas] = bv;
            }
            AddBit(tls_0.sets[bit], pas);
            AddBit(tls_0.sets[pas], bit);
        }
    }
    SbvFree(set);

    SbvSetBit(tls_0.field_ebf8, pas);
    if (SbvTestBit(tls_0.field_ebfc, index))
        SbvSetBit(tls_0.field_ebfc, pas);
    tagBV *aliased = tls_0.field_ec00;
    if (SbvTestBit(aliased, index))
        SbvSetBit(aliased, pas);
    return pas;
}

// The two calls below in their inlined form: the compiler opened them up on the busy path only.
static __forceinline void SetPasIndex(tagSYMBOL *fe, unsigned pas)
{
    AliasNode **link = &tls_0.aliasTable[fe->hash & 0x3ff];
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
    AliasNode *node = tls_0.aliasTable[fe->hash & 0x3ff];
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
    for (AliasList *p = tls_0.aliases; p; p = p->next) {
        if (p->sym == sym) {
            p->num = num;
            return;
        }
    }
    AliasList *added = (AliasList *)getmem(PERMANENT, sizeof(AliasList));
    added->sym = sym;
    added->num = num;
    added->next = tls_0.aliases;
    tls_0.aliases = added;
}

#pragma optimize("t", on)
// @ 0x1006f7d0 forced 0,1,2,3,4,10,11,12,13,14,35,36,37,68,6,7,8,9,15,17,18,48,20,38,51,52,21,22,23,24,55,56,57,58,59,66,67,25,60,61,26,27,28,29,30,31,45,63,80,81,46,64,65,47,32,33,5,97,98,99,100,101,106,107,108,109,114,40,41,69,70,87,88,71,72,73,89,90,95,77,78,79,91,92,84,85,86,49,50,16,82,83,62,103,93,94,102,34,96,39/74,75,76,19,42,53,54,43,44,104,105,111,112,113,110; lines docs/forced/1006f7d0.txt
unsigned __fastcall AllocateSymAliasInfoStructs(int mergeAliases)
{
    unsigned cachedPas = 0;
    unsigned cachedNum = 0;
    unsigned next = 1;
    InterferenceState *st = &tls_0;

    st->field_ec30 = (tagSYM *)getmem(PERMANENT, sizeof(tagSYM));
    st->field_ec30->kind = 0xc;
    st->field_ec34 = (tagSYM *)getmem(PERMANENT, sizeof(tagSYM));
    st->field_ec34->kind = 0xc;
    st->field_ec38 = (tagSYM *)getmem(PERMANENT, sizeof(tagSYM));
    st->field_ec38->kind = 0xc;
    st->field_ec44 = (tagSYM *)getmem(PERMANENT, sizeof(tagSYM));
    st->field_ec44->kind = 0xc;
    st->field_ec14 = NewVector(PERMANENT);
    SymMakeUserVar(g_103e7a94.value);
    SymMakeUserVar(g_103e7a98.value);
    st->symCount = 1;
    st->aliases = 0;
    tls_0.field_ecd8 = 0;
    tls_0.field_ecdc = NewVector(PERMANENT);
    tls_0.field_ece4 = 0;

    for (SymChunk *chunk = st->syms->head; chunk; chunk = chunk->next) {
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
                SbvSetBit(st->field_ec14, sym->field_20);
                if (sym->fe->field_4 != 0 || sym->kind == 4 || sym->kind == 5) {
                    unsigned pas = st->pasCount++;
                    SSSetPASIndex(sym->fe, pas);
                    unsigned num = st->symCount++;
                    ItfSetSymNum(sym, num);
                } else {
                    if (!cachedPas) {
                        cachedPas = st->pasCount++;
                        cachedNum = st->symCount++;
                    }
                    SSSetPASIndex(sym->fe, cachedPas);
                    ItfSetSymNum(sym, cachedNum);
                }
                st->field_ec38->list = AddToPas(st->field_ec38->list, sym, 0);
                if (sym->kind == 5) {
                    st->field_ec44->list = AddToPas(st->field_ec44->list, sym, 0);
                } else if (sym->kind == 7 || sym->kind == 8) {
                    if (sym->fe && (sym->fe->flags & 0x2000) == 0)
                        st->field_ec34->list = AddToPas(st->field_ec34->list, sym, 0);
                    else
                        st->field_ec30->list = AddToPas(st->field_ec30->list, sym, 0);
                }
                continue;
            }
            if (kind == 4 || kind == 5 || (kind == 3 && sym->field_18 == 0)) {
                _ReadWriteBarrier();        // the original tests kind and field_18 again
                if ((kind != 3 || sym->field_18 != 0) && sym->owner == sym) {
                    unsigned pas = st->pasCount++;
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
                        AddBit(st->field_ec8c, next);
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
                        st->field_ec34->list = AddToPas(st->field_ec34->list, sym, 0);
                        st->field_ec38->list = AddToPas(st->field_ec38->list, sym, 0);
                    } else {
                        st->field_ec30->list = AddToPas(st->field_ec30->list, sym, 0);
                        SbvSetBit(st->field_ec14, sym->field_20);
                        st->field_ec38->list = AddToPas(st->field_ec38->list, sym, 0);
                    }
                }
                if (sym->fe->field_4 != 0) {
                    unsigned pas = st->pasCount++;
                    SSSetPASIndex(sym->fe, pas);
                    unsigned num = st->symCount++;
                    ItfSetSymNum(sym, num);
                    if (sym->flags2 & 0x20)
                        SbvSetBit(st->modeOne, SSGetPASIndex(sym->fe));
                    else if ((sym->field_0 & 0x1f000) == 0x5000)
                        SbvSetBit(st->modeTwo, SSGetPASIndex(sym->fe));
                } else {
                    if (!cachedPas) {
                        cachedPas = st->pasCount++;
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
                    SbvSetBit(st->field_ec8c, next);
                ++next;
            }
        }
    }
    st->field_ec54 = st->symCount;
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
