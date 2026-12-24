// build: /GS
// PtInlUpdateEntryParamList rebuilds the parameter list of a function that will be inlined in part: it drops the
// parameters no region reads, passes others by address, and adds the variables the inlined part leaves behind.
#include <malloc.h>

class TupleType {
public:
    unsigned bits;                  // bits 0..11: the size in bytes
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned short Size() const { return bits & 0xfff; }
};

enum tagMEMPOOL { PoolZero };

struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;                 // 0x20
    char field_24[4];
    unsigned order;                 // 0x28
    char field_2c[0x13];
    unsigned char field_3f_0 : 1;   // 0x3f
    unsigned char field_3f_1 : 1;
    unsigned char storage : 2;
    unsigned char field_3f_4 : 4;
};

struct tagSYM {
    TupleType type;                 // 0x00
    tagSYMBOL *symbol;              // 0x04
    unsigned char kind;             // 0x08
    char field_9[3];
    tagSYM *base;                   // 0x0c
    tagSYM *nextEquiv;              // 0x10
    char field_14[0xc];
    unsigned long key;              // 0x20
    long size;                      // 0x24
    long offset;                    // 0x28
    char field_2c[8];
    tagSYM *link;                   // 0x34: the replacement, or the next one in the sorted list
};

// The variables that leave the frame between a push and its pop.
struct tagSYMBOLLIST {
    tagSYMBOLLIST *next;
    tagSYMBOL *symbol;
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned long opcode;           // 0x08
    unsigned char kind;             // 0x0c
    char field_d[0xf];
    unsigned flags;                 // 0x1c
    char field_20[4];
    tagSYM *sym;                    // 0x24
    tagSYMBOLLIST *symbols;         // 0x28
    Tuple *params;                  // 0x2c

    static Tuple *FindNext(Tuple *t, unsigned char kind);
    static Tuple *FindPrev(Tuple *t, unsigned char kind);
    static void Free(Tuple *t);
    static Tuple *MakeSym(unsigned long opcode, TupleType type, tagSYM *sym);
    static Tuple *MakeUserVar(tagSYMBOL *symbol);
};

struct tagBLOCK {
    tagBLOCK *next;                 // 0x00
    tagBLOCK *prev;                 // 0x04
    char field_8[0x14];
    Tuple *first;                   // 0x1c
    Tuple *last;                    // 0x20
};

struct tagFLOWGRAPH {
    tagBLOCK *first;                // 0x00
    tagBLOCK *last;                 // 0x04
};

struct tagFUNC {
    char field_0[4];
    tagSYMBOL *result;              // 0x04
    tagFLOWGRAPH *graph;            // 0x08
};

struct tagBV;
struct tagSBVNEXTPOS { void *node; unsigned field_4, field_8; };

extern const unsigned long SymExtractOpcode[];
extern TupleType g_103ea4a0;

// The compiler's thread-local state, from offset 8 on.
struct ThreadState {
    char field_0[0xdc98];
    TupleType pointerType;          // 0xdc98
};
extern __declspec(thread) char tls_8[];

tagSYM *SSGetBESym(tagSYMBOL *symbol);
unsigned char SbvTestAndClrBit(tagBV *bv, unsigned long bit);
unsigned char SbvTestBit(tagBV *bv, unsigned long bit);
void SbvSetBit(tagBV *bv, unsigned long bit);
unsigned long SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
tagSYM *SymKeyToSym(unsigned long key);
tagSYMBOL *newname(unsigned type, long size, unsigned short storage, tagMEMPOOL pool, int kind, unsigned long flags);
tagSYM *SymMakeUserVar(tagSYMBOL *symbol);
tagSYM *SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset);
int iltype(TupleType type);
char *getmem(unsigned pool, unsigned size);

static __forceinline void SetStorage(tagSYMBOL *symbol, unsigned char storage)
{
    symbol->field_3f_1 = 1;
    symbol->storage = storage;
}

// Makes a parameter an automatic variable.
static __forceinline void MakeAutomatic(tagSYM *sym, tagSYMBOL *symbol)
{
    SetStorage(symbol, 0);
    for (tagSYM *part = sym->base; part; part = part->nextEquiv)
        part->kind = 4;
}

// A new variable that holds the address of a parameter.
static __forceinline tagSYM *MakeAddressVar()
{
    ThreadState *state = (ThreadState *)tls_8;
    __assume(state != 0);
    tagSYMBOL *symbol = newname(3, state->pointerType.Size(), 3, PoolZero, 4, 0);
    symbol->field_3f_0 = 1;
    return SymMakeUserVar(symbol);
}

// Whether "sym", whose symbol has the number "order", stands before "other" in the parameter list.
static __forceinline bool Precedes(tagSYM *sym, unsigned order, tagSYM *other)
{
    if (order < other->base->symbol->order)
        return true;
    tagSYM *otherBase = other->base;
    if (sym->base == otherBase) {
        long otherOffset = other->offset - otherBase->offset;
        if (sym->offset - sym->base->offset < otherOffset)
            return true;
    }
    return false;
}

// Whether the parameter list has a parameter of "symbol".
static __forceinline bool IsParam(Tuple *entry, tagSYMBOL *symbol)
{
    for (Tuple *param = entry->params; param; param = param->next) {
        if (symbol == param->sym->base->symbol)
            return true;
    }
    return false;
}

static __forceinline Tuple *MakeParam(tagSYM *sym)
{
    return Tuple::MakeSym(SymExtractOpcode[sym->kind], sym->type, sym);
}

