// build: /GS
// interf.obj: the per-PAS points-at sets, mapping them onto tuples, and the
// function interference summary. Reconstructed from the code of 17.00.61030.

struct tagBV;
struct tagSYMBOL;
struct tagSYM;
struct tagSYMTAB;

enum tagMEMPOOL { Pool0 = 0, Pool1 = 1, Pool4 = 4 };

struct tagPAS {
    tagPAS *next;                       // 0x00
    tagSYM *sym;                        // 0x04
};

#pragma pack(push, 4)
// The sparse form of a bit vector: a sorted list of 64-bit words.
struct tagSBV {
    unsigned long firstBit;             // 0x00
    unsigned __int64 bits;              // 0x04
    tagSBV *next;                       // 0x0c
};
// Where the sparse iterator is: the word and the bits left in it.
struct tagSBVNEXTPOS {
    tagSBV *node;
    unsigned __int64 remaining;
};
#pragma pack(pop)

struct tagBV {
    void *head;                         // 0x00: dense words, or the tagSBV list
    int pool : 8;                       // 0x04
    unsigned bitCount : 24;
};

// An entry that carries a PAS index: the first field is the owner, the index
// sits at 0x04.
struct PasIndex {
    char pad_0[4];
    unsigned index;                     // 0x04
};

// A symbol set: one tagPAS-like node, with the alias chain at 0x0c.
struct SymSet {
    SymSet *next;                       // 0x00
    tagSYM *sym;                        // 0x04
    PasIndex *index;                    // 0x08
    tagSYM *aliases;                    // 0x0c
};

struct tagSYM {
    tagSYM *field_0;                    // 0x00
    tagSYMBOL *fe;                      // 0x04
    unsigned char kind;                 // 0x08
    unsigned char flags;                // 0x09
    unsigned char field_a;              // 0x0a
    unsigned char field_b;              // 0x0b
    union {
        tagSYM *owner;                  // 0x0c
        tagSYM *field_c;
        unsigned pasIndex;
    };
    tagSYM *next;                       // 0x10
    unsigned field_14;                  // 0x14
    tagSYM *field_18;                   // 0x18
    unsigned field_1c;                  // 0x1c
    unsigned field_20;                  // 0x20
    unsigned field_24;                  // 0x24
    unsigned field_28;                  // 0x28
    unsigned field_2c;                  // 0x2c
    unsigned field_30;                  // 0x30
    unsigned field_34;                  // 0x34
    SymSet *members;                    // 0x38
    union {
        unsigned long bit;              // 0x3c
        tagBV *bits;
    };
    char field_40[0x24];                // 0x40
};

struct tagSYMBOL {
    char pad_0[4];
    struct tagSYM *field_4;              // 0x04
    char pad_8[8];
    unsigned field_10;                  // 0x10
    char pad_14[0xc];
    unsigned char field_20;             // 0x20
    char pad_21[7];
    unsigned field_28;                  // 0x28
};

// A node of the sets being built: the tagSYM view of the first 0x40 bytes.
struct InterfNode {
    InterfNode *next;                   // 0x00
    tagPAS *pas;                        // 0x04
    tagPAS *pas2;                       // 0x08
    tagBV *bv;                          // 0x0c
    unsigned index;                     // 0x10
    unsigned index2;                    // 0x14
    tagSYM *sym;                        // 0x18
    unsigned flags;                     // 0x1c
    char pad_20[8];                     // 0x20
    unsigned counter;                   // 0x28
    char pad_2c[8];                     // 0x2c
    InterfNode *next34;                 // 0x34
    SymSet *members;                    // 0x38
    union {
        tagBV *bits;                    // 0x3c
        unsigned setIndex;
    };
};

// A PAS index whose set is replaced by another one.
struct Removal {
    Removal *next;                      // 0x00
    unsigned oldIndex;                  // 0x04
    unsigned newIndex;                  // 0x08
};

struct SymChunk {
    SymChunk *next;                     // 0x00
    tagSYM *end;                        // 0x04
    char pad_8[4];                      // 0x08
    tagSYM symbols[1];                  // 0x0c
};

struct SymTable {
    char pad_0[0x10];
    SymChunk *head;                     // 0x10
};

