struct tagSYM {
    char field_0[12];
    tagSYM *equiv;
    char field_10[16];
    unsigned number, size;
};
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
static __forceinline bool AtMost(unsigned reg, unsigned limit)
{
    // Keep the lower and upper bounds as separate comparisons.
    _ReadWriteBarrier();
    return reg <= limit;
}

// @ 0x10074e50 forced 0,3,6,8,13,14,15,16,2,17,4,12,5,18,19,25,20,22,24,1,26,21~,23~/7~,9,10,11
int MscCanResizeRegisterToSize(tagSYM *sym, unsigned size)
{
    unsigned reg = sym->equiv->number;
    if (sym->size == size)
        return 1;
    if (reg >= 0x68 && AtMost(reg, 0x6f))
        return 0;
    if (reg >= 0x90 && AtMost(reg, 0x15f))
        return 0;
    if (reg >= 0x140 && AtMost(reg, 0x15f))
        return size == 8 || size == 4;
    switch (size) {
    case 1:
        return (reg <= 4 && reg >= 1) || (reg >= 0x11 && AtMost(reg, 0x14)) ||
               (reg >= 0x21 && AtMost(reg, 0x24));
    case 2:
        return 1;
    case 4:
        return 1;
    case 8:
        return 1;
    }
    return 0;
}
