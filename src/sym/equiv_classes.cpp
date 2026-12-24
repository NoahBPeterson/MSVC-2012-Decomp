#include "equiv_types.h"

struct tagFUNC {
    char field_0[0x54];
    signed char localAdjustment, paramAdjustment;
};
struct ThreadState {
    char field_0[0x1152c];
    SymTable *table;
};
extern __declspec(thread) ThreadState tls_8;

// @ 0x10169a00 forced 0,1,2,3,4,5,6,7,9,10,11,12,8; reg maximum edi; reg end esi; reg s ecx; reg count eax; reg p edx; speed on
unsigned SymGetMaxEquivClassCount()
{
    unsigned maximum = 0;
    for (SymBlock *b = tls_11534->blocks; b; b = b->next) {
        tagSYM *end = b->end;
        for (tagSYM *s = b->symbols; s < end; ++s) {
            if (s->storage == 16 || s->base != s)
                continue;
            unsigned count = 0;
            for (tagSYM *p = s; p; p = p->nextEquiv)
                ++count;
            if (count > maximum)
                maximum = count;
        }
    }
    return maximum;
}

__forceinline void addOffset(tagSYM *s, long adjustment)
{
    do {
        s->offset += adjustment;
        s = s->nextEquiv;
    } while (s);
}

// @ 0x1011ab50 open 84% regalloc: with local ebx, param edi (chosen last), b esi, s edx, t441 and t442 ecx, s21 and s22 edi and s17 ecx forced, frame, spill slot and registers are the original\'s; left are the block order and storage class 5, where the original adds the memory to param in edi and reloads param after the loop, and this build loads first and adds the spilled param; operand order, swaps and priorities did not change that
void SymSetOffsets(tagFUNC *func)
{
    int local = func->localAdjustment, param = func->paramAdjustment;
    ThreadState *state = &tls_8;
    __assume(state != 0);
    for (SymBlock *b = state->table->blocks; b; b = b->next) {
        for (tagSYM *s = b->symbols; s < b->end; ++s) {
            if (s->storage == 16)
                continue;
            switch (s->storage) {
            case 3:
                if (s->base == s && (s->flags_9 & 0x20))
                    addOffset(s, s->frameOffset + local);
                break;
            case 4:
                if (s->base == s)
                    addOffset(s, s->symbol->offset += local);
                break;
            case 5:
                if (s->base == s)
                    addOffset(s, s->symbol->offset += param);
                break;
            }
        }
    }
}

// @ 0x1018a390 forced 0,1,2,3,6,4,5; frame align pad; speed off
tagSYM *SymNewEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset)
{
    tagSYM *base = sym->base;
    unsigned char storage = base->storage;
    tagSYM *result = SymAlloc(storage);
    Tuple *definition = sym->definition;
    unsigned long number = result->number;
    // Only the common symbol prefix through the alignment is inherited.
    static_cast<SymbolPrefix &>(*result) = *base;
    result->number = number;
    result->type = type;
    result->flags_b &= ~0x20;
    result->flags_a &= ~8;
    result->definition = definition;
    result->size = size;
    result->offset = offset;
    result->symbol = 0;
    unsigned char flags = result->flags_b;
    unsigned bytes = (unsigned)(1ui64 << (unsigned char)(base->alignment - 1));
    unsigned value = bytes | (unsigned)(offset - result->base->offset);
    unsigned bits = 0;
    for (unsigned bit = (value & ~(value - 1)) >> 1; bit; bit >>= 1)
        ++bits;
    result->alignment = (unsigned char)(bits + 1);
    if ((storage == 7 || storage == 8) && !(flags & 0x80))
        SbvSetBit(tls_11534->equivs, number);
    return result;
}
