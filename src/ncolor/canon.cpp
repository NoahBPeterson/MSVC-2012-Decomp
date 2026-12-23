// build: ltcg /GS /O2 /Oy-
// Canonicalise register operands, then count the remaining memory references.
#include "accessors.h"
#include <malloc.h>
#include <string.h>
#pragma intrinsic(strlen)

struct tagSYM;
struct tagSYMBOL;
enum TyBaseType { BaseUnknown = 0 };
enum TyFEAlign { AlignDefault = 0 };
enum tagMEMPOOL { DefaultPool = 0 };

class TupleType {
    void Init(TyBaseType, unsigned short, TyFEAlign);
public:
    unsigned bits;
    __forceinline TupleType(const TupleType &t) : bits(t.bits) {}
    __forceinline TupleType(TyBaseType type, unsigned short size) { Init(type, size, AlignDefault); }
    __forceinline unsigned short size() const { return (unsigned short)bits & 0xfff; }
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind, flags;
    char field_e[2];
    TupleType type;
    int field_14;
    Tuple *prev;
    int field_1c;
    unsigned short line, field_22;
    tagSYM *sym, *reg, *indirect;
    Tuple *src, *dst;
    static Tuple *FindReg(Tuple *, tagSYM *);
    static Tuple *FindDstSym(Tuple *, tagSYM *);
};

#pragma pack(push, 1)
struct tagSYMBOL {
    int field_0;
    char *name;
    char field_8[0x20];
    unsigned hash;
    char field_2c[8];
    unsigned char kind, field_35, field_36;
    tagSYM *origin;
};
#pragma pack(pop)
struct tagSYM {
    TupleType type;
    union { tagSYMBOL *symbol; tagSYM *source; };
    unsigned char kind, flags, flags_a, flags_b;
    tagSYM *base, *nextEquiv;
    unsigned field_14;
    Tuple *definition;
    unsigned field_1c;
    unsigned index;
    long size, offset, frameOffset;
    unsigned char alignment;
    char field_31[3];
    union { tagSYM *next; tagSYM *replacement; };
    unsigned field_38, serial;
    char field_40[0x24];
};
struct SymbolPage {
    SymbolPage *next;
    tagSYM *end;
    int field_8;
    tagSYM symbols[1];
};
struct SymbolTable {
    char field_0[0x10];
    SymbolPage *pages;
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *marker, *last;
};
struct tagFLOWGRAPH { tagBLOCK *first, *last; };
struct tagFUNC {
    int field_0, field_4;
    tagFLOWGRAPH *graph;
    char field_c[0x48 - 0xc];
    unsigned lineBase;
    char field_4c[0xe4 - 0x4c];
    unsigned flags;
};

// The map from front-end symbols to the back end's entries for them.
class FESYMMAP {
    struct MapEntry {
        MapEntry *next;
        tagSYMBOL *symbol;
        tagSYM *backEnd;
        unsigned pasIndex;
    };
    MapEntry *buckets[1024];
    MapEntry *GetEntry(tagSYMBOL *, bool, bool);
public:
    __forceinline MapEntry *Find(tagSYMBOL *symbol)
    {
        MapEntry *entry = buckets[symbol->hash & 0x3ff];
        while (entry && entry->symbol != symbol)
            entry = entry->next;
        return entry;
    }
    __forceinline unsigned GetPASIndex(tagSYMBOL *symbol)
    {
        MapEntry *entry = Find(symbol);
        return entry ? entry->pasIndex : 0;
    }
    __forceinline void SetPASIndex(tagSYMBOL *symbol, unsigned index) { GetEntry(symbol, true, false)->pasIndex = index; }
};