struct ThreadState {
    char pad_0[0x450];
    tagBV *bvFreeHead[47];              // 0x450: free sparse words, per pool
    tagBV *bvFreeTail[48];              // 0x50c: their tails
    tagBV *freeVectors;                 // 0x5cc
    char pad_5d0[0x858 - 0x5d0];
    tagSYM *symHash[1024];               // 0x858
    char pad_1858[0xdccc - 0x1858];
    void *func;                         // 0xdccc
    char pad_dcd0[0xebc4 - 0xdcd0];
    unsigned field_ebc4;                // 0xebc4
    char pad_ebc8[0xebe0 - 0xebc8];
    int field_ebe0;                     // 0xebe0
    char pad_ebe4[0xebf0 - 0xebe4];
    tagPAS **pasAt;                     // 0xebf0
    tagBV **sets;                       // 0xebf4
    tagBV *field_ebf8;                  // 0xebf8
    tagBV *field_ebfc;                  // 0xebfc
    tagBV *field_ec00;                  // 0xec00
    tagBV *modeTwo;                    // 0xec04
    tagBV *modeOne;                    // 0xec08
    char pad_ec0c[0xec14 - 0xec0c];
    tagBV *field_ec14;                  // 0xec14
    char pad_ec18[0xec1c - 0xec18];
    void *field_ec1c;                   // 0xec1c
    unsigned field_ec20;                // 0xec20
    Removal *removals;                  // 0xec24
    char pad_ec28[0xec2c - 0xec28];
    unsigned field_ec2c;                // 0xec2c
    tagSYM *first;                      // 0xec30
    tagSYM *second;                     // 0xec34
    tagSYM *third;                      // 0xec38
    unsigned field_ec3c;                // 0xec3c
    unsigned field_ec40;                // 0xec40
    InterfNode *field_ec44;             // 0xec44
    unsigned pasCount;                  // 0xec48
    char pad_ec4c[0xec58 - 0xec4c];
    InterfNode *field_ec58;             // 0xec58
    char pad_ec5c[0xec60 - 0xec5c];
    unsigned field_ec60;                // 0xec60
    char pad_ec64[0xec68 - 0xec64];
    unsigned field_ec68;                // 0xec68
    unsigned field_ec6c;                // 0xec6c
    char pad_ec70[0xec74 - 0xec70];
    unsigned field_ec74;                // 0xec74
    char pad_ec78[0xec84 - 0xec78];
    tagBV *field_ec84;                  // 0xec84
    char pad_ec88[0xec9c - 0xec88];
    unsigned field_ec9c;                // 0xec9c
    char pad_eca0[0xecd0 - 0xeca0];
    tagBV **field_ecd0;                 // 0xecd0
    int field_ecd4;                     // 0xecd4
    char pad_ecd8[0xecf0 - 0xecd8];
    tagBV *field_ecf0;                  // 0xecf0
    InterfNode *field_ecf4;             // 0xecf4
    tagBV *field_ecf8;                  // 0xecf8
    tagBV *field_ecfc;                  // 0xecfc
    char pad_ed00[0xf704 - 0xed00];
    tagSYMTAB *symtab;                  // 0xf704
    char pad_f708[0x11534 - 0xf708];
    SymTable *syms;                     // 0x11534
    char pad_11538[0x123f4 - 0x11538];
    int field_123f4;                    // 0x123f4
};

extern __declspec(thread) ThreadState tls_0;
extern const unsigned __int64 BIT_masks[];
extern const char g_10016800[];
extern const char g_1001696c[];
extern "C" __declspec(dllimport) int __cdecl sprintf_s(char *, unsigned, const char *, ...);

char *__fastcall getmem(unsigned pool, unsigned size);
tagBV *__fastcall FbvCreate(tagMEMPOOL pool, unsigned long size);
tagBV *__fastcall FbvCreateFrom(tagBV *bv);
void __fastcall FbvSetBit(tagBV *bv, unsigned long bit);
void __fastcall FbvOr(tagBV *dst, tagBV *src);
tagSBV *__fastcall SbvGetOrAddNode(tagBV *bv, unsigned long bit);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall SbvMinus(tagBV *a, tagBV *b);
unsigned long __fastcall SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
tagPAS *__fastcall AddToPas(tagPAS *list, tagSYM *sym, int pool);
tagPAS *__fastcall AddPasToPas(tagPAS *a, tagPAS *b, int);     // the last one is never read
tagPAS *__fastcall ItfGetPas(unsigned index);
void __fastcall ComputeSymPointsAtSets(tagSYM *sym, unsigned first, unsigned size, int clear);
void __fastcall ComputeAliasedSymPointsAtSets(tagSYM *sym, unsigned size, tagSYM *root);
void __fastcall ItfConstructAggregatePasSets(unsigned bits);
tagSYMBOL *__fastcall newnametabwithname(char *name, tagSYMTAB *tab, unsigned a3, long a4,
                                          unsigned short a5, tagMEMPOOL pool, int a7,
                                          unsigned long a8, unsigned char a9, int a10);
unsigned __fastcall SSSetPASIndex(tagSYMBOL *sym, unsigned index);
tagSYM *__fastcall SymMakeUserVar(tagSYMBOL *sym);
void __fastcall SymSetAddrTaken(tagSYM *sym);

// The back-end's record of a front-end symbol: a chain of the table at 0x858.
struct SymbolNode {
    SymbolNode *next;                   // 0x00
    tagSYMBOL *sym;                     // 0x04
    unsigned field_8;                   // 0x08
    unsigned pas;                       // 0x0c
};

static __forceinline SymbolNode *FindSymbolNode(tagSYMBOL *sym)
{
    SymbolNode *node = (SymbolNode *)tls_0.symHash[sym->field_28 & 0x3ff];
    while (node && node->sym != sym)
        node = node->next;
    return node;
}

static __forceinline unsigned GetPasIndex(tagSYMBOL *sym)
{
    SymbolNode *node = FindSymbolNode(sym);
    return node ? node->pas : 0;
}

// The original tests these fields in memory and reads them again for the call; the assumption
// keeps the two reads apart.
static __forceinline tagBV *BitsOf(tagSYM *sym)
{
    __assume(sym != 0);
    return sym->bits;
}

// Another of the kind: read as an instruction of its own and only then compared with zero.
static __forceinline int Flag_ebe0(ThreadState *state)
{
    __assume(state != 0);
    return state->field_ebe0;
}

static __forceinline tagPAS *NewPas(tagSYM *sym)
{
    if (sym->kind == 0xa || sym->kind == 0xb)
        return 0;
    tagPAS *pas = (tagPAS *)getmem(Pool0, sizeof(tagPAS));
    pas->next = 0;
    pas->sym = sym;
    return pas;
}

