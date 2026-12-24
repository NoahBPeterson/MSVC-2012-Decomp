#include "lur.h"

extern int NoPrefetch;

struct PrefetchTls {
    char pad[0xdd08];
    int field_dd08;                                // 0xdd08
    char pad2[0x1034];
    int field_ed3c;                                // 0xed3c
    char pad3[0x2c];
    unsigned int field_ed68;                       // 0xed68
    int field_ed6c;                                // 0xed6c
    char pad4[0x19d0];
    int field_1073c;                               // 0x1073c
    char pad5[0x1cb8];
    int field_123f4;                               // 0x123f4
};
extern __declspec(thread) PrefetchTls tls_0;

void __fastcall LurInsertPrefetchsForPointers(tagLOOP *l, __int64 a, __int64 b, int flag);

// @ 0x10088650 open 81% layout: prefetch guards are profile-cold in original (moved to far block); build keeps checks inline and 64-bit a*b/limit compare shape differs
void __fastcall LurInsertPrefetchs(tagLOOP *l, __int64 a, __int64 b, __int64 c)
{
    PrefetchTls *tl = &tls_0;
    if (tl->field_123f4 != 0 || tl->field_dd08 == 0 || NoPrefetch != 0 || (l->flags_4c & 0x10))
        return;

    if (c != 0 && c < 6)
        return;
    if (tl->field_1073c == 2) {
        if (b < 6)
            return;
        if (a * b < *(__int64 *)&tl->field_ed68)
            return;
    }

    {
        tagLOOP *p = l;
        do {
            if (p->flags_4c & 1)
                return;
            p = p->next;
        } while (p);
    }

    LurInsertPrefetchsForPointers(l, a, b, (b > 200) | (c > 200));
}