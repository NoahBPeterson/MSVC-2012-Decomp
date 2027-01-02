// Deciding whether a DLL-imported inlinee can be inlined.
#include "fleet/tuple_s012.h"

struct tagMOD;
struct tagSYMLIST;
struct tagIMPORTINFO;

#include "fesymbol.h"

#pragma pack(push, 1)
struct tagIMPORTINFO {
    char pad_0[0xc];
    tagSYMLIST *field_c;
    char pad_10[4];
    tagSYMLIST *field_14;
    char pad_18[0xe4];
    int field_fc;
};
#pragma pack(pop)

struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *field_4;
    char pad_8[2];
    unsigned char field_a;
    char pad_b[1];
    tagSYMLIST *field_c;
    char pad_10[4];
    unsigned char field_14;
};

extern tagSYMBOL *__fastcall symlook(unsigned long key, tagMOD *mod);

static __forceinline int IsInlinee(tagSYMBOL *s)
{
    int bit = ((unsigned)s->field_3b_int >> 10) & 1;    // kept in a local, or the shift becomes a test
    if (!bit)
        return 0;
    return bit;
}
// @ 0x101c9b50 forced frame align pad
int __fastcall InlCanInlineDllImport(tagSYMBOL *s, int deep)
{
    tagIMPORTINFO *p = (tagIMPORTINFO *)s->info;
    if (!IsInlinee(s))
        return 0;
    if (!(s->field_5c_int & 0x2000)) {
        if (!p || !(s->field_5c_int & 0x40) || (p->field_fc & 0x40))
            return 0;

        if (deep) {
            for (tagSYMLIST *e = p->field_c; e; e = e->next) {
                if (e->field_14 & 1)
                    return 0;
                if (!InlCanInlineDllImport(e->field_c->field_4, deep))
                    return 0;
            }
        } else {
            tagSYMLIST *e = p->field_14;
            p->field_fc = (p->field_fc & ~8) | 4;   // being looked at
            for (; e; e = e->next) {
                tagSYMBOL *q;
                if (e->field_a & 1)
                    q = e->field_4;
                else
                    q = symlook((unsigned long)e->field_4, s->module);
                if (!q)
                    break;
                if (q->field_34 != 4) {
                    if (!(q->field_3b_int & 0x400))
                        break;
                } else {
                    if (!(q->field_3b_int & 0x8000))
                        break;
                    if (!q->info || (((tagIMPORTINFO *)q->info)->field_fc & 0xc))
                        break;
                    if (!InlCanInlineDllImport(q, 0))
                        break;
                }
            }
            p->field_fc &= ~0xc;
            if (e)
                return 0;
        }
    }
    return 1;
}