// The calls of FbvCreate, BvAllocPbv and FbvSetBit that the compiler opened up on the busy paths.
static __forceinline void InitDense(tagBV *bv, unsigned bits)
{
    bv->bitCount = bits;
    bv->head = getmem(Pool1, ((bits + 0x3f) >> 6) * 8);
    bv->pool = Pool1;
}

static __forceinline tagBV *AllocVector()
{
    tagBV *bv = tls_0.freeVectors;
    if (bv) {
        tls_0.freeVectors = (tagBV *)bv->head;
        bv->head = 0;
    } else {
        bv = (tagBV *)getmem(Pool1, sizeof(tagBV));
    }
    return bv;
}

static __forceinline void SetDenseBit(tagBV *bv, unsigned bit)
{
    ((unsigned __int64 *)bv->head)[bit >> 6] |= BIT_masks[bit & 0x3f];
}

static __forceinline void MarkAddrTaken(tagSYM *sym)
{
    if (sym->owner->next)
        SymSetAddrTaken(sym);
    else
        sym->flags |= 2;
}

// @ 0x1006fe90 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,29,30,71,72,80,81,90,91,92,31,32,33,34,35,36,37,38,39,49,50,51,52,53,54,40,41,42,68,69,44,45,46,47,48,58,59,55,56,143,144,145,146,147,27,28,126,93,94,73,74,75,76,77,78,79,95,96,97,98,99,100,101,102,103,104,105,106,107,108,109,110,111,112,113,114,115,120,63,64,65,66,67,149,162,151,121,122,123,124,125,60,61,158,128,129,130,131,135,136,137,138,139,140,141,142,156,157,160,127,57,43,62,132,148,116/70,159,133,134,161,152,153,154,155,117,118,119,82,83,84,85,86,87,88,89,150; lines docs/forced/1006fe90.txt
void __fastcall ComputePointsAtSets(unsigned count, unsigned unused, unsigned first, unsigned bits)
{
    ThreadState &T = tls_0;
    tagSBVNEXTPOS pos;
    tagBV *firstBits = 0, *v;
    T.pasAt = (tagPAS **)getmem(0, T.pasCount * sizeof(tagPAS *));
    T.sets = (tagBV **)getmem(0, T.pasCount * sizeof(tagBV *));
    T.sets[6] = FbvCreate(Pool1, bits);
    T.sets[1] = FbvCreate(Pool1, bits);
    T.pasAt[4] = 0;
    T.sets[4] = FbvCreate(Pool1, bits);
    T.pasAt[5] = 0;
    T.sets[5] = FbvCreate(Pool1, bits);
    if (T.field_ec6c)
        T.sets[T.field_ec6c] = FbvCreate(Pool1, bits);

    v = FbvCreate(Pool1, bits);
    for (SymSet *p = T.first->members; p; p = p->next)
        FbvSetBit(v, p->sym->bit);
    FbvSetBit(v, 0);
    T.first->bits = v;
    if (T.second->members) {
        v = FbvCreate(Pool1, bits);
        for (SymSet *p = T.second->members; p; p = p->next)
            FbvSetBit(v, p->sym->bit);
        T.sets[T.field_ec3c] = v;
        T.pasAt[T.field_ec3c] = (tagPAS *)T.second->members;
        T.second->bits = v;
    }

    if (T.first->members) {
        firstBits = FbvCreate(Pool1, bits);
        for (SymSet *p = T.first->members; p; p = p->next)
            FbvSetBit(firstBits, p->sym->bit);
        T.first->bits = firstBits;
    }

    if (T.third->members) {
        v = FbvCreateFrom(v);
        if (firstBits)
            FbvOr(v, firstBits);
        T.sets[T.field_ec40] = v;
        T.pasAt[T.field_ec40] = (tagPAS *)T.third->members;
        T.third->bits = v;
    }

    unsigned limit = count - 1;
    unsigned counter = 1;
    for (InterfNode *node = T.field_ec44; node; node = node->next34) {
        if (node->members) {
            v = FbvCreate(Pool1, bits);
            for (SymSet *p = node->members; p; p = p->next)
                FbvSetBit(v, p->sym->bit);
            node->counter = counter++;
            node->bits = v;
        }
        unsigned index = limit;
        do {
            tagSBV *word = SbvGetOrAddNode(T.field_ec84, index);
            word->bits |= BIT_masks[index & 0x3f];
            tagBV *nv = BvAllocPbv(Pool1);
            InitDense(nv, bits);
            T.sets[index] = nv;
            if (node->members) {
                T.pasAt[index] = AddToPas(0, (tagSYM *)node, 0);
                FbvOr(T.sets[index], v);
            }
            T.pasAt[index] = AddToPas(T.pasAt[index], T.first, 0);
            FbvOr(T.sets[index], T.first->bits);
            if (T.second->members && T.field_ec74) {
                T.pasAt[index] = AddToPas(T.pasAt[index], T.second, 0);
                FbvOr(T.sets[index], T.second->bits);
            }
        } while (limit - --index < 3);
        limit -= 3;
    }

    SbvSetBit(T.field_ec84, 6);
    SbvSetBit(T.field_ec84, 1);

    for (SymChunk *chunk = T.syms->head; chunk; chunk = chunk->next) {
        for (tagSYM *sym = chunk->symbols; sym < chunk->end; ++sym) {
            if (sym->kind == 0x10)
                continue;
            if (sym->owner == sym && (sym->kind == 4 || sym->kind == 7 || sym->kind == 5 || sym->kind == 8)) {
                unsigned index = GetPasIndex(sym->fe);
                T.pasAt[index] = NewPas(sym);
                if (!T.sets[index]) {
                    tagBV *nv = AllocVector();
                    InitDense(nv, bits);
                    T.sets[index] = nv;
                }
                SetDenseBit(T.sets[index], sym->bit);
            }
            if (sym->flags & 8) {
                ComputeSymPointsAtSets(sym, first, bits, 0);
                for (tagSYM *alias = sym->members->aliases; alias; alias = alias->next)
                    if (alias->members)
                        ComputeAliasedSymPointsAtSets(alias, bits, sym);
            } else if (sym->owner == sym && Flag_ebe0(&T) && sym->bits) {
                T.pasAt[1] = AddToPas(T.pasAt[1], sym, 0);
            }
        }
    }

    for (InterfNode *node = T.field_ec58; node; node = node->next34) {
        ComputeSymPointsAtSets((tagSYM *)node, first, bits, 1);
        if (node->setIndex) {
            unsigned index = node->members->index->index;
            for (tagPAS *p = T.pasAt[node->setIndex]; p; p = p->next)
                T.pasAt[index] = AddToPas(T.pasAt[index], p->sym, 0);
            FbvOr(T.sets[index], T.sets[node->setIndex]);
        }
    }

    if (T.field_ecf4) {
        for (InterfNode *node = T.field_ecf4; node; node = node->next) {
            if (node->index) {
                if (node->flags & 1)
                    node->pas = AddPasToPas(node->pas, T.pasAt[T.field_ec3c], 0);
                SbvSetBit(T.field_ec84, node->index);
                tagBV *nv = FbvCreate(Pool1, bits);
                T.sets[node->index] = nv;
                for (tagPAS *p = node->pas; p; p = p->next) {
                    FbvSetBit(nv, p->sym->bit);
                    if (p->sym->members)
                        for (tagSYM *alias = p->sym->members->aliases; alias; alias = alias->next)
                            FbvSetBit(nv, alias->bit);
                }
                if (node->sym->members) {
                    node->pas = AddToPas(node->pas, node->sym, 0);
                    if (node->sym->bits)
                        FbvOr(nv, node->sym->bits);
                }
                node->pas = AddToPas(node->pas, T.first, 0);
                node->pas = AddToPas(node->pas, T.second, 0);
                if (BitsOf(T.second))
                    FbvOr(nv, BitsOf(T.second));
                if (BitsOf(T.first))
                    FbvOr(nv, BitsOf(T.first));
                else
                    FbvOr(nv, T.sets[7]);
                if (node->bv) {
                    for (unsigned i = SbvNextEx(node->bv, &pos); i != -1; i = SbvNextEx(0, &pos)) {
                        node->pas = AddPasToPas(node->pas, ItfGetPas(i), 0);
                        FbvOr(nv, T.sets[i]);
                    }
                }
                T.pasAt[node->index] = node->pas;
            }
            if (node->index2) {
                SbvSetBit(T.field_ec84, node->index2);
                tagBV *nv = FbvCreate(Pool1, bits);
                T.sets[node->index2] = nv;
                for (tagPAS *p = node->pas2; p; p = p->next) {
                    unsigned char flags = p->sym->flags;
                    if (!(flags & 2)) {
                        if (p->sym->owner->next)
                            SymSetAddrTaken(p->sym);
                        else
                            p->sym->flags = flags | 2;
                        SbvSetBit(T.field_ec14, p->sym->owner->field_20);
                    }
                    FbvSetBit(nv, p->sym->bit);
                    if (p->sym->members)
                        for (tagSYM *alias = p->sym->members->aliases; alias; alias = alias->next)
                            FbvSetBit(nv, alias->bit);
                }
                if (node->sym->members) {
                    node->pas2 = AddToPas(node->pas2, node->sym, 0);
                    if (node->sym->bits)
                        FbvOr(nv, node->sym->bits);
                }
                node->pas2 = AddToPas(node->pas2, T.first, 0);
                node->pas2 = AddToPas(node->pas2, T.second, 0);
                if (T.second->bits)
                    FbvOr(nv, T.second->bits);
                if (T.first->bits)
                    FbvOr(nv, T.first->bits);
                else
                    FbvOr(nv, T.sets[7]);
                T.pasAt[node->index2] = node->pas2;
            }
        }
        T.field_ecf4 = 0;
    }

    while (T.removals) {
        unsigned index = T.removals->newIndex;
        T.sets[index] = FbvCreate(Pool1, bits);
        for (tagPAS *p = T.pasAt[T.removals->oldIndex]; p; p = p->next) {
            if (p->sym->kind != 0xe && p->sym->kind != 0xc) {
                T.pasAt[index] = AddToPas(T.pasAt[index], p->sym, 0);
                FbvSetBit(T.sets[index], p->sym->bit);
            }
        }
        T.removals = T.removals->next;
    }

    ItfConstructAggregatePasSets(bits);
    SbvMinus(T.field_ecf8, T.field_ec84);
    SbvMinus(T.field_ecf8, T.field_ec14);
    for (unsigned i = SbvNextEx(T.field_ecf8, &pos); i != -1; i = SbvNextEx(0, &pos)) {
        if (!T.pasAt[i]) {
            char *name = getmem(Pool4, 0x21);
            sprintf_s(name, 0x21, g_10016800, g_1001696c, i);
            tagSYMBOL *symbol = newnametabwithname(name, T.symtab, 2, 8, 1, Pool0, 4, 0, 0, 1);
            SSSetPASIndex(symbol, i);
            tagSYM *sym = SymMakeUserVar(symbol);
            MarkAddrTaken(sym);
            T.pasAt[i] = AddToPas(T.pasAt[i], sym, 0);
            sym->bits = T.sets[i];
            sym->members = (SymSet *)T.pasAt[i];
            SbvSetBit(T.field_ecfc, i);
        }
    }
}

