// build: ltcg /GS /Oi
// The per-index points-at sets are cut down to what the function uses (interf.obj): equal sets are merged, the memory
// operands with a known shape get indices of their own, and the referenced and modified sets are collected.
#include <string.h>

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct tagSYM;
struct tagSYMBOL;
struct tagFUNC;
struct PasSymEntry;

enum { TUPLE_IS_INSTR = 1 };

// The layout of tuple.h, with the fields that this file needs.
class Tuple {
public:
    void *vtable;
    Tuple *next;                                // 0x04
    int opcode;                                 // 0x08
    unsigned char kind;                         // 0x0c
    unsigned char flags;                        // 0x0d
    unsigned char field_e, field_f;
    union {                                     // 0x10: the type; bits 12..16: the base type
        unsigned typeBits;
        struct { unsigned short size : 12; };
    };
    int field_14;
    PasSymEntry *entry;                         // 0x18
    unsigned field_1c;
    unsigned short line, field_22;
    union { tagSYM *sym; unsigned pasNumber; int field_24; unsigned char rangeBytes[2]; unsigned char mark; };   // 0x24
    unsigned pas;                               // 0x28
    Tuple *parameters;                          // 0x2c
    union { Tuple *src; Tuple *base; };         // 0x30
    Tuple *dst;                                 // 0x34
    long offset;                                // 0x38
    Tuple *inlineList;                          // 0x3c

    unsigned char get_kind();
    // The base, read again from the operand
    __forceinline Tuple *Base() const { __assume(this != 0); return base; }
    static void RemoveSrc(Tuple *t, Tuple *src);
    static void RemoveDst(Tuple *t, Tuple *dst);
    __forceinline unsigned BaseType() const { return (typeBits >> 12) & 0x1f; }
};

struct tagSYMBOL {
    char field_0[0x20];
    unsigned char flags;                        // 0x20
    char field_21[7];
    unsigned number;                            // 0x28
};
struct tagSYM {
    unsigned type;
    tagSYMBOL *symbol;
    unsigned char kind;                         // 0x08
    unsigned char flags;                        // 0x09
    unsigned char flags_a;
    unsigned char flags_b;
    tagSYM *root;                               // 0x0c
    tagSYM *next;                               // 0x10
    int field_14;
    Tuple *definition;                          // 0x18
};

enum tagMEMPOOL { SymPool = 8, SetPool = 9 };
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    unsigned __int64 bits;
    tagSBV *next;                               // 0x0c
};
struct tagSBVNEXTPOS {
    tagSBV *node;
    unsigned __int64 remaining;
};
#pragma pack(pop)
struct tagBV {
    union { tagSBV *head; unsigned __int64 *words; };
    int pool : 8;
    unsigned bitCount : 24;
};

// One place of a points-at index: shape, offset and size of the operands that use it.
struct PasSymEntry {
    PasSymEntry *next;
    unsigned size;                              // 0x04
    long offset;                                // 0x08
    char *name;                                 // 0x0c
    unsigned value;                             // 0x10
    unsigned index;                             // 0x14
};
// What an index behind pasCount stands for.
struct ExtendedPas {
    unsigned pas;
    unsigned name;
    unsigned size;
    long offset;
};
struct SetNode {
    SetNode *next;
    tagBV *set;
    unsigned pas;
    int field_c;
};
struct FeSymEntry {
    FeSymEntry *next;
    tagSYMBOL *symbol;
    tagSYM *sym;
    unsigned pas;                               // 0x0c
};

