// build: ltcg
// hash.obj: the hash symbol of an assertion (a compare or a memory reference).
#include "valuehash.h"
#include "context.h"

void HshInsertKill(tagSYM *sym, tagSYM *killed);
tagBV *BvAllocPbv(tagMEMPOOL pool);
tagSBV *SbvGetOrAddNode(tagBV *bv, unsigned long bit);

// HshGetLeafVal, which the original has in line here.
static __forceinline unsigned LeafVal(Tuple *t)
{
    if (!t)
        return 0;
    unsigned char kind = t->kind;
    if (kind <= 3)
        return t->sym->id;
    if (kind == 4)
        return t->sym->offset;
    if (kind <= 6)
        return t->sym->id;
    if (kind == 7) {
        __int64 value = t->value;
        __assume(t != 0);
        return (unsigned char)value;
    }
    return (unsigned)t->sym;
}

// The source operands of the key are in the thread's block; the checked address keeps the test and the use two reads.
static __forceinline Tuple **Source(int i)
{
    Tuple **source = &tlsContext.keySources[i];
    __assume(source != 0);
    return source;
}
static __forceinline unsigned Key(unsigned long opcode, TupleType type)
{
    unsigned sum = opcode + (type.bits & 0xfff);
    for (int i = 0; State()->keySources[i]; ++i)
        sum += LeafVal(State()->keySources[i]);
    return sum % 101;
}

// SbvSetBit in line: the node that holds the bit, made when there is none.
static __forceinline tagSBV *FindOrAddNode(tagBV *bv, unsigned firstBit)
{
    tagSBV **link = &bv->head;
    tagSBV *node = *link;
    while (node) {
        if (node->firstBit >= firstBit) {
            if (node->firstBit == firstBit)
                return node;
            break;
        }
        link = &node->next;
        node = *link;
    }
    node = SbvAlloc(bv);
    node->firstBit = firstBit;
    node->next = *link;
    *link = node;
    return node;
}
static __forceinline void SetBit(tagBV *bv, unsigned bit)
{
    FindOrAddNode(bv, bit & ~0x3f)->bits |= BIT_masks[bit & 0x3f];
}

// Enters an operation on the source operands into bucket `slot`, with a new hash symbol for its value.
static __forceinline tagHASHENTRY *InsertEntry(unsigned slot, unsigned long opcode, TupleType type)
{
    tagHASHENTRY *entry = (tagHASHENTRY *)getmem(0xd, sizeof(tagHASHENTRY));
    tagSYM *sym = SymMakeHashVar(opcode == 0x53d ? g_103e79d4 : type);
    SetBit(tlsContext.tls_e2b0, sym->id);
    entry->sym = sym;
    sym->entry = entry;
    entry->opcode = opcode;
    entry->type = type;
    entry->src = HshUseSrcList();
    entry->next = ((tagHASHENTRY **)tlsContext.tls_e0f0)[slot];
    ((tagHASHENTRY **)tlsContext.tls_e0f0)[slot] = entry;
    ++((int &)tlsContext.tls_e284);
    if (opcode == 0x4fe) {
        sym->nextAddress = ((tagSYM *&)tlsContext.tls_e28c);
        ((tagSYM *&)tlsContext.tls_e28c) = sym;
        ++tlsContext.tls_e288;
    }
    return entry;
}

// The mask in a local, returned by value, keeps the full-width `and` of the original.
static __forceinline unsigned IsKind(Tuple *t, unsigned kinds)
{
    __assume(t != 0);
    unsigned char kind = t->kind;
    unsigned mask = (1u << kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline tagSYM *SymOf(Tuple *t)
{
    return IsKind(t, 6) || IsKind(t, 0x60) ? t->sym : 0;
}

// Writing `sym` makes the entry whose symbol is `entry` stale.
static __forceinline void AddToKillList(tagSYM *sym, tagSYM *entry)
{
    for (KillNode *kill = sym->kills; kill; kill = kill->next)
        if (kill->sym == entry)
            return;
    HshInsertKill(sym, entry);
}
static __forceinline tagBV *Dependents(tagSYM *sym)
{
    if (!sym->dependents) {
        tagBV *bv = BvAllocPbv((tagMEMPOOL)0xc);
        bv->pool = 0xc;
        sym->dependents = bv;
    }
    return sym->dependents;
}

// @ 0x100a2cf0 forced 0,1,7,8,9,10,42,3,4,5,6,11,12,43,44,59,60,65,66,13,14,15,16,49,50,18,19,17,20,22,23,24,47,48,26,27,28,51,52,64,29,30,32,55,62,57,63,33,34,35,36,37,53,54,31,56,25,38,39,41,40,45,46,61,67,58,2/21; counts entry=1000 fill; speed off; frame align pad; prio _symB$1 first; reg _symB$1 edi; order 18 4 < 2
tagSYM *HshEnterAssertion(unsigned long opcode, TupleType type, Tuple *a, Tuple *b)
{
    HshMakeSrcList(2, a, b);
    unsigned slot = Key(opcode, type);
    tagHASHENTRY *entry = HshFindEntry(slot, opcode, type);
    tagSYM *sym;
    if (entry) {
        sym = entry->sym;
    } else {
        entry = InsertEntry(slot, opcode, type);
        sym = entry->sym;
        tagSYM *symA = SymOf(a);
        tagSYM *symB = SymOf(b);
        if (symA) {
            AddToKillList(symA, sym);
            SetBit(Dependents(symA), sym->id);
        }
        if (symB) {
            AddToKillList(symB, sym);
            tagBV *bv = Dependents(symB);
            unsigned bit = sym->id;
            SbvGetOrAddNode(bv, bit)->bits |= BIT_masks[bit & 0x3f];
        }
    }
    return sym;
}
