#include "tuple.h"
struct tagHASHENTRY;
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct tagSYM {
    char field_0[10];
    unsigned char flags;
    char field_b[13];
    Tuple *definition;
    tagHASHENTRY *entry;
};
unsigned char GCHashEntryIsInteriorPointer(tagHASHENTRY *);

static __forceinline bool IsRegister(Tuple *p)
{
    return ((1u << p->kind) & 6) != 0;
}

// @ 0x10111430 forced 0,1,2,3,4,6,7,11,12,13,8,9,10,14,19,21,22,23,5,18,15,16,17,20~; reg add edi; reg left esi; reg def eax; reg sym eax; spill k0
unsigned char GCAddIsInteriorPointer(Tuple *add)
{
    if (add->opcode != 0x52c)
        return 0;
    Tuple *left = add->src;
    if ((IsRegister(left) && (left->sym->flags & 0x40)) ||
        (IsRegister(left->next) && (left->next->sym->flags & 0x40)))
        return 1;
    _ReadWriteBarrier(); // Reload the kind after testing both symbol flags.
    tagSYM *sym;
    if (IsRegister(left) && (sym = left->sym)->definition) {
        _ReadWriteBarrier();
        Tuple *def = sym->definition;
        if ((def->flags & 0x80) || GCAddIsInteriorPointer(def))
            return 1;
    } else if (((1u << (signed char)left->kind) & 6) && (sym = left->sym)->entry) {
        _ReadWriteBarrier();
        return GCHashEntryIsInteriorPointer(sym->entry);
    }
    Tuple *right = left->next;
    if (IsRegister(right) && (sym = right->sym)->definition) {
        _ReadWriteBarrier();
        Tuple *def = sym->definition;
        if ((def->flags & 0x80) || GCAddIsInteriorPointer(def))
            return 1;
    } else if (((1u << (signed char)right->kind) & 6) && (sym = right->sym)->entry) {
        _ReadWriteBarrier();
        return GCHashEntryIsInteriorPointer(sym->entry);
    }
    return 0;
}
