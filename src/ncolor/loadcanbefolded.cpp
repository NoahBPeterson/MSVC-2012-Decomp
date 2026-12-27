// Whether the memory source of a load lifetime can be folded across a region's defs and uses.
#include "context.h"

struct tagSYM {
    char pad_0[0xc];
    tagSYM *home;                                   // 0x0c
    char pad_10[0x20];
    unsigned char align;                            // 0x30
};

class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d
    char pad_e[0xa];
    Tuple *prev;                                    // 0x18
    char pad_1c[0x8];
    tagSYM *sym;                                    // 0x24
    char pad_28[0x8];
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    char pad_38[0x4];
    unsigned char align;                            // 0x3c

    static int __fastcall CmpLeafs(Tuple *, Tuple *);
};

struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;                        // 0x00
    unsigned num;                                   // 0x04
};

struct tagNCOLREGION {
    char pad_0[0x14];
    tagNCOLTUPNUMLIST *defs;                        // 0x14
    tagNCOLTUPNUMLIST *uses;                        // 0x18
};

struct tagNCOLLIFETIME {
    int field_0;                                    // 0x00
    tagSYM *sym;                                    // 0x04
    char pad_8[0x1c];
    int field_24;                                   // 0x24
    char pad_28[0x8];
    Tuple *loadSrc;                                 // 0x30
};

int __fastcall MscIsTupCopy(Tuple *, int);
int __fastcall NColMdCanReplaceCandWithMemWithAlignment(Tuple *, tagSYM *, int);

static __forceinline bool HasKind(Tuple *t, unsigned char expected)
{
    unsigned char k = t->kind;
    __assume(k != 0);
    return k == expected;
}

// @ 0x100cad40 forced 0,2,1,41,3,4,5,11,12,13,14,15,16,19,20,21,22,23,24,25,26,27,37,29,31,32,33,34,35,36,38,40,28,39,30,17,18~/6,7,8,9,10; shrinkwrap off; conv ?MscIsTupCopy@@YIHPAVTuple@@H@Z dead=1; spill k0x577; reg _dst$1 edx; reg _pdst$1 ecx
int __fastcall NColSourceOfLoadCanBeFolded(tagNCOLREGION *region, tagNCOLLIFETIME *life)
{
    if (life->field_24 != 0)
        return 0;
    Tuple *src = life->loadSrc;
    if (!src)
        return 0;

    int align;
    if (src->kind == 2) {
        align = src->sym->align;
    } else if (src->opcode == 0x504 || !src->src || HasKind(src->src, 7)) {
        align = 1;
    } else {
        align = src->align;
    }

    tagSYM *cand = life->sym;
    if (tagNCOLTUPNUMLIST *def = region->defs) {
        CContext *st = &tlsContext;
        for (; def; def = def->next) {
            Tuple *t = st->tuples[def->num];
            if (MscIsTupCopy(t, 0)) {
                Tuple *dst = t->dst;
                if (dst->kind == 1) {
                    Tuple *tsrc = t->src;
                    unsigned char kind = tsrc->kind;
                    if ((kind == 6 || kind == 2) && !dst->next && !Tuple::CmpLeafs(tsrc, src))
                        continue;
                }
            }
            if (!NColMdCanReplaceCandWithMemWithAlignment(t, cand, align))
                return 0;
        }
    }

    if (tagNCOLTUPNUMLIST *use = region->uses) {
        CContext *st = &tlsContext;
        for (; use; use = use->next) {
            Tuple *t = st->tuples[use->num];
            if (MscIsTupCopy(t, 0)) {
                if (HasKind(t->src, 1)) {
                    Tuple *tdst = t->dst;
                    unsigned char kind = tdst->kind;
                    if ((kind == 6 || kind == 2) && !Tuple::CmpLeafs(tdst, src)) {
                        Tuple *prev = t->prev;
                        while (prev->opcode == 0x577)
                            prev = prev->prev;
                        if (!(prev->flags & 1))
                            return 0;
                        Tuple *pdst = prev->dst;
                        if (!pdst || pdst->kind != 1 || pdst->sym->home != cand)
                            return 0;
                        continue;
                    }
                }
            }
            if (!NColMdCanReplaceCandWithMemWithAlignment(t, cand, align))
                return 0;
        }
    }

    return 1;
}
