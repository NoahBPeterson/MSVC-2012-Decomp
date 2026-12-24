// build: ltcg
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
// Stack slot colors hold two sparse sets: the symbols that use the slot
// and all the symbols that interfere with any of those members.
struct tagSYMBOL {
    char field_0[0x18];
    int offset, size;
    unsigned flags;
    char field_24[0x1b];
    unsigned char storage;
    char field_40[0x28];
    int field_68;
};

struct tagSYM {
    unsigned type;
    tagSYMBOL *symbol;
    unsigned char kind, flags, flagsA, field_b;
    tagSYM *equiv, *nextEquiv;
    char field_14[0x10];
    int size;
    int field_28;
    int offset;
    unsigned char alignment;
    char field_31[3];
    tagSYM *next, *prev;
    int uses, index;
    char field_44[0x20];
};

struct tagFUNC {
    tagSYMBOL *symbol;
    char field_4[0x48];
    int maxAlignment;
    char field_50[0x18];
    int field_68;
    char field_6c[8];
    tagSYM *field_74, *field_78, *field_7c;
    char field_80[0x1c];
    unsigned char field_9c;
    char field_9d[0x47];
    unsigned char flagsE4;
    char field_e5[3];
    unsigned flags;
};

struct StackModule {
    char field_0[0x396];
    unsigned char flags;
};
struct StackSlot;
struct StackThread {
    char field_0[0x850];
    StackModule *module;
    char field_854[0xdccc - 0x854];
    tagFUNC *func;
    char field_dcd0[0x113f4 - 0xdcd0];
    tagSYM *symbols;
    char field_113f8[0x11500 - 0x113f8];
    StackSlot *slots;
    char field_11504[0x116b8 - 0x11504];
    int field_116b8;
};
__declspec(thread) StackThread tls_0;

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

enum tagMEMPOOL { StackPool = 9 };
tagBV *BvAllocPbv(tagMEMPOOL);
void SbvCopy(tagBV *, tagBV *);
void SbvOr(tagBV *, tagBV *);
void SbvSetBit(tagBV *, unsigned long);
tagSBV *SbvGetOrAddNode(tagBV *, unsigned long);
unsigned char SbvTestBit(tagBV *, unsigned long);
unsigned char SbvAnyCommon(tagBV *, tagBV *);

struct StackColor {
    tagBV *members;
    tagBV *conflicts;
    int size, uses, offset, alignment;
    unsigned char level;
};

class StackPack {
    void *locals;
    StackColor *colors;
    int elementCount;
    tagBV **interference;
    tagSYM *temps;
    unsigned char skipLiveness;
    char field_15[7];
    tagSYM *head;
    tagSYM **elements;
    int bitCount;
    int colorCount;
    int tempCount;
protected:
    unsigned char StkGSBufferLevel(tagSYMBOL *);
    int colorElemental(tagSYM *, int, int);
    void QSortColors(int, int, int);
    void PartitionSortedColors(tagFUNC *, int);
    void ColorStackElements(tagFUNC *, tagBV *);
};

tagSYM *SSGetBESym(tagSYMBOL *);

static __forceinline bool CheckBuffers()
{
    return ((tls_0.module->flags & 1) && tls_0.func->field_68) || (tls_0.func->flagsE4 & 1);
}

static __forceinline int StackAlignment(tagSYM *sym)
{
    int align = (int)(1LL << (unsigned char)(sym->alignment - 1));
    return align < (tls_0.func->maxAlignment ? tls_0.func->maxAlignment : 16) ?
        align : (tls_0.func->maxAlignment ? tls_0.func->maxAlignment : 16);
}

static __forceinline tagBV *NewSet()
{
    tagBV *bv = BvAllocPbv(StackPool);
    bv->pool = StackPool;
    return bv;
}

// As in gs/buffercandidate.cpp. The linked compiler sees that the
// candidate check preserves the symbol in edx for StkGSBufferLevel.
__declspec(noinline) int GSBufferCandidate(tagFUNC *func, tagSYMBOL *local)
{
    if (func->symbol->flags & 0x10000000)
        return 0;
    if (!(local->flags & 0x4000000))
        return 0;
    if (func->flagsE4 & 8)
        return 1;
    return local->size > 4;
}

// As in stackpack/allocation.cpp. The linked compiler sees that it does not
// read this, so its callers do not load ecx.
__declspec(noinline) unsigned char StackPack::StkGSBufferLevel(tagSYMBOL *sym)
{
    if ((sym->storage & 0x20) && (sym->flags & 0x4000000) && sym->size > 4)
        return sym->field_68 <= 2 ? (unsigned char)5 : (unsigned char)4;
    if (!(sym->flags & 0x4000000))
        return 1;
    for (tagSYM *p = SSGetBESym(sym); p; p = p->nextEquiv)
        if (p->flagsA & 8)
            return 2;
    return 3;
}

