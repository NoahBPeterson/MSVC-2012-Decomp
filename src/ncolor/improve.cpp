// build: /Ot
// Trying to improve an allocation by using a gap in a physical register's availability.
struct tagBV;

struct tagSYM {
    unsigned bits;
    char pad[0x20];
    unsigned reg;                                    // 0x24
};

struct tagNCOLLIFETIME {
    int field_0;
    tagSYM *sym;                                 // 0x4
};

struct tagNCOLREGION {
    char pad[0x1c];
    tagSYM *reg;                                // 0x1c
};

struct AllocationState {
    char pad_0[0xdcec];
    int enabled;                         // tls + 0xdcf4
    char pad_dcf0[0xf670 - 0xdcf8];
    unsigned *blockOf;                   // tls + 0xf670
};
extern __declspec(thread) AllocationState tls_8;
extern int FWvmSafe;

tagNCOLREGION *NColSearchForRegionWithGap(unsigned, unsigned, unsigned, tagBV *, tagNCOLLIFETIME **, unsigned *, unsigned *, tagSYM *);
void NColAdjustWindow(unsigned *, unsigned *, unsigned, unsigned);
int NColUsesInWindow(tagNCOLREGION *, unsigned, unsigned);
void NColSubtractWindowFromRegion(tagNCOLLIFETIME *, tagNCOLREGION *, tagNCOLLIFETIME *, unsigned, unsigned *);
void NColAddWindowToRegAvail(tagSYM *, unsigned, unsigned);
void NColNewTupleRangesFromWindow(unsigned, unsigned, tagNCOLLIFETIME *, tagNCOLREGION *, int *);
tagSYM *NColDesiredReg(tagSYM *, unsigned, tagBV *);

// @ 0x100c6940 open 92% regalloc: /Ot keeps the requested size in ebx and homes both inputs, but saves ebx late and uses edi for the TLS block
tagSYM *NColTryToImproveAllocation(tagNCOLLIFETIME *life, tagNCOLREGION *region, tagBV *bv,
                                   unsigned first, unsigned last, int *out, int flag)
{
    if (!tls_8.enabled || FWvmSafe)
        return 0;
    tagSYM *sym = life->sym;
    unsigned reg = sym->reg;
    tagNCOLLIFETIME *gap;
    unsigned gapEnd;
    unsigned gapStart;
    unsigned savedLast = last;
    tagNCOLREGION *found = NColSearchForRegionWithGap(first, last, reg, bv, &gap, &gapStart, &gapEnd, sym);
    if (!found)
        return 0;
    NColAdjustWindow(&first, &last, gapStart, gapEnd);
    tagSYM *avail = 0;
    if (flag || (tls_8.blockOf[last] != tls_8.blockOf[savedLast] && NColUsesInWindow(region, first, last))) {
        NColSubtractWindowFromRegion(gap, found, life, first, &last);
        avail = found->reg;
        NColAddWindowToRegAvail(avail, first, last);
        NColNewTupleRangesFromWindow(first, last, life, region, out);
        if (((unsigned short)avail->bits & 0xfff) != reg)
            avail = NColDesiredReg(avail, reg, bv);
    }
    return avail;
}
