// High-zero size optimisation for a single instruction.
// @ 0x10143670 open 72%
#include "fleet/tuple_s012.h"

extern int __fastcall SzoLeafHiZero(Tuple *);

int __fastcall SzoInstrHiZero(Tuple *t)
{
    Tuple *ebx = t->src;
    int saved;
    switch (t->opcode) {
    case 0x514: {
        int leaf = SzoLeafHiZero(ebx);
        int this_size = (int)(((unsigned short)t->type.bits) & 0xfff);
        int ebx_size = (int)(((unsigned short)ebx->type.bits) & 0xfff);
        int diff = this_size - ebx_size;
        int val = leaf + diff * 8;
        saved = leaf;
        if (this_size <= ebx_size)
            return val > 0 ? val : 0;
        if ((ebx->type.bits & 0x1f000u) == 0x2000u)
            return val;
        if (leaf <= 0)
            return 0;
        return val;
    }
    case 0x531: {
        int a = SzoLeafHiZero(ebx->next);
        int b = SzoLeafHiZero(ebx);
        if (b > a) {
            b = SzoLeafHiZero(ebx);
            return b;
        }
        return a;
    }
    case 0x532: {
        int leaf = SzoLeafHiZero(ebx);
        Tuple *n = ebx->next;
        unsigned char k = n->kind;
        if (k != 7u)
            return leaf;
        if (n->field_2c < 0)
            return leaf;
        if (n->field_2c > 0)
            return leaf;
        if ((unsigned)n->field_28 < 0)
            return leaf;
        saved = n->field_2c;
        {
            int x = n->field_28;
            int s = -(x < 0);
            if (saved != s)
                return leaf;
        }
        if (leaf <= 0 && (t->type.bits & 0x1f000u) != 0x2000u)
            return leaf;
        int val = leaf + (int)n->field_28;
        int limit = (int)(((unsigned short)t->type.bits) & 0xfff) * 8;
        return val <= limit ? val : limit;
    }
    case 0x537: {
        int a = SzoLeafHiZero(ebx->next);
        int b = SzoLeafHiZero(ebx);
        if (b >= a) {
            a = SzoLeafHiZero(ebx->next);
            return a;
        }
        return b;
    }
    }
    return 0;
}