// @ 0x1017ec90 forced 0,6,7,8,9,10,11,12,13,15,16,19,20,17,22,23,32,37,38,39,44,45,81,82,83,86,84,85,87,88,89,14,24,25,26,27,28,30,31,29,18,46,47,48,62,63,64,80,65,66,76,77,79,67,49,50,52,61,78,68,69,70,71,72,73,74,75,21,53/1,2,3,4,5,33,34,35,36,40,42,41,43,51,54,55,56,59,57,58,60; reg s1472 edx; reg t1255 ecx; reg t1261 ecx
Tuple *PtInlUpdateEntryParamList(tagFUNC *func, Tuple *entry, tagBV *read, tagBV *byAddress, tagBV *replaced,
                                 unsigned long regions)
{
    tagSYMBOL *result = func->result;
    if (result) {
        tagSYM *sym = SSGetBESym(result);
        if (!SbvTestAndClrBit(read, sym->key)) {
            MakeAutomatic(sym, result);
            func->result = 0;
        }
    }

    unsigned count = 0;
    for (Tuple *param = entry->params; param; param = param->next)
        count++;
    tagSYMBOL **symbols = (tagSYMBOL **)_alloca(count * sizeof(tagSYMBOL *));
    unsigned index = 0;
    for (Tuple *param = entry->params; param; param = param->next)
        symbols[index++] = param->sym->base->symbol;

    Tuple *prev = 0;
    tagFLOWGRAPH *graph = func->graph;
    Tuple *push = Tuple::FindNext(graph->first->first, 0x16);
    while (push && push->opcode != 0x598)
        push = Tuple::FindNext(push, 0x16);
    Tuple *pop;
    if (push) {
        pop = Tuple::FindPrev(graph->last->last, 0x16);
        while (pop && pop->opcode != 0x599)
            pop = Tuple::FindPrev(pop, 0x16);
    } else {
        pop = 0;
    }

    Tuple *next;
    for (Tuple *param = entry->params; param; param = next) {
        next = param->next;
        if (!SbvTestAndClrBit(read, param->sym->key)) {
            tagSYMBOL *symbol = param->sym->base->symbol;
            MakeAutomatic(param->sym, symbol);
            if (prev)
                prev->next = next;
            else
                entry->params = next;
            Tuple::Free(param);
            if (push) {
                tagSYMBOLLIST *entry = (tagSYMBOLLIST *)getmem(0, sizeof(tagSYMBOLLIST));
                entry->symbol = symbol;
                entry->next = push->symbols;
                push->symbols = entry;
                pop->symbols = entry;
            }
        } else {
            tagSYM *sym = param->sym;
            if (SbvTestBit(byAddress, sym->key)) {
                sym->link = MakeAddressVar();
                Tuple::Free(param);
                param = Tuple::MakeSym(SymExtractOpcode[sym->link->kind], sym->link->type, sym->link);
                if (prev)
                    prev->next = param;
                else
                    entry->params = param;
                param->flags |= 0x40;
                param->next = next;
            }
            prev = param;
        }
    }

    Tuple *selector;
    if (regions > 1) {
        selector = Tuple::MakeUserVar(newname(iltype(g_103ea4a0), 4, 3, PoolZero, 4, 0));
        selector->flags |= 0x40;
        if (prev)
            prev->next = selector;
        else
            entry->params = selector;
        prev = selector;
    } else {
        selector = 0;
    }

    // What is left in the set becomes a parameter, in the order of the symbols and then of the offsets.
    tagSYM *sorted = 0;
    tagSBVNEXTPOS pos;
    for (unsigned long key = SbvNextEx(read, &pos); key != -1; key = SbvNextEx(0, &pos)) {
        tagSYM *added = SymKeyToSym(key);
        tagSYM *base = added->base;
        for (tagSYM *part = base; part; part = part->nextEquiv)
            part->kind = 5;
        SetStorage(base->symbol, 1);
        base->symbol->flags &= ~0x800;
        unsigned order = base->symbol->order;
        if (!sorted || Precedes(added, order, sorted)) {
            added->link = sorted;
            sorted = added;
        } else {
            tagSYM *after = sorted;
            for (tagSYM **where = &after->link; *where; where = &after->link) {
                if (Precedes(added, order, *where))
                    break;
                after = *where;
            }
            added->link = after->link;
            after->link = added;
        }
    }

    while (sorted) {
        tagSYM *incoming = sorted;
        sorted = incoming->link;
        if (incoming == incoming->base) {
            if (SbvTestBit(byAddress, incoming->key)) {
                incoming->link = MakeAddressVar();
                incoming = incoming->link;
            }
        } else {
            tagSYM *whole = SymMakeUserVar(newname(iltype(incoming->type), incoming->size, 3, PoolZero, 4, 0));
            for (tagSYM *part = incoming->base; part; part = part->nextEquiv) {
                if (incoming->offset <= part->offset && incoming->size + incoming->offset >= part->size + part->offset) {
                    SbvSetBit(replaced, part->key);
                    part->link = SymMakeEquiv(whole, part->type, part->size,
                                              incoming->base->offset - part->base->offset - incoming->offset + part->offset);
                }
            }
            incoming = whole;
        }
        Tuple *created = MakeParam(incoming);
        created->flags |= 0x40;
        if (prev)
            prev->next = created;
        else
            entry->params = created;
        prev = created;
    }

    // The old parameters that are none any more.
    for (unsigned i = 0; i < count; i++) {
        tagSYMBOL *old = symbols[i];
        if (!IsParam(entry, old))
            SetStorage(old, 0);
    }
    return selector;
}