// The thread's state, from its offset 8 on.
struct ThreadState {
    char field_0[0x448];
    tagSBV *first[47];                          // 0x448
    tagSBV *last[47];                           // 0x504
    char field_5c0[0x290];
    FeSymEntry *symbolMap[1024];                // 0x850
    char field_1850[0xdcc4 - 0x1850];
    tagFUNC *func;                              // 0xdcc4
    char field_dcc8[0xebbc - 0xdcc8];
    unsigned lastPas;                           // 0xebbc
    char field_ebc0[0x28];
    void **pasLists;                            // 0xebe8
    tagBV **sets;                               // 0xebec
    tagBV *referenced;                          // 0xebf0
    tagBV *symbolPas;                           // 0xebf4
    tagBV *memoryPas;                           // 0xebf8
    tagBV *modeTwo;                             // 0xebfc
    tagBV *modeOne;                             // 0xec00
    char field_ec04[0x10];
    ExtendedPas *extended;                      // 0xec14
    unsigned extendedCount;                     // 0xec18
    char field_ec1c[8];
    unsigned names;                             // 0xec24
    char field_ec28[0x10];
    unsigned thirdPas;                          // 0xec38
    int field_ec3c;
    unsigned pasCount;                          // 0xec40
    char field_ec44[0x1c];
    unsigned firstTemp;                         // 0xec60
    char field_ec64[0x30];
    unsigned lastName;                          // 0xec94
    char field_ec98[0x30];
    tagBV **groups;                             // 0xecc8
    int groupCount;                             // 0xeccc
    char field_ecd0[0x18];
    tagBV *keep;                                // 0xece8
    char field_ecec[0x123ec - 0xecec];
    int field_123ec;                            // 0x123ec
};
struct ThreadBlock {
    char field_0[8];
    ThreadState state;
};
__declspec(thread) ThreadBlock tls_0;

// The thread's state, looked up anew: the __assume keeps this read of the thread block apart from the ones before it.
static __forceinline ThreadState *State()
{
    ThreadState *state = &tls_0.state;
    __assume(state != 0);
    return state;
}

extern const unsigned __int64 BIT_masks[];
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> g_103e7a94;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> g_103e7a98;
extern "C" __declspec(dllimport) int __cdecl isdigit(int);

char *getmem(unsigned pool, unsigned size);
tagBV *BvAllocPbv(tagMEMPOOL pool);
tagSBV *SbvAlloc(tagBV *bv);
void SbvMinus(tagBV *a, tagBV *b);
void SbvOr(tagBV *a, tagBV *b);
void SbvCopy(tagBV *a, tagBV *b);
void SbvFree(tagBV *bv);
unsigned long SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
int GetShapeAndOffset(Tuple *t, char *buf, unsigned *len, long *offset, int *shape);
tagBV *ItfGetInitValues(tagSYMBOL *symbol);
tagSYMBOL *SsrInitSymLookup(tagFUNC *func, tagSYMBOL *parent, int id);
void ProcessAsmReferencedBySym(Tuple *t);
void SymSetAddrTaken(tagSYM *sym);

// The out-of-line helpers have their bodies here because the original was linked with whole-program code generation:
// its calls keep the registers that the callee leaves alone.
__declspec(noinline) unsigned char Tuple::get_kind() { return kind; }

// The word of a sparse set that holds a bit, 0 without one. At numbers the places where the inline helpers are used:
// every copy has branch counts of its own.
template <int At> static __forceinline tagSBV *GetNode(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    for (tagSBV *node = bv->head; node; node = node->next)
        if (node->firstBit >= first) {
            if (node->firstBit == first)
                return node;
            break;
        }
    return 0;
}
// SbvTestBit, inlined
template <int At> static __forceinline int TestBit(tagBV *bv, unsigned long bit)
{
    tagSBV *node = GetNode<At>(bv, bit);
    return node && (node->bits & BIT_masks[bit & 63]) != 0;
}
__declspec(noinline) unsigned char SbvTestBit(tagBV *bv, unsigned long bit)
{
    tagSBV *node = GetNode<0>(bv, bit);
    if (!node)
        return 0;
    return (node->bits & BIT_masks[bit & 63]) != 0;
}
// The same word, put into the sorted list when it is missing
template <int At> static __forceinline tagSBV *GetOrAddNode(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    tagSBV **link = &bv->head;
    tagSBV *node = *link;
    while (node) {
        if (node->firstBit >= first) {
            if (node->firstBit == first)
                return node;
            break;
        }
        link = &node->next;
        node = *link;
    }
    node = SbvAlloc(bv);
    node->firstBit = first;
    node->next = *link;
    *link = node;
    return node;
}
__declspec(noinline) tagSBV *SbvGetOrAddNode(tagBV *bv, unsigned long bit) { return GetOrAddNode<0>(bv, bit); }
// SbvSetBit, inlined
template <int At> static __forceinline void SetBit(tagBV *bv, unsigned long bit)
{
    tagSBV *node = GetOrAddNode<At>(bv, bit);
    node->bits |= BIT_masks[bit & 63];
}
__declspec(noinline) void SbvSetBit(tagBV *bv, unsigned long bit)
{
    SetBit<0>(bv, bit);
}
// Hands the words of a set back to its pool.
static __forceinline void EmptySet(tagBV *bv)
{
    if (bv->head) {
        int pool = bv->pool;
        if (tls_0.state.first[pool])
            tls_0.state.last[pool]->next = bv->head;
        else
            tls_0.state.first[pool] = bv->head;
        for (tagSBV *node = bv->head; node; node = node->next) {
            if (!node->next) {
                tls_0.state.last[pool] = node;
                break;
            }
        }
        bv->head = 0;
    }
}

