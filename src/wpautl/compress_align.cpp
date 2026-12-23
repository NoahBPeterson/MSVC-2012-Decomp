// build: ltcg
struct Alignment {
    unsigned char index;
    unsigned char alignment;
};
struct tagCALLGRAPHNODE {
    char field_0[0x30];
    Alignment *alignments;
};
__declspec(noinline) long log2(unsigned long n)
{
    long result = 0;
    while (n >>= 1)
        ++result;
    return result;
}
char *getmem(unsigned, unsigned);
// PpSsaMovIndir also calls log2, with a 16-byte alignment limit.
// Both sizes keep the linked helper from specializing on 64.
unsigned PpClampAlignment(unsigned alignment)
{
    unsigned limit = (unsigned char)(log2(16) + 1);
    return alignment > limit ? alignment : limit;
}

// @ 0x1013bbc0 forced 0,1,19,20,2,3,4,6,8,9,10,11,12,13,14,17,18,15,16,5,7; shrinkwrap off; reg node edi; reg in esi
void WpaCompressMemRefAlignParamInfo(tagCALLGRAPHNODE *node)
{
    Alignment *in = node->alignments;
    if (!in)
        return;
    unsigned char count = 0;
    for (unsigned char i = 0; in[i].index; ++i) {
        if (in[i].index == 0xff)
            continue;
        unsigned char value = in[i].alignment;
        if (value <= 1) {
            in[i].index = 0xff;
            continue;
        }
        unsigned char limit = (unsigned char)(log2(64) + 1);
        if (value > limit)
            in[i].alignment = limit;
        ++count;
    }
    if (!count) {
        node->alignments = 0;
        return;
    }
    unsigned char used = 0;
    Alignment *out = (Alignment *)getmem(5, (count + 1) * sizeof(Alignment));
    for (unsigned char i = 0; in[i].index; ++i) {
        if (in[i].index != 0xff) {
            out[used++] = in[i];
            if (used == count)
                break;
        }
    }
    out[count].index = 0;
    node->alignments = out;
}