struct CanonState {
    char field_0[0x850];
    FESYMMAP symbols;
    char field_1858[0xca20 - 0x1858];
    tagSYM *buckets[1024];
    char field_da20[0xdcb0 - 0xda20];
    unsigned absoluteLine;
    char field_dcb4[8];
    unsigned line;
    char field_dcc0[0xdcf4 - 0xdcc0];
    int field_dcf4;
    char field_dcf8[0xdf98 - 0xdcf8];
    unsigned count;
    char field_df9c[0xf704 - 0xdf9c];
    struct tagSYMTAB *symbolTable;
    char field_f708[0x11534 - 0xf708];
    SymbolTable *table;
    char field_11538[0x1196c - 0x11538];
    unsigned memoryCost;
};
struct ThreadBlock {
    char field_0[8];
    CanonState state;
};
__declspec(thread) ThreadBlock tls_0;
static __forceinline CanonState *State() { CanonState *state = &tls_0.state; __assume(state != 0); return state; }
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe, UseCands;
extern const char g_1001ad98[];
extern "C" __declspec(dllimport) int __cdecl sprintf_s(char *, unsigned, const char *, ...);
int SymGarbageCollection(tagFUNC *);
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);
int iltype(TupleType);
tagSYMBOL *newname(unsigned, long, unsigned short, tagMEMPOOL, int, unsigned long);
struct tagSYMTAB;
tagSYMBOL *newnametab(tagSYMTAB *table, unsigned kind, long size, unsigned short type, tagMEMPOOL pool, int storage,
                      unsigned long flags, unsigned char alignment);
// The body of a callee: the compiler then leaves out the arguments that it does not read.
__declspec(noinline) tagSYMBOL *newname_mustalign(unsigned kind, long size, unsigned short, tagMEMPOOL, int storage,
                                                  unsigned long, unsigned char alignment)
{
    return newnametab(tls_0.state.symbolTable, kind, size, 1, DefaultPool, storage, 0, alignment);
}
// Other callers pass other storage classes, so the callee has to read the argument.
tagSYMBOL *newname_other(int storage) { return newname_mustalign(1, 4, 1, DefaultPool, storage, 0, 3); }
char *getmem(unsigned, unsigned);
tagSYM *SymMakeUserVar(tagSYMBOL *);
tagSYM *SymMakeTmpVar(TupleType);
void NColMdTransformEnterload(Tuple *);
void NColMdTransformExitsave(Tuple *);
tagSYM *NColGetReplacementSym(tagSYM *, tagSYM *);
void SymSetAddrTaken(tagSYM *);

__declspec(noinline) void TupleType::Init(TyBaseType base, unsigned short width, TyFEAlign)
{
    bits = ((base & 31) << 12) | (width & 0xfff);
}
// The callees up to FindReg have their bodies here (tuple/finddstsym.cpp and others hold the real ones): the compiler
// sees which registers they keep. FindDstSym is compiled for size, as in the original: it then leaves sym in edx, and
// splitDefinition goes on using it after the call.
#pragma optimize("s", on)
__declspec(noinline) Tuple *Tuple::FindDstSym(Tuple *t, tagSYM *sym)
{
    Tuple *dst;
    for (dst = t->dst; dst; dst = dst->next) {
        if ((1 << dst->kind) & 6) {
            tagSYM *other = dst->sym;
            if (other->base == sym->base &&
                (other == sym || (other->offset < sym->size + sym->offset && sym->offset < other->size + other->offset)))
                break;
        }
    }
    return dst;
}
#pragma optimize("", on)
__declspec(noinline) void SymSetAddrTaken(tagSYM *sym)
{
    if (sym->flags & 2)
        return;
    for (tagSYM *p = sym->base; p; p = p->nextEquiv)
        p->flags |= 2;
}
__declspec(noinline) Tuple *Tuple::FindReg(Tuple *list, tagSYM *reg)
{
    for (; list; list = list->next)
        if (list->kind == 1 && list->reg == reg)
            return list;
    return 0;
}
CHECKED_READ(line)
// The accessors check what they are given with an assertion.
static __forceinline unsigned char KindOf(const Tuple *t) { unsigned char kind = t->kind; __assume(kind < 32); return kind; }
static __forceinline tagSYM *RegOf(const Tuple *t)
{
    __assume(t->kind == 1);
    return t->reg;
}