// The hash table from front end symbols to the back end's
static __forceinline FeSymEntry *FindEntry(tagSYMBOL *symbol)
{
    FeSymEntry *entry = tls_0.state.symbolMap[symbol->number & 0x3ff];
    while (entry && entry->symbol != symbol)
        entry = entry->next;
    return entry;
}
static __forceinline unsigned PasIndexOf(tagSYMBOL *symbol)
{
    FeSymEntry *entry = FindEntry(symbol);
    return entry ? entry->pas : 0;
}
__declspec(noinline) unsigned SSGetPASIndex(tagSYMBOL *symbol) { return PasIndexOf(symbol); }
__declspec(noinline) tagSYM *SSGetBESym(tagSYMBOL *symbol)
{
    FeSymEntry *entry = FindEntry(symbol);
    return entry ? entry->sym : 0;
}

// The address of a symbol and of everything that shares its storage is taken.
__declspec(noinline) void SymSetAddrTaken(tagSYM *sym)
{
    if (sym->flags & 2)
        return;
    for (tagSYM *s = sym->root; s; s = s->next)
        s->flags |= 2;
}
static __forceinline void MarkAddrTaken(tagSYM *sym)
{
    if (sym->root->next)
        SymSetAddrTaken(sym);
    else
        sym->flags |= 2;
}

// Which of some operand kinds does an operand have?
template <int At> static __forceinline int KindIn(const Tuple *t, int kinds)
{
    int mask = (1 << t->kind) & kinds;          // 0 leaves by a way of its own: without it the blocks differ
    if (!mask)
        return 0;
    return mask;
}

// The first byte of a symbol's defining tuple, 0 without one
static __forceinline unsigned char DefinitionByte(const tagSYM *sym)
{
    if (!sym->definition)
        return 0;
    return sym->definition->rangeBytes[0];
}

static __forceinline int IsShared(const tagSYM *sym)
{
    return sym->kind == 3 && !sym->definition && (sym->flags_b & 8);
}

// Do two dense sets hold the same bits?
static __forceinline bool SameSet(tagBV *a, tagBV *b)
{
    if (a->bitCount != b->bitCount)
        return false;
    unsigned __int64 *other = b->words;
    unsigned count = (a->bitCount + 63) >> 6;
    for (unsigned i = 0; i < count; ++i)
        if (a->words[i] != other[i])
            return false;
    _ReadWriteBarrier();                        // the caller reads its node again
    return true;
}