// The instruction tuple, in the fields this function reads.
class Tuple {
public:
    void *vtable;                       // 0x00
    Tuple *next;                        // 0x04
    int opcode;                         // 0x08
    unsigned char kind;                 // 0x0c
    unsigned char flags;                // 0x0d
    unsigned char field_e;              // 0x0e
    unsigned char condition;            // 0x0f
    unsigned typeBits;                  // 0x10: TupleType
    int field_14;                       // 0x14
    Tuple *field_18;                    // 0x18
    unsigned field_1c;                  // 0x1c
    unsigned short line;                // 0x20
    unsigned short field_22;            // 0x22
    union { int field_24; tagSYM *sym; };          // 0x24
    union { int field_28; tagSYM *reg; };          // 0x28
    int field_2c;                       // 0x2c
    Tuple *field_30;                    // 0x30
    Tuple *src;                         // 0x34
    union { Tuple *dst; unsigned field_38; };      // 0x38
    union { int field_3c; tagSYM *sym3c; };        // 0x3c
    static void __fastcall RemoveSrc(Tuple *t, Tuple *src);
    static void __fastcall RemoveDst(Tuple *t, Tuple *dst);
};

extern tagSYMBOL *g_103e7a94;
extern tagSYMBOL *g_103e7a98;
extern "C" __declspec(dllimport) int __cdecl isdigit(int);
extern "C" void *__cdecl memcpy(void *, const void *, unsigned);
void __cdecl report_rangecheckfailure(void);

