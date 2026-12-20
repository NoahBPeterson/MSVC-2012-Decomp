// Packs the used entries of a range-info array (index 1..formal count) into a new, shorter array.

struct tagWPARANGEDESC;
struct tagSYMBOL;
struct tagFUNC {
    tagSYMBOL *sym;
};

struct tagWPARANGEPARAMINFO {
    unsigned char param;
    tagWPARANGEDESC *range;
};

int __fastcall MscNumFormalParameters(tagSYMBOL *sym);
char *__fastcall getmem(unsigned pool, unsigned size);

// @ 0x10198de0 open 88% other: ours is 143 bytes against 119; the loop setup and the MscNumFormalParameters bound check differ
tagWPARANGEPARAMINFO *__fastcall WpaBUCompressRangeInfo(tagFUNC *func, tagWPARANGEPARAMINFO *ranges)
{
    int used = 1;
    for (int i = 1; i <= MscNumFormalParameters(func->sym); ++i) {
        if (ranges[i].param)
            ++used;
    }
    tagWPARANGEPARAMINFO *out = (tagWPARANGEPARAMINFO *)getmem(0x12, used * 8);
    tagWPARANGEPARAMINFO *dst = out;
    for (int i = 1; i <= MscNumFormalParameters(func->sym); ++i) {
        if (ranges[i].param) {
            dst->range = ranges[i].range;
            dst->param = ranges[i].param;
            ++dst;
        }
    }
    return out;
}
