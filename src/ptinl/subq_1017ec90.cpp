// build: /GS
// PtInlUpdateEntryParamList rebuilds the parameter list of a function that will be inlined in part: it drops the
// parameters no region reads, passes others by address, and adds the variables the inlined part leaves behind.
#include "fesymbol.h"
#include "func.h"
#include "block.h"
#include <malloc.h>
#include "context.h"
#include "symbol.h"
#include "tuple.h"

enum tagMEMPOOL { PoolZero };


// The variables that leave the frame between a push and its pop.
struct tagSYMBOLLIST {
    tagSYMBOLLIST *next;
    tagSYMBOL *symbol;
};

struct tagBV;
struct tagSBVNEXTPOS { void *node; unsigned field_4, field_8; };

extern const unsigned long SymExtractOpcode[];
extern TupleType g_103ea4a0;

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

// The size in bytes. Not __forceinline: the original does not have it in line by force.
static unsigned short SizeOf(const TupleType *type) { return type->bits & 0xfff; }

static __forceinline void SetStorage(tagSYMBOL *symbol, unsigned char storage)
{
    symbol->field_3f_1 = 1;
    symbol->storage_3f_2 = storage;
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
    CContext *state = &tlsContext;
    __assume(state != 0);
    tagSYMBOL *symbol = newname(3, SizeOf(&(TupleType &)state->pointerType), 3, PoolZero, 4, 0);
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
                entry->next = (tagSYMBOLLIST *)push->symbols;
                push->symbols = (tagSYMLIST *)entry;
                pop->symbols = (tagSYMLIST *)entry;
            }
        } else {
            tagSYM *sym = param->sym;
            if (SbvTestBit(byAddress, sym->key)) {
                sym->link_34 = MakeAddressVar();
                Tuple::Free(param);
                param = Tuple::MakeSym(SymExtractOpcode[sym->link_34->kind], sym->link_34->type, sym->link_34);
                if (prev)
                    prev->next = param;
                else
                    entry->params = param;
                param->flags_1c |= 0x40;
                param->next = next;
            }
            prev = param;
        }
    }

    Tuple *selector;
    if (regions > 1) {
        selector = Tuple::MakeUserVar(newname(iltype(g_103ea4a0), 4, 3, PoolZero, 4, 0));
        selector->flags_1c |= 0x40;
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
            added->link_34 = sorted;
            sorted = added;
        } else {
            tagSYM *after = sorted;
            for (tagSYM **where = &after->link_34; *where; where = &after->link_34) {
                if (Precedes(added, order, *where))
                    break;
                after = *where;
            }
            added->link_34 = after->link_34;
            after->link_34 = added;
        }
    }

    while (sorted) {
        tagSYM *incoming = sorted;
        sorted = incoming->link_34;
        if (incoming == incoming->base) {
            if (SbvTestBit(byAddress, incoming->key)) {
                incoming->link_34 = MakeAddressVar();
                incoming = incoming->link_34;
            }
        } else {
            tagSYM *whole = SymMakeUserVar(newname(iltype(incoming->type), incoming->size, 3, PoolZero, 4, 0));
            for (tagSYM *part = incoming->base; part; part = part->nextEquiv) {
                if (incoming->offset <= part->offset && incoming->size + incoming->offset >= part->size + part->offset) {
                    SbvSetBit(replaced, part->key);
                    part->link_34 = SymMakeEquiv(whole, part->type, part->size,
                                              incoming->base->offset - part->base->offset - incoming->offset + part->offset);
                }
            }
            incoming = whole;
        }
        Tuple *created = MakeParam(incoming);
        created->flags_1c |= 0x40;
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