struct PasIndexMap {
    unsigned field_0[1];
    tagSYM *sym;                       // 0x04
};

struct SparseWord {
    unsigned firstBit;                 // 0x00
    unsigned __int64 bits;             // 0x04
    SparseWord *next;                  // 0x0c
};

// A tuple's extra leaf list lives at 0x30.
struct TupleExtra {
    char pad_0[0x30];
    Tuple *field_30;                   // 0x30
};

tagBV *__fastcall SbvAlloc(tagBV *bv);
void __fastcall SbvFree(tagBV *bv);
int __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
void __fastcall SbvOr(tagBV *a, tagBV *b);
void __fastcall SbvCopy(tagBV *a, tagBV *b);
unsigned __fastcall SSGetPASIndex(tagSYMBOL *sym);
tagSYM *__fastcall SSGetBESym(tagSYMBOL *sym);
unsigned char __fastcall get_kind(Tuple *t);
int __fastcall GetShapeAndOffset(tagSYM *sym, char *buf, unsigned *len, unsigned *offset, unsigned *shape);
tagBV *__fastcall ItfGetInitValues(tagSYMBOL *sym);
tagSYM *__fastcall SsrInitSymLookup(void *func, tagSYMBOL *parent, int id);
void __fastcall ProcessAsmReferencedBySym(tagSYM *sym);
enum { TUPLE_IS_INSTR = 1 };

// ---------------------------------------------------------------------------
// MapPointsAtSets: turn the per-PAS points-at sets into the symbol and set
// tables of the tuples of the function.

// A symbol entry of the per-PAS tables: one chain per PAS index.
struct PasSymEntry {
    PasSymEntry *next;                  // 0x00
    unsigned key;                       // 0x04
    unsigned offset;                    // 0x08
    tagSYM *name;                       // 0x0c
    unsigned value;                     // 0x10
    unsigned assign;                    // 0x14
};

// A set queued while the per-PAS sets are matched against each other.
struct SetQueueNode {
    SetQueueNode *next;                 // 0x00
    tagBV *set;                         // 0x04
    unsigned index;                     // 0x08
    unsigned field_c;                   // 0x0c
};

// An entry of the PAS table that grew past pasCount.
struct ExtPasEntry {
    unsigned field_0;                   // 0x00
    unsigned field_4;                   // 0x04
    unsigned field_8;                   // 0x08
    unsigned field_c;                   // 0x0c
};

static __forceinline void AddBit(tagBV *bv, unsigned bit)
{
    unsigned first = bit & 0xffffffc0;
    tagSBV *node = (tagSBV *)bv->head;
    tagSBV **link = (tagSBV **)&bv->head;
    while (node && node->firstBit < first) {
        link = &node->next;
        node = node->next;
    }
    if (!node || node->firstBit != first) {
        node = (tagSBV *)SbvAlloc(bv);
        node->firstBit = first;
        node->next = *link;
        *link = node;
    }
    node->bits |= BIT_masks[bit & 0x3f];
}

static __forceinline int HasBit(tagBV *bv, unsigned bit)
{
    unsigned first = bit & 0xffffffc0;
    tagSBV *node = (tagSBV *)bv->head;
    while (node && node->firstBit < first)
        node = node->next;
    if (!node || node->firstBit != first)
        return 0;
    return (node->bits & BIT_masks[bit & 0x3f]) != 0;
}