// A new user variable (or a temporary, if the symbol has no name of its own kind) to replace a symbol's register.
static __forceinline tagSYM *copySymbol(tagSYM *source)
{
    tagSYM *base = source->base;
    tagSYMBOL *old = base->symbol;
    if (!old || old->kind != 1)
        return SymMakeTmpVar(source->type);

    unsigned serial = base->serial + 1;
    base->serial = serial;
    long size = source->size;
    tagSYMBOL *name;
    if (source->flags_b & 0x10)
        name = newname_mustalign(iltype(source->type), size, 1, DefaultPool, 4, 0, source->alignment);
    else
        name = newname(iltype(source->type), size, 1, DefaultPool, 4, 0);
    name->field_35 = old->field_35;
    name->origin = source;
    if (old->name) {
        unsigned length = strlen(old->name) + 11;
        char *text = getmem(0, length);
        sprintf_s(text, length, g_1001ad98, old->name, serial);
        name->name = text;
    }
    FESYMMAP *symbols = &State()->symbols;
    symbols->SetPASIndex(name, symbols->GetPASIndex(old));
    tagSYM *result = SymMakeUserVar(name);
    if (source->flags & 2) {
        if (result->base->nextEquiv)
            SymSetAddrTaken(result);
        else
            result->flags |= 2;
    }
    return result;
}

// Replace a register operand by its replacement symbol.
static __forceinline void replaceTemporary(Tuple *operand, tagSYM *reg)
{
    tagSYM *sym = NColGetReplacementSym(operand->sym, reg->replacement);
    operand->reg = 0;
    operand->sym = sym;
}

// Follow the chain of definitions and choose the widest view of this register.
static __forceinline void makeTemporary(Tuple *source, tagSYM *reg)
{
    Tuple *def = source->sym->definition;
    unsigned width = source->type.size();
    Tuple *dst = Tuple::FindReg(def->dst, reg);
    if (dst->type.size() > width)
        width = dst->type.size();
    while (Tuple *src = Tuple::FindReg(def->src, reg)) {
        if (src->type.size() > width)
            width = src->type.size();
        def = src->sym->definition;
        dst = Tuple::FindReg(def->dst, reg);
        if (dst->type.size() > width)
            width = dst->type.size();
    }
    reg->replacement = SymMakeTmpVar(TupleType((TyBaseType)((reg->type.bits >> 12) & 31),
                                              (unsigned short)width));
}

// The view of base that lies where sym lies inside original.
static __forceinline tagSYM *relativeView(Tuple *leaf, tagSYM *base, tagSYM *sym, tagSYM *original)
{
    return SymMakeEquiv(base, leaf->type, leaf->type.size(), sym->offset - original->offset);
}

// A symbol that is defined into a fixed register gets a temporary for this definition and this use.
static __forceinline void splitDefinition(Tuple *src, tagSYM *symbol)
{
    Tuple *dst = Tuple::FindDstSym(symbol->definition, symbol);
    if (!symbol->base->nextEquiv) {
        symbol->definition = 0;
        return;
    }
    tagSYM *wide = symbol;
    if (dst->type.size() > symbol->size)
        wide = dst->sym;
    tagSYM *temp = SymMakeTmpVar(wide->type);
    src->sym = relativeView(src, temp, symbol, wide);
    dst->sym = relativeView(dst, temp, dst->sym, wide);
}

static __forceinline void rewriteSource(Tuple *t, Tuple *src, tagSYM **replacements)
{
    tagSYM *reg = RegOf(src);
    if (reg->kind == 3) {
        if (reg->definition) {
            if (!Tuple::FindReg(t->dst, reg))
                makeTemporary(src, reg);
            replaceTemporary(src, reg);
        } else if (RegOf(src)) {
            src->reg = 0;
        }
    } else if (reg->kind == 1) {
        tagSYM *sym = src->sym;
        if (sym->kind != 1 && reg->index < 0x161 &&
            (reg->index < 0x53 || reg->index > 0x57) && sym->definition)
            splitDefinition(src, sym);
    } else {
        src->reg = 0;
        tagSYM *replacement = replacements[reg->index];
        if (src->sym != reg->source)
            src->sym = relativeView(src, replacement, src->sym, reg->source);
        else if (src->sym->kind == 0xd)
            src->sym = SymMakeEquiv(replacement, src->type, src->type.size(), 0);
        else
            src->sym = replacement;
    }
}

