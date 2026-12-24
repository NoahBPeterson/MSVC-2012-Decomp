// Find a register of the requested width in the alias chain (gapsearch.cpp).
struct tagBV;
unsigned char SbvTestBit(tagBV *, unsigned long);

struct tagSYM {
    unsigned short bits;
    char pad_2[0xa];
    tagSYM *aliases;                               // 0xc
    tagSYM *nextAlias;                             // 0x10
    char pad_14[0xc];
    unsigned long regnum;                          // 0x20
    int width;                                     // 0x24
    int offset;                                    // 0x28
};

// @ 0x100c6680 forced 0,7,1,2,3,4,5,8,6
tagSYM *NColDesiredReg(tagSYM *reg, unsigned width, tagBV *bv)
{
    tagSYM *s = reg->aliases;
    while (s) {
        if ((s->bits & 0xfff) == width &&
            (reg == s || (reg->offset < s->width + s->offset &&
                          s->offset < reg->width + reg->offset)) &&
            SbvTestBit(bv, s->regnum))
            break;
        s = s->nextAlias;
    }
    return s;
}
