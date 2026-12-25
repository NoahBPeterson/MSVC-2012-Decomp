// Orders call-graph nodes by falling dynamic instruction count, then by the two tie-breaking fields.
struct tagPGDINFO;
#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;
    struct tagSYMBOL *sym;
    char field_8[0x96];
    tagPGDINFO *pgd;                // 0x9e
    char field_a2[0x39];
    int liveInst;                   // 0xdb
    char field_df[0x1d];
    unsigned flags;                 // 0xfc
};
#pragma pack(pop)
struct tagPGDINFO {
    char field_0[0x5c];
    unsigned field_5c;
    __int64 dynInst;
    unsigned field_68;
};
// @ 0x102174b0 exact
int __cdecl FCmpNodeDynInstr(const void *a, const void *b)
{
    if (a == b)
        return 0;
    tagCALLGRAPHNODE *p = *(tagCALLGRAPHNODE *const *)a;
    tagCALLGRAPHNODE *q = *(tagCALLGRAPHNODE *const *)b;
    __assume(p != 0);               // invented: keeps `p` a value of its own, which decides the registers of a and b
    tagPGDINFO *y = q->pgd;
    tagPGDINFO *x = p->pgd;
    if (x->dynInst > y->dynInst)
        return -1;
    if (x->dynInst < y->dynInst)
        return 1;
    if (x->field_5c < y->field_5c)
        return -1;
    if (x->field_5c > y->field_5c)
        return 1;
    if (x->field_68 < y->field_68)
        return -1;
    return x->field_68 > y->field_68;
}