// Hand a sparse chain back to its pool's free list.
static __forceinline void FreeWordChain(ThreadState &T, tagBV *bv)
{
    unsigned pool = (unsigned)(signed char)bv->pool;
    tagSBV *head = (tagSBV *)bv->head;
    if (!T.bvFreeHead[pool])
        T.bvFreeHead[pool] = (tagBV *)head;
    else
        ((tagSBV *)T.bvFreeTail[pool])->next = head;
    tagSBV *tail = head;
    while (tail->next)
        tail = tail->next;
    T.bvFreeTail[pool] = (tagBV *)tail;
    bv->head = 0;
}

static int CompareName(const char *a, const char *b)
{
    char c;
    for (;;) {
        if ((c = a[0]) != b[0])
            break;
        if (!c)
            return 0;
        if ((c = a[1]) != b[1])
            break;
        a += 2;
        b += 2;
        if (c)
            continue;
        return 0;
    }
    return (unsigned char)a[0] < (unsigned char)b[0] ? -1 : 1;
}

// The words of two dense sets are the same.
static __forceinline int SameWords(tagBV *a, tagBV *b)
{
    unsigned count = (a->bitCount + 0x3f) >> 6;
    unsigned *wa = (unsigned *)a->head;
    unsigned *wb = (unsigned *)b->head;
    for (unsigned i = 0; i < count; i++, wa += 2, wb += 2)
        if (wa[0] != wb[0] || wa[1] != wb[1])
            return 0;
    return 1;
}

