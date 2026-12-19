// Allocates a temporary bit vector and searches for an initial partial-inline candidate.
struct tagFUNC;
struct tagBV;
enum tagMEMPOOL { POOL_8 = 8 };

tagBV *__fastcall FbvCreate(tagMEMPOOL pool, unsigned long size);
int __fastcall PtInlFindInitialPartialInlineeAux(tagFUNC *fn, tagBV *bv, int *out);
void __fastcall BvFreePbv(tagBV *bv);

extern __declspec(thread) unsigned long tls_dc50;

// @ 0x1017fad0 exact
int __fastcall PtInlFindInitialPartialInlinee(tagFUNC *fn, int *out)
{
    tagBV *bv = FbvCreate(POOL_8, tls_dc50);
    int res = PtInlFindInitialPartialInlineeAux(fn, bv, out);
    BvFreePbv(bv);
    return res;
}