// An operand that is addressed through another memory operand, or an address-taken symbol, costs 6, others cost 1.
static __forceinline void countMemory(Tuple *leaf)
{
    if ((leaf->kind == 6 || leaf->kind == 5) && leaf->indirect) {
        unsigned char kind = leaf->indirect->kind;
        if (kind == 4 || kind == 3 || kind == 5) {
            tls_0.state.memoryCost += 6;
            return;
        }
        // The original has a second copy of the addition for this kind.
        if (kind == 6) {
            tls_0.state.memoryCost += 6;
            return;
        }
    }
    if (leaf->opcode == 0x4fc || leaf->opcode == 0x500) {
        if (leaf->sym->base->flags & 2)
            tls_0.state.memoryCost += 6;
        else
            ++tls_0.state.memoryCost;
    }
}

// @ 0x1008fed0 forced 0,1,2,3,4,5,6,7,42,43,44,45,105,106,107,8,9,10,33,34,35,11,12,13,14,15,16,17,18,51,19,20,21,22,23,24,25,26,27,28,29,30,31,32,46,47,48,36,37,38,39,49,52,40,41,92,93,50,94,95,96,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,71,72,73,75,76,74,77,78,79,80,81,82,83,84,85,86,87,90,91,119,120,88,97,98,99,122,100,101,102,103,109,110,104,111,112,115,116,117,89,113,114,121,118/123,124,125,126,127,108,128,129,130,131,132; lines docs/forced/1008fed0.txt
void NColCanon(tagFUNC *func)
{
    tagSYM **replacements;

    if (tls_0.state.field_dcf4 && !FWvmSafe.value && !UseCands.value) {
        replacements = (tagSYM **)_alloca(tls_0.state.count * sizeof(tagSYM *));
        for (int i = 0; i < 1024; ++i)
            for (tagSYM *p = State()->buckets[i]; p; p = p->next)
                replacements[p->index] = copySymbol(p->source);
        safe = FWvmSafe.value;
    } else {
        replacements = 0;
    }
    if (tls_0.state.field_dcf4 && !safe) {
        for (Tuple *t = func->graph->first->marker; t; ) {
            Tuple *next = t->next;
            tls_0.state.line = Read_line(t);
            if (Read_line(t))
                tls_0.state.absoluteLine = func->lineBase + Read_line(t);
            if (t->opcode == 0x518)
                NColMdTransformEnterload(t);
            else if (t->opcode == 0x519)
                NColMdTransformExitsave(t);
            t = next;
        }
    }

    // Walk backwards so a use can set up the replacement consumed by its definition.
    for (Tuple *t = func->graph->last->last; t; t = t->prev) {
        if (!(t->flags & 1))
            continue;
        for (Tuple *src = t->src; src; src = src->next)
            if (KindOf(src) == 1 && RegOf(src))
                rewriteSource(t, src, replacements);
        for (Tuple *dst = t->dst; dst; dst = dst->next) {
            if (KindOf(dst) != 1 || !RegOf(dst))
                continue;
            tagSYM *reg = RegOf(dst);
           if (reg->kind == 3) {
                if (reg->definition)
                    replaceTemporary(dst, reg);
                else
                    dst->reg = 0;
            } else if (reg->kind == 2) {
                dst->reg = 0;
                tagSYM *replacement = replacements[reg->index];
                if (dst->sym != reg->source)
                    dst->sym = relativeView(dst, replacement, dst->sym, reg->source);
                else
                    dst->sym = replacement;
            }
        }
    }

    if (!(func->flags & 0x20000)) {
        for (SymbolPage *p = tls_0.state.table->pages; p; p = p->next)
            for (tagSYM *s = p->symbols; s < p->end; ++s)
                if (s->kind != 0x10)
                    s->flags_a &= ~2;
        SymGarbageCollection(func);
    }

    for (Tuple *t = func->graph->first->marker; t; t = t->next) {
        if (!(t->flags & 1))
            continue;
        Tuple *leaf = t->src;
        for (int list = 0; ; ) {
            if (!leaf) {
                if (list++)
                    break;
                leaf = t->dst;
                if (!leaf)
                    break;
            }
            countMemory(leaf);
            leaf = leaf->next;
        }
    }
}