// @ 0x100541f0 open 81%
void __fastcall MapPointsAtSets(Tuple *t, unsigned count, unsigned firstIndirect)
{
    ThreadState &T = tls_0;

    PasSymEntry **symbols = (PasSymEntry **)getmem(8, count * 4);
    tagBV *seen = BvAllocPbv((tagMEMPOOL)9);
    seen->pool = 9;
    int overflow = 0;
    unsigned entryCount = 0;

    // Mark the symbols the tuples refer to as address taken, and build the
    // per-PAS symbol chains.
    for (Tuple *instr = t; instr; instr = instr->next) {
        if (!(instr->flags & TUPLE_IS_INSTR))
            continue;
        unsigned opcode = (unsigned)instr->opcode;
        int special = 0;
        if (opcode == 0x524) {
            special = 1;
        } else if (opcode == 0x525 || opcode == 0x583) {
            if (opcode == 0x525) {
                for (Tuple *leaf = instr->src; leaf; leaf = leaf->next) {
                    if (leaf->kind != 2)
                        continue;
                    tagSYM *sym = (tagSYM *)leaf->sym;
                    if (sym->field_18)
                        continue;
                    tagSYM *base = sym->field_c;
                    if (base->field_18)
                        continue;
                    tagSYMBOL *fe = base->fe;
                    if (!fe->field_4)
                        continue;
                    if (fe->field_10)
                        SymSetAddrTaken(base);
                    else
                        base->flags |= 2;
                }
            }
            unsigned m = (instr->field_30->typeBits >> 12) & 0x1f;
            special = (m == 6 || m == 7);
        }
        if (special) {
            tagSYM *sym = (tagSYM *)instr->field_30;
            if (sym->kind == 2 && sym->field_18 == 0 && (sym->kind != 3 || !(sym->field_b & 8))) {
                if (T.field_123f4 == 0) {
                    tagSYM *f = sym->field_c;
                    if (f->fe) {
                        if (f->fe->field_10)
                            SymSetAddrTaken(sym);
                        else
                            f->flags |= 2;
                    }
                }
            }
        }

        if (!overflow && entryCount >= 0x17b8 - T.pasCount)
            overflow = 1;

        for (unsigned side = 0; side < 2; side++) {
            for (Tuple *leaf = side ? instr->field_30 : instr->src; leaf; leaf = leaf->next) {
                if (leaf->kind != 6)
                    continue;
                tagSYM *sym = (tagSYM *)leaf;
                sym->field_24 = 0;
                sym->field_18 = 0;
                if (overflow)
                    continue;
                unsigned index = sym->field_28;
                int shapeOk;
                if (index < firstIndirect) {
                    shapeOk = 0;
                    if (index >= T.field_ec68) {
                        tagSYM *sub = (tagSYM *)sym->field_30;
                        if (((1u << (unsigned)sub->field_c) & 6) != 0 &&
                            ((tagSYM *)sub->field_24)->field_18 != 0 &&
                            ((tagSYM *)((tagSYM *)sub->field_24)->field_18)->field_24 != 0)
                            shapeOk = 1;
                    }
                } else {
                    shapeOk = (sym->field_1c & 0x200) == 0;
                }
                if (!shapeOk)
                    continue;

                char buf[0x200];
                unsigned len = 0, offset = 0, shape = 0;
                if (!GetShapeAndOffset((tagSYM *)sym->field_30, buf, &len, &offset, &shape))
                    continue;
                if (index < firstIndirect) {
                    if (len + 2 >= 0x1ff)
                        continue;
                    buf[len++] = 'V';
                    buf[len++] = (char)((tagSYM *)((tagSYM *)((tagSYM *)sym->field_30)->field_24)->field_18)->field_24;
                    shape++;
                }
                if (len >= 0x200)
                    report_rangecheckfailure();
                buf[len] = 0;

                int isPasName = 0;
                if (shape == 1 && buf[0] == 'S' && isdigit((unsigned char)buf[1])) {
                    unsigned p = 1;
                    while (isdigit((unsigned char)buf[p]))
                        p++;
                    if (buf[p] == 0)
                        isPasName = 1;
                }

                tagSYM *name = 0;
                unsigned value = 0;
                unsigned baseOffset = offset + leaf->field_38;
                unsigned typeBits = leaf->typeBits & 0xfff;

                if (isPasName) {
                    PasSymEntry **bucket = &symbols[index];
                    unsigned chain = 0;
                    PasSymEntry *found = 0;
                    for (PasSymEntry *e = *bucket; e; e = e->next, chain++)
                        if (e->name == name && e->offset == baseOffset && e->key == typeBits) {
                            found = e;
                            break;
                        }
                    if (chain >= 0x60)
                        continue;
                    if (found) {
                        leaf->field_18 = (Tuple *)found;
                    } else {
                        PasSymEntry *e = (PasSymEntry *)getmem(8, 0x18);
                        entryCount++;
                        e->name = name;
                        e->value = value;
                        e->offset = baseOffset;
                        e->key = typeBits;
                        e->next = *bucket;
                        *bucket = e;
                        leaf->field_18 = (Tuple *)e;
                    }
                    if (side == 0)
                        SbvSetBit(seen, index);
                } else {
                    PasSymEntry **bucket = &symbols[index];
                    PasSymEntry *e = *bucket;
                    unsigned maxValue = 0;
                    int haveName = 0;
                    if (!e) {
                        value = 0xffffffff;
                    } else {
                        for (;;) {
                            if (e->name) {
                                if (CompareName((const char *)e->name, buf) == 0) {
                                    name = e->name;
                                    value = e->value;
                                    haveName = name != 0;
                                    break;
                                }
                            }
                            if (e->value > maxValue)
                                maxValue = e->value;
                            e = e->next;
                            if (!e) {
                                value = maxValue;
                                break;
                            }
                        }
                    }
                    if (!haveName) {
                        unsigned n = 0;
                        while (buf[n])
                            n++;
                        n++;
                        name = (tagSYM *)getmem(8, n);
                        memcpy(name, buf, n);
                        value++;
                        e = 0;
                    }
                    if (e) {
                        // The entry named like the buffer still needs its
                        // offset and type checked.
                        PasSymEntry *found = 0;
                        for (PasSymEntry *q = *bucket; q; q = q->next)
                            if (q->name == name && q->offset == baseOffset && q->key == typeBits) {
                                found = q;
                                break;
                            }
                        if (found)
                            leaf->field_18 = (Tuple *)found;
                        else {
                            PasSymEntry *q = (PasSymEntry *)getmem(8, 0x18);
                            entryCount++;
                            q->name = name;
                            q->value = value;
                            q->offset = baseOffset;
                            q->key = typeBits;
                            q->next = *bucket;
                            *bucket = q;
                            leaf->field_18 = (Tuple *)q;
                        }
                    } else {
                        PasSymEntry *q = (PasSymEntry *)getmem(8, 0x18);
                        entryCount++;
                        q->name = name;
                        q->value = value;
                        q->offset = baseOffset;
                        q->key = typeBits;
                        q->next = *bucket;
                        *bucket = q;
                        leaf->field_18 = (Tuple *)q;
                    }
                    if (side == 0)
                        SbvSetBit(seen, index);
                }
            }
        }
    }

    // Hand out the PAS indices of the symbols of the sets, and match the sets.
    unsigned *remap = (unsigned *)getmem(8, count * 4);
    unsigned assignBase = count;
    unsigned assignNext = 0;
    SetQueueNode *queue = 0;
    for (unsigned i = 7; i < count; i++) {
        if (!T.sets[i])
            continue;
        if (i != T.field_ec40) {
            tagSYM *s = (tagSYM *)symbols[i];
            if (s) {
                if (HasBit(seen, i)) {
                    for (; s; s = s->next)
                        s->field_14 = assignBase + assignNext++;
                } else {
                    symbols[i] = 0;
                }
            }
        }
        if (i >= firstIndirect && i >= T.field_ec68)
            continue;
        tagBV *set = T.sets[i];
        int inOne = HasBit(T.modeOne, i);
        int inTwo = HasBit(T.modeTwo, i);
        int done = 0;
        for (SetQueueNode *q = queue; q && !done; q = q->next) {
            unsigned j = q->index;
            if (inOne != HasBit(T.modeOne, j))
                continue;
            if (inTwo != HasBit(T.modeTwo, j))
                continue;
            if (HasBit(T.field_ecf0, j))
                continue;
            if (set->bitCount != q->set->bitCount)
                continue;
            if (!SameWords(set, q->set))
                continue;
            if (q->field_c)
                continue;
            if (HasBit(T.field_ecf0, i))
                break;
            if (j == T.field_ec40)
                { done = 1; break; }
            remap[i] = j;
            for (int k = 0; k < T.field_ecd4; k++)
                if (HasBit(T.field_ecd0[k], i))
                    SbvSetBit(T.field_ecd0[k], j);
            T.pasAt[i] = 0;
            T.sets[i] = 0;
            done = 1;
        }
        if (done)
            continue;
        SetQueueNode *node = (SetQueueNode *)getmem(8, 0x10);
        node->set = set;
        node->index = i;
        node->field_c = 0;
        node->next = queue;
        queue = node;
    }

    SbvFree(seen);

    T.field_ebc4 = T.pasCount - 1 + assignNext;
    if (assignNext) {
        unsigned cap = assignNext + (assignNext >> 2);
        T.field_ec20 = cap;
        T.field_ec1c = getmem(0, cap << 4);
        unsigned idx = T.field_ec68;
        unsigned base = T.field_ec2c;
        unsigned out = 0;
        PasSymEntry **slot = &symbols[idx];
        for (; idx < count; idx++, slot++) {
            PasSymEntry *e = *slot;
            if (!e)
                continue;
            base++;
            unsigned maxValue = 0;
            for (PasSymEntry *p = e; p; p = p->next) {
                unsigned v = remap[idx] ? remap[idx] : idx;
                *(unsigned *)((char *)T.field_ec1c + out) = v;
                *(unsigned *)((char *)T.field_ec1c + out + 4) = p->value + base;
                out += 0x10;
                *(unsigned *)((char *)T.field_ec1c + out - 4) = p->offset;
                *(unsigned *)((char *)T.field_ec1c + out - 8) = p->key;
                if (p->value > maxValue)
                    maxValue = p->value;
            }
            base += maxValue;
        }
    } else {
        T.field_ec20 = 10;
        T.field_ec1c = getmem(0, T.field_ec20 << 4);
    }
    T.field_ec9c = T.field_ec2c;

    tagBV *bv14 = BvAllocPbv((tagMEMPOOL)8);
    bv14->pool = 8;
    SbvSetBit(T.field_ec00, SSGetPASIndex(g_103e7a94));
    SbvSetBit(T.field_ec00, SSGetPASIndex(g_103e7a98));
    SbvSetBit(T.field_ebfc, SSGetPASIndex(g_103e7a94));
    SbvSetBit(T.field_ebfc, SSGetPASIndex(g_103e7a98));
    SbvSetBit(bv14, SSGetPASIndex(g_103e7a94));
    SbvSetBit(bv14, SSGetPASIndex(g_103e7a98));

    tagBV *bv18 = BvAllocPbv((tagMEMPOOL)9);
    bv18->pool = 9;
    tagBV *bv2c = BvAllocPbv((tagMEMPOOL)9);
    bv2c->pool = 9;

    for (Tuple *instr = t; instr; instr = instr->next) {
        if (!(instr->flags & TUPLE_IS_INSTR))
            continue;
        if (instr->opcode == 0x555) {
            ProcessAsmReferencedBySym((tagSYM *)instr->field_3c);
            continue;
        }
        instr->sym = 0;
        for (unsigned side = 0; side < 2; side++) {
            if (bv14->head)
                FreeWordChain(T, bv14);
            for (Tuple *leaf = side ? instr->field_30 : instr->src; leaf; leaf = leaf->next) {
                unsigned bit = 1u << leaf->kind;
                if (bit & 0xe) {
                    tagSYM *s2 = leaf->sym->field_c;
                    if (s2->kind == 7 || s2->kind == 8 || (s2->flags & 2)) {
                        tagSYM *be = SSGetBESym((tagSYMBOL *)s2->fe);
                        AddBit(T.field_ebfc, be ? (unsigned)be->field_c : 0);
                    }
                    if (s2->fe) {
                        if ((s2->fe->field_20 & 0x80) && (s2->field_b & 0x80)) {
                            tagSBVNEXTPOS pos;
                            tagBV *init = ItfGetInitValues((tagSYMBOL *)s2->fe);
                            SbvCopy(bv18, init);
                            SbvMinus(bv18, bv2c);
                            SbvOr(bv2c, bv18);
                            for (unsigned x = SbvNextEx(bv18, &pos); x != -1; x = SbvNextEx(0, &pos)) {
                                tagSYM *found = SsrInitSymLookup(T.func, (tagSYMBOL *)s2->fe, x);
                                tagSYM *be = SSGetBESym((tagSYMBOL *)found);
                                if (be) {
                                    unsigned pas = SSGetPASIndex((tagSYMBOL *)s2->fe);
                                    if (pas)
                                        SbvSetBit(T.field_ebfc, pas);
                                }
                            }
                        }
                    }
                } else if (leaf->kind == 6) {
                    unsigned index = (unsigned)leaf->reg;
                    if (symbols[index]) {
                        if (leaf->field_18)
                            index = ((PasSymEntry *)leaf->field_18)->assign;
                        else if (remap[index])
                            index = remap[index];
                    } else if (remap[index]) {
                        index = remap[index];
                    }
                    leaf->reg = (tagSYM *)index;
                    leaf->field_18 = 0;
                    if (index >= T.pasCount) {
                        unsigned value = *(unsigned *)((char *)T.field_ec1c + (index - T.pasCount) * 16);
                        tagSBV *node = (tagSBV *)SbvGetOrAddNode(T.field_ec00, value);
                        node->bits |= BIT_masks[value & 0x3f];
                    }
                    AddBit(T.field_ec00, index);
                } else if (leaf->kind == 0xb) {
                    unsigned index = (unsigned)leaf->sym;
                    if (remap[index]) {
                        index = remap[index];
                        leaf->sym = (tagSYM *)index;
                    }
                    if (get_kind(instr) != 0x12 && bv14->head) {
                        if (HasBit(bv14, index)) {
                            void (__fastcall *remove)(Tuple *, Tuple *) =
                                side ? Tuple::RemoveSrc : Tuple::RemoveDst;
                            remove(instr, leaf);
                        }
                    }
                    AddBit(bv14, index);
                    AddBit(T.field_ec00, index);
                }
            }
        }
    }
    SbvOr(T.field_ebf8, T.field_ebfc);
    SbvOr(T.field_ebf8, T.field_ec00);
    SbvFree(bv18);
    SbvFree(bv2c);
}
