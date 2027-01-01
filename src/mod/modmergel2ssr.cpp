// Merges the attributes of a symbol into the symbol of the same name that replaces it.
#include "fesymbol.h"
struct tagMOD;
struct tagSUBS { tagSYMBOL *first; };
#pragma pack(push, 1)
#pragma pack(pop)
unsigned short InterlockedSaturatedAdd16(volatile unsigned short *, unsigned short);
void ModAddCorSig(tagSYMBOL *);
char *getmem(unsigned, unsigned);
// @ 0x10120390 forced 0,3,8,12,15,32,16,19,27,1,2,4,7,9,10,11,5,6/13,14,17,18,20,21,22,23,24,25,26,28,29,30,31; reg t335 cl
void ModMergeL2Ssr(tagSYMBOL *dst, tagSYMBOL *src)
{
    if ((src->flags & 0x2000) && !(dst->flags & 0x2000))
        dst->flags |= 0x2000;
    if (dst->kind == 1) {
        if ((src->typeInfo & 0x1000) && !(dst->typeInfo & 0x1000))
            dst->typeInfo |= 0x1000;
        InterlockedSaturatedAdd16(&dst->refs_5d, src->refs_5d);
    } else if (dst->kind == 9) {
        if (src->field_4c == 0x1d && dst->field_4c != 0x1d)
            dst->field_4c = 0x1d;
    }
    if ((src->flags & 0x2000000) && dst->module != src->module)
        ModAddCorSig(src);
    if (src->kind != 4)
        return;
    if (src->flags & 0x40000000) {
        dst->flags |= 0x40000000;
        if (dst->typeInfo & 0x8000)
            dst->field_5c = dst->field_5c & ~0x40 | 0x800000;
    }
    if (src->typeInfo & 0x20000) {
        tagSYMBOL *s = src->subs->first;
        if (s) {
            s->subs->first = dst;
            if ((s->typeInfo & 0x8000) && s->sub92 == src)
                s->sub92 = dst;
            if (!dst->subs) {
                dst->subs = (tagSUBS *)getmem(4, 0x1d);
                dst->subs->first = s;
            }
        }
    }
    if (src->subs) {
        tagSYMBOL *s = src->subs->first;
        if (s) {
            if (!s->subs)
                s->subs = (tagSUBS *)getmem(4, 0x1d);
            s->subs->first = dst;
        }
    }
}
