// build: ltcg /O1 /Ob1
// hash.obj: a new entry of the value hash table.
#include "valuehash.h"
#include "context.h"

// The mask in a local, returned by value, keeps the full-width `and` of the original.
static __forceinline unsigned IsLeaf(Tuple *t)
{
    unsigned mask = (1u << t->kind) & 0xffe;
    if (!mask)
        return 0;
    return mask;
}

// SbvSetBit, which the original has in line here: the node that holds the bit, made when there is none.
static __forceinline tagSBV *FindOrAddNode(tagBV *bv, unsigned bit)
{
    unsigned firstBit = bit & ~0x3f;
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
    FindOrAddNode(bv, bit)->bits |= BIT_masks[bit & 0x3f];
}

// Tuple::UseLeaf in line: an operand that is in use already is copied.
static __forceinline Tuple *UseLeaf(Tuple *leaf)
{
    if (IsLeaf(leaf)) {
        // The choice is a value of its own before it becomes `leaf`; assigned at once, the original's store of it is lost.
        Tuple *used = leaf->operandFlags & 0x40 ? Tuple::Copy(leaf, MEMPOOL_0) : leaf;
        leaf = used;
        leaf->operandFlags |= 0x40;
    }
    return leaf;
}

// Enters an operation on the source operands into bucket `slot`, with a new hash symbol for its value.
// @ 0x101842e0 forced 0,1,2,3,4,21,5,6,7,8,9,10,11,12,13,15,16,17,18,19,20,14,23,22; counts entry=27532 fill L3#1=27532/0 @31=1773 @32=25759 @29=25759 @30=1659 L20#1=8018/19514 L34#1=1820/50879 L35#1=25167/25712 L36#1=0/25712 L30#1=20791/34159; speed off; frame align on
tagHASHENTRY *HshInsertEntry(unsigned slot, unsigned long opcode, TupleType type)
{
    tagHASHENTRY *entry = (tagHASHENTRY *)getmem(0xd, sizeof(tagHASHENTRY));
    tagSYM *sym = SymMakeHashVar(opcode == 0x53d ? g_103e79d4 : type);
    SetBit(tlsContext.tls_e2b0, sym->id);
    entry->sym = sym;
    sym->entry = entry;
    entry->opcode = opcode;
    entry->type = type;
    Tuple *head = UseLeaf(tlsContext.keySources[0]);
    Tuple *tail = head;
    for (int i = 1; State()->keySources[i]; ++i) {
        Tuple *leaf = UseLeaf(State()->keySources[i]);
        tail->next = leaf;
        tail = leaf;
    }
    entry->src = head;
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
