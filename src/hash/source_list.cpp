// build: ltcg
#include "valuehash.h"
#include "context.h"

// The original's callers count on the registers that this leaves alone (hash.cpp has the matching text).
__declspec(noinline) unsigned HshGetLeafVal(Tuple *t)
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
    if (kind == 7)
        return (unsigned char)t->offset;
    if (kind == 8)
        return (unsigned)t->sym;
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
    for (int i = 0; *Source(i); ++i)
        sum += HshGetLeafVal(*Source(i));
    return sum % 101;
}

// The bucket for an operation on the source operands.
// @ 0x100a57e0 exact
unsigned HshGetKey(unsigned long opcode, TupleType type)
{
    return Key(opcode, type);
}

// The hash symbol of an operation on the source operands, entered when it is new.
// @ 0x100a4ae0 forced 0,1,2,4,3; frame align pad
tagSYM *HshEnterLocal(unsigned long opcode, TupleType type)
{
    unsigned slot = Key(opcode, type);
    tagHASHENTRY *entry = HshFindEntry(slot, opcode, type);
    if (!entry)
        entry = HshInsertEntry(slot, opcode, type);
    entry->sym->entry = entry;
    return entry->sym;
}

// The source operands as a list of leaves.
// @ 0x100db7e0 forced shrinkwrap off
Tuple *HshUseSrcList()
{
    Tuple *head = Tuple::UseLeaf(tlsContext.keySources[0]);
    Tuple *tail = head;
    for (int i = 1; *Source(i); ++i) {
        Tuple *leaf = Tuple::UseLeaf(State()->keySources[i]);
        tail->next = leaf;
        tail = leaf;
    }
    return head;
}