// @ 0x100541f0 forced 0,1,2,3,281,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,46,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,30,47,48,49,159,160,161,162,163,164,165,166,230,231,232,168,55,56,246,247,248,261,262,263,264,50,51,52,53,54,61,62,181,182,57,58,59,60,63,64,65,66,192,67,191~,68,69,70,71,72,73,169,170,74,75,76,77,78,194,79,193~,80,81,82,83,84,85,86,87,88,89,90,91,92,305,93,293,94,95,96,97,98,99,100,101,102,103,104,105,106,107,108,140,109,110,111,242,112,113,114,115,116,117,118,119,120,121,122,123,124,171,172,173,174,128,129,130,133,134,135,136,147,148,149,137,138,139,151,152,153,154,155,156,157,158,167,141,142,143,144,145,146,226,227,175,176,177,178,179,125,126,127,188,180,189,190,239,240,241~,131,132,150,186,187,183,184,228,229,185,233,249,250,251,252,253,254,255,256,257,258,259,294,295,296,297,312,298,195,273,274,275,283,284,285,286,196,197,198,277,278,244,245,199,200,201,202,203,204,205,206,207,208,209,210,211,212,213,214,306,307,302,303,269,270,271,272,234,235,236,237,215,216,217,218,219,220,221,222,223,224,225,243,265,266,308,309,289,290,291,292~,276,267,268,282,304~,299,238,260,314,300,301,310,313/287,288,279,280~,311; lines docs/forced/100541f0.txt
void MapPointsAtSets(Tuple *t, unsigned count, unsigned firstIndirect)
{
    char buf[0x200];
    unsigned len;
    long offset;
    int shape;
    unsigned entryCount = 0;
    PasSymEntry **symbols = (PasSymEntry **)getmem(8, count * 4);
    tagBV *modified = BvAllocPbv(SetPool);
    modified->pool = SetPool;
    int overflow = 0;

    // Collect the places: the operands of an index with the same shape, offset and size share an entry.
    for (Tuple *instr = t; instr; instr = instr->next) {
        if (!(instr->flags & TUPLE_IS_INSTR))
            continue;
        switch ((unsigned)instr->opcode) {         // the original compares unsigned
        case 0x525:
            for (Tuple *dst = instr->dst; dst; dst = dst->next)
                if (dst->kind == 2 && !dst->sym->definition && dst->sym->root->symbol)
                    MarkAddrTaken(dst->sym);
            // fall through
        case 0x583:
            if (instr->src->BaseType() != 6 && instr->src->BaseType() != 7)
                break;
            // fall through
        case 0x524: {
            Tuple *src = instr->src;
            if (src->kind == 2 && !src->sym->definition &&
                !IsShared(src->sym) &&
                !State()->field_123ec && src->sym->root->symbol)
                MarkAddrTaken(src->sym);
            break;
        }
        }
        if (!overflow && entryCount >= 0x17b8 - State()->pasCount)
            overflow = 1;

        for (unsigned side = 0; side < 2; side++) {
            for (Tuple *leaf = side ? instr->src : instr->dst; leaf; leaf = leaf->next) {
                if (leaf->kind != 6)
                    continue;
                leaf->field_24 = 0;
                leaf->entry = 0;
                if (overflow)
                    continue;
                unsigned pas = leaf->pas;
                if (pas < firstIndirect) {
                    if (pas < State()->firstTemp)
                        continue;
                    if (!KindIn<2>(leaf->base, 6) || !DefinitionByte(leaf->base->sym))
                        continue;
                } else if (leaf->field_1c & 0x200) {
                    continue;
                }

                len = 0;
                offset = 0;
                shape = 0;
                if (!GetShapeAndOffset(leaf->Base(), buf, &len, &offset, &shape))
                    continue;
                if (pas < firstIndirect) {
                    if (len + 2 >= 0x1ff)
                        continue;
                    buf[len++] = 'V';
                    buf[len++] = leaf->Base()->sym->definition->rangeBytes[0];
                    ++shape;
                }
                buf[len] = 0;

                // A shape "S<digits>" is a single symbol: its name is not needed.
                int isSymbol = 0;
                if (shape == 1 && buf[0] == 'S') {
                    const char *p = buf + 1;
                    while (isdigit((unsigned char)*p))
                        ++p;
                    if (!*p)
                        isSymbol = 1;
                }

                offset += leaf->offset;
                char *name = 0;
                unsigned size = leaf->size;
                unsigned value;
                PasSymEntry *entry, **bucket;
                if (isSymbol) {
                    value = 0;
                } else {
                    bucket = &symbols[pas];
                    entry = *bucket;
                    if (entry) {
                        value = 0;
                        do {
                            if (entry->name && strcmp(entry->name, buf) == 0) {
                                name = entry->name;
                                value = entry->value;
                                break;
                            }
                            if (entry->value > value)
                                value = entry->value;
                            entry = entry->next;
                        } while (entry);
                    } else {
                        value = -1;
                        entry = 0;
                    }
                }
                if (isSymbol || name) {
                    int length = 0;
                    bucket = &symbols[pas];
                    for (entry = *bucket; entry; entry = entry->next) {
                        if (entry->name == name && entry->offset == offset && entry->size == size) {
                            leaf->entry = entry;
                            break;
                        }
                        ++length;
                    }
                    if (length >= 0x60)
                        continue;
                } else {
                    unsigned n = strlen(buf) + 1;
                    name = getmem(8, n);
                    memcpy(name, buf, n);
                    ++value;
                }
                if (!entry) {
                    entry = (PasSymEntry *)getmem(8, sizeof(PasSymEntry));
                    ++entryCount;
                    entry->name = name;
                    entry->value = value;
                    entry->offset = offset;
                    entry->size = size;
                    entry->next = *bucket;
                    *bucket = entry;
                    leaf->entry = entry;
                }
                if (side == 0)
                    SbvSetBit(modified, pas);
            }
        }
    }

    // Give the places of the modified indices numbers behind the last index, and merge equal sets.
    SetNode *nodes = 0;
    unsigned added = 0;
    unsigned *remap = (unsigned *)getmem(8, count * 4);
    for (unsigned i = 7; i < count; ++i) {
        if (!tls_0.state.sets[i] || i == tls_0.state.thirdPas)
            continue;
        PasSymEntry *renamed = symbols[i];
        if (renamed) {
            if (SbvTestBit(modified, i)) {
                for (; renamed; renamed = renamed->next)
                    renamed->index = count + added++;
            } else {
                symbols[i] = 0;
            }
        }
        if (i < firstIndirect && i >= tls_0.state.firstTemp)
            continue;

        tagBV *set = tls_0.state.sets[i];
        int inOne = TestBit<1>(tls_0.state.modeOne, i);
        int inTwo = TestBit<2>(tls_0.state.modeTwo, i);
        bool merged = false;
        for (SetNode *node = nodes; node; node = node->next) {
            if (inOne == TestBit<3>(tls_0.state.modeOne, node->pas) && inTwo == TestBit<4>(tls_0.state.modeTwo, node->pas) &&
                !TestBit<5>(tls_0.state.keep, node->pas) && SameSet(set, node->set) && !node->field_c) {
                if (TestBit<6>(tls_0.state.keep, i))
                    break;
                merged = true;
                if (node->pas != tls_0.state.thirdPas) {
                    remap[i] = node->pas;
                    unsigned pas = node->pas;
                    for (int k = 0; k < tls_0.state.groupCount; ++k)
                        if (TestBit<7>(tls_0.state.groups[k], i))
                            SbvSetBit(State()->groups[k], pas);
                    tls_0.state.pasLists[i] = 0;
                    tls_0.state.sets[i] = 0;
                }
                break;
            }
        }
        if (!merged) {
            SetNode *fresh = (SetNode *)getmem(8, sizeof(SetNode));
            fresh->set = set;
            fresh->pas = i;
            fresh->field_c = 0;
            fresh->next = nodes;
            nodes = fresh;
        }
    }
    SbvFree(modified);

    // Describe the new indices.
    tls_0.state.lastPas = tls_0.state.pasCount - 1 + added;
    unsigned names;
    if (added) {
        tls_0.state.extendedCount = (added >> 2) + added;
        tls_0.state.extended = (ExtendedPas *)getmem(0, State()->extendedCount * sizeof(ExtendedPas));
        names = tls_0.state.names;
        unsigned n = 0;
        for (unsigned k = tls_0.state.firstTemp; k < count; ++k) {
            if (symbols[k]) {
                ++names;
                PasSymEntry *place = symbols[k];
                unsigned last = 0;
                do {
                    if (!remap[k])
                        tls_0.state.extended[n].pas = k;
                    else
                        tls_0.state.extended[n].pas = remap[k];
                    tls_0.state.extended[n].name = place->value + names;
                    tls_0.state.extended[n].offset = place->offset;
                    tls_0.state.extended[n].size = place->size;
                    ++n;
                    if (place->value > last)
                        last = place->value;
                    place = place->next;
                } while (place);
                names += last;
            }
        }
    } else {
        tls_0.state.extendedCount = 10;
        tls_0.state.extended = (ExtendedPas *)getmem(0, State()->extendedCount * sizeof(ExtendedPas));
        names = tls_0.state.names;
    }
    tls_0.state.lastName = names;

    tagBV *defined = BvAllocPbv(SymPool);
    defined->pool = SymPool;
    SbvSetBit(tls_0.state.memoryPas, SSGetPASIndex(g_103e7a94.value));
    SbvSetBit(tls_0.state.memoryPas, SSGetPASIndex(g_103e7a98.value));
    SbvSetBit(tls_0.state.symbolPas, SSGetPASIndex(g_103e7a94.value));
    SbvSetBit(tls_0.state.symbolPas, SSGetPASIndex(g_103e7a98.value));
    SbvSetBit(defined, SSGetPASIndex(g_103e7a94.value));
    SbvSetBit(defined, SSGetPASIndex(g_103e7a98.value));
    tagBV *values = BvAllocPbv(SetPool);
    values->pool = SetPool;
    tagBV *seen = BvAllocPbv(SetPool);
    seen->pool = SetPool;

    // Rename the operands and collect what the function touches.
    for (; t; t = t->next) {
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        t->mark = 0;
        if (t->opcode == 0x555)
            ProcessAsmReferencedBySym(t->inlineList);
        for (unsigned part = 0; part < 2; part++) {
            Tuple *operand = part ? t->src : t->dst;
            EmptySet(defined);
            Tuple *next;
            for (; operand; operand = next) {
                next = operand->next;
                if (KindIn<1>(operand, 0xe)) {
                    tagSYM *root = operand->sym->root;
                    if (root->kind == 7 || root->kind == 8 || (root->flags & 2))
                        SetBit<1>(tls_0.state.symbolPas, PasIndexOf(root->symbol));
                    if (root->symbol && (root->symbol->flags & 0x80) && (root->flags_b & 0x80)) {
                        tagSBVNEXTPOS pos;
                        SbvCopy(values, ItfGetInitValues(root->symbol));
                        SbvMinus(values, seen);
                        SbvOr(seen, values);
                        for (int id = SbvNextEx(values, &pos); id != -1; id = SbvNextEx(0, &pos)) {
                            tagSYMBOL *symbol = SsrInitSymLookup(tls_0.state.func, root->symbol, id);
                            if (SSGetBESym(symbol)) {
                                unsigned index = SSGetPASIndex(symbol);
                                if (index)
                                    SbvSetBit(tls_0.state.symbolPas, index);
                            }
                        }
                    }
                } else if (operand->kind == 6) {
                    // An operand with a known place gets the index of that place, every other one that of its merged set.
                    if (symbols[operand->pas]) {
                        if (operand->entry)
                            operand->pas = operand->entry->index;
                        else if (remap[operand->pas])
                            operand->pas = remap[operand->pas];
                    } else if (remap[operand->pas])
                        operand->pas = remap[operand->pas];
                    unsigned index = operand->pas;
                    operand->entry = 0;
                    if (index >= tls_0.state.pasCount) {
                        unsigned real = tls_0.state.extended[index - State()->pasCount].pas;
                        tagSBV *node = SbvGetOrAddNode(tls_0.state.memoryPas, real);
                        node->bits |= BIT_masks[real & 63];
                    }
                    SetBit<2>(tls_0.state.memoryPas, index);
                } else if (operand->kind == 0xb) {
                    unsigned index = operand->pasNumber;
                    if (remap[index]) {
                        index = remap[index];
                        operand->pasNumber = index;
                    }
                    if (t->get_kind() != 0x12 && TestBit<8>(defined, index)) {
                        void (*remove)(Tuple *, Tuple *) = Tuple::RemoveDst;
                        if (part != 0)
                            remove = Tuple::RemoveSrc;
                        remove(t, operand);
                    } else {
                        SetBit<3>(defined, index);
                        SetBit<4>(tls_0.state.memoryPas, index);
                    }
                }
            }
        }
    }
    SbvOr(tls_0.state.referenced, tls_0.state.symbolPas);
    SbvOr(tls_0.state.referenced, tls_0.state.memoryPas);
    SbvFree(values);
    SbvFree(seen);
}
