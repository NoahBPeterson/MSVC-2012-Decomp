#define VV 2
// @ 0x100865c0 open 75%
struct tagBV;
struct tagBLOCK;
struct Edge { char field_0[8]; tagBLOCK *src; };
struct tagBLOCK {
    char field_0[0x10];
    tagBLOCK *post_next;
    char field_14[0x10];
    unsigned long spIn;
    char field_28[0x74];
    tagBV *dominators;
    char field_a0[0x18];
    unsigned long number;
};
struct tagFLOWGRAPH { char field_0[8]; tagBLOCK *post_first; };
struct tagFUNC { char field_0[8]; tagFLOWGRAPH *graph; };
struct tagSHRINKLOC { tagSHRINKLOC *next; tagBLOCK *block; int field_8; Edge *edge; };
struct tagSYM { char field_0[0x2c]; int field_2c; char field_30[0x34]; };
extern __declspec(thread) unsigned tls_dc50;
extern __declspec(thread) tagSYM *tls_113f4;
unsigned char FbvTestBit(tagBV *, unsigned long);
void FbvSetAll(tagBV *, unsigned long);
void FbvAnd(tagBV *, tagBV *);

static __forceinline unsigned long BitOf(unsigned long reg)
{
#if VV == 1
    unsigned long bit = 1u << (tls_113f4[reg].field_2c + (reg > 16 ? 16 : 0));
    __assume(bit != 0);
    return bit;
#elif VV == 2
    __assume(reg < 0x1000);
    unsigned long hi = reg > 16 ? 16 : 0;
    int n = tls_113f4[reg].field_2c;
    __assume(n < 32);
    return 1u << (n + hi);
#elif VV == 3
    __assume(reg < 0x1000);
    int n = tls_113f4[reg].field_2c + (reg > 16 ? 16 : 0);
    __assume(n < 32);
    return 1u << n;
#else
    int n = tls_113f4[reg].field_2c;
    if (reg > 16) n += 16;
    __assume(n < 32);
    return 1u << n;
#endif
}

int MscExpandSaveLoc(tagFUNC *func, tagBV *tmp, tagSHRINKLOC **saves, tagSHRINKLOC **restores, unsigned long reg)
{
    FbvSetAll(tmp, tls_dc50);
    tagSHRINKLOC **slot = &saves[reg];
    for (tagSHRINKLOC *p = *slot; p; p = p->next)
        FbvAnd(tmp, (p->block ? p->block : p->edge->src)->dominators);
    for (tagBLOCK *b = func->graph->post_first; b; b = b->post_next) {
        if (FbvTestBit(tmp, b->number) && !(b->spIn & BitOf(reg))) {
            b->spIn |= BitOf(reg);
            (*slot)->block = b;
            break;
        }
    }
    return 1;
}