// @ 0x10052ec0 forced 0,1,2,3,7,8,28,29,30,32,36,37,38,42,43,4,6,5,9,11,12,13,14,18,19,21,25,27,39,40,41,33,34,15,16,17,22,23,10,26,20,24,31,35; cse L20#15 off; order 12 2 < 1; order 5 8 < 7; swap 196
__declspec(noinline) int StackPack::colorElemental(tagSYM *sym, int total, int first)
{
    int index = sym->index;
    // Search backwards, stopping at the preassigned temporary prefix.
    int i = colorCount - 1;
    if (i >= first) {
        int size = sym->size;
        StackColor *color = colors + i;
        do {
            if (size <= 2 * color->size && !skipLiveness &&
                !SbvTestBit(color->conflicts, index) &&
                !SbvAnyCommon(color->members, interference[index])) {
                tagBV *members = colors[i].members;
                SbvSetBit(members, index);
                SbvOr(colors[i].conflicts, interference[index]);
                colors[i].uses += sym->uses;
                if (sym->size > colors[i].size) {
                    total += ((sym->size + 15) & ~15) - colors[i].size;
                    colors[i].size = sym->size;
                }
                if (CheckBuffers() && sym->symbol && GSBufferCandidate(tls_0.func, sym->symbol))
                    colors[i].level = StkGSBufferLevel(sym->symbol);
                int alignment = StackAlignment(sym);
                if (colors[i].alignment < alignment)
                    colors[i].alignment = alignment;
                return total;
            }
            --i;
            --color;
        } while (i >= first);
    }

    colors[colorCount].conflicts = NewSet();
    colors[colorCount].members = NewSet();
    SbvCopy(colors[colorCount].conflicts, interference[index]);
    tagBV *members = colors[colorCount].members;
    tagSBV *node = SbvGetOrAddNode(members, index);
    node->bits |= BIT_masks[index & 63];
    colors[colorCount].size = sym->size;
    colors[colorCount].alignment = StackAlignment(sym);
    colors[colorCount].uses = sym->uses;
    // Commit the color fields before reloading the current function.
    _ReadWriteBarrier();
    ++colorCount;
    if (CheckBuffers() && sym->symbol && GSBufferCandidate(tls_0.func, sym->symbol))
        colors[colorCount - 1].level = StkGSBufferLevel(sym->symbol);
    return total + ((sym->size + 15) & ~15);
}

struct SlotMember {
    SlotMember *next;
    tagSYM *sym;
};
struct StackSlot {
    int offset, size;
    SlotMember *members;
    StackSlot *next;
};
char *getmem(unsigned, unsigned);
void SbvSetAll(tagBV *, unsigned long);
unsigned long SbvNext(tagBV *);
long allotemp(long, long);
__declspec(noreturn) void assert(const unsigned short *, int);

// @ 0x100e1b40 open 91% frame: 32 local bytes instead of 28, and the partition guard remains in the hot piece
void StackPack::ColorStackElements(tagFUNC *func, tagBV *)
{
    int total = 0;
    int tempsFound = 0;
    colors = (StackColor *)getmem(8, elementCount * sizeof(StackColor));

    // Existing temporaries occupy a prefix whose offsets are already fixed.
    for (tagSYM *sym = head; sym; sym = sym->next) {
        if (sym->kind != 5)
            continue;
        int index = sym->index;
        if (sym->flagsA & 4)
            SbvSetAll(interference[index], bitCount);
        colors[colorCount].conflicts = NewSet();
        colors[colorCount].members = NewSet();
        SbvCopy(colors[colorCount].conflicts, interference[index]);
        tagBV *members = colors[colorCount].members;
    tagSBV *node = SbvGetOrAddNode(members, index);
        node->bits |= BIT_masks[index & 63];
        tagSYMBOL *symbol = sym->symbol;
        colors[colorCount].size = (symbol->size + 3) & ~3;
        colors[colorCount].uses = sym->uses;
        colors[colorCount].offset = symbol->offset;
        ++colorCount;
        ++tempsFound;
    }
    if (tempsFound != tempCount)
        assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\stackpack.cpp", 0x460);

    // Reuse a fixed slot only if the symbol fits at its existing alignment.
    int reusable = func->field_9c ? tempsFound : 0;
    reusable = tls_0.field_116b8 ? 0 : reusable;
    for (tagSYM *sym = head; sym; sym = sym->next) {
        if (sym->kind == 5)
            continue;
        int index = sym->index;
        if (sym->flagsA & 4)
            SbvSetAll(interference[index], bitCount);
        int i;
        StackColor *slot = colors;
        for (i = 0; i < reusable; ++i, ++slot) {
            if (sym->size > slot->size)
                continue;
            __int64 alignment = 1LL << (unsigned char)(sym->alignment - 1);
            if ((slot->offset - 8) % alignment || CheckBuffers())
                continue;
            if (SbvTestBit(slot->conflicts, index) ||
                SbvAnyCommon(slot->members, interference[index]))
                continue;
            SbvSetBit(colors[i].members, index);
            SbvOr(colors[i].conflicts, interference[index]);
            colors[i].uses += sym->uses;
            break;
        }
        if (i >= reusable)
            total = colorElemental(sym, total, tempCount);
    }

    if (total > 128 || CheckBuffers())
        QSortColors(tempCount, colorCount - 1, 1);
    if (total > 256 && (func->flags & 0x4000000) &&
        func->field_74 == tls_0.symbols + 5 && func->field_78 == tls_0.symbols + 5 &&
        func->field_7c == tls_0.symbols + 5)
        PartitionSortedColors(func, 0);

    // Assign one offset per color and retain the member lists for later passes.
    tls_0.slots = 0;
    for (int i = 0; i < colorCount; ++i) {
        int offset = i < tempCount ? colors[i].offset : allotemp(colors[i].size, colors[i].alignment);
        StackSlot *slot = (StackSlot *)getmem(0, sizeof(StackSlot));
        slot->offset = offset;
        slot->size = colors[i].size;
        slot->next = tls_0.slots;
        tls_0.slots = slot;
        for (unsigned long bit = SbvNext(colors[i].members); bit != ~0UL; bit = SbvNext(0)) {
            tagSYM *sym = elements[bit];
            if (sym->kind == 4) {
                tagSYMBOL *symbol = sym->symbol;
                symbol->flags |= 0x800;
                symbol->offset = offset;
            } else {
                sym->offset = offset;
            }
            sym->flags |= 0x20;
            SlotMember *member = (SlotMember *)getmem(0, sizeof(SlotMember));
            member->sym = sym;
            member->next = slot->members;
            slot->members = member;
        }
    }
}
