// Finding the copies "dst = life" whose destination register could take over the lifetime's availability.
#include "tuple.h"

struct tagNCOLPHYSREGAVAILS;

// A register symbol, as the allocator reads it.
struct tagSYM {
    char pad_0[8];
    unsigned char kind;                             // 0x8: 3 = register
    char pad_9[3];
    unsigned field_c;                               // 0xc
    char pad_10[0x14];
    int start;                                      // 0x24
    int size;                                       // 0x28
};

struct NCOLUSE {
    NCOLUSE *next;
    unsigned position;                              // 0x4
};

struct tagNCOLLIFETIME {
    int field_0;
    tagSYM *sym;                                    // 0x4
    char pad_8[0x10];
    NCOLUSE *defUse;                                // 0x18 (the list this function walks)
};

struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next;
    int field_4;
    unsigned start;                                 // 0x8
    unsigned end;                                   // 0xc
};

extern __declspec(thread) unsigned *tls_f650;       // the block each tuple is in
extern __declspec(thread) Tuple **tls_f654;         // the tuple at each position

tagNCOLTUPRGN *NColFindFirstOverlappingAvailRegion(tagSYM *, unsigned, unsigned);
Tuple *__fastcall FindSrcRegInterf(Tuple *, tagSYM *);
Tuple *__fastcall FindDstRegInterf(Tuple *, tagSYM *);
int __fastcall NColCanMakeAvail(unsigned reg, unsigned flag, tagSYM *sym);
tagNCOLPHYSREGAVAILS *__fastcall NColAddToAvails(unsigned reg, unsigned a2, tagSYM *sym, tagNCOLPHYSREGAVAILS *avails);

// @ 0x100c8c80 open 95% layout: the original places the copy-opcode body right after the first range tests and reaches it again by a back jump from the computed cases; this source puts it after the merge test
tagNCOLPHYSREGAVAILS *__fastcall NColIdentifyExtraPhysAvail(tagNCOLLIFETIME *life)
{
    tagNCOLPHYSREGAVAILS *result = 0;
    tagSYM *lifeSym = life->sym;

    for (NCOLUSE *use = life->defUse; use; use = use->next) {
        unsigned usePos = use->position;
        Tuple *t = tls_f654[usePos];

        int copy = 0;
        switch ((unsigned)t->opcode) {
        case 0x13b: case 0x13c: case 0x13d:
        case 0x142: case 0x143:
        case 0x326: case 0x327:
        case 0x32a: case 0x32b:
            copy = 1;
            break;
        case 0x154: case 0x159: case 0x33e: case 0x342:
            copy = (t->type.bits & 0x1f000) == 0x5000;     // the base type is 5
            break;
        }
        if (!copy)
            continue;

        Tuple *src = t->src;
        if (src->kind != KIND_REG || src->sym != lifeSym)
            continue;
        Tuple *dst = t->dst;
        if (dst->kind != KIND_REG)
            continue;
        tagSYM *reg = dst->reg;
        if (!reg || ((tagSYM *)dst->sym)->kind != 3)
            continue;

        tagNCOLTUPRGN *rgn = NColFindFirstOverlappingAvailRegion(reg, usePos, usePos);
        if (!rgn || rgn->end != usePos)
            continue;
        unsigned dstPos = rgn->next->start;
        if (tls_f650[usePos] != tls_f650[dstPos])
            continue;
        Tuple *t2 = tls_f654[dstPos];
        if (t2->opcode == 0x577 || !(t2->flags & TUPLE_IS_INSTR))
            continue;
        if (!FindSrcRegInterf(t2, reg))
            continue;
        if (FindDstRegInterf(t2, reg))
            continue;

        // No tuple between the two may touch the register.
        Tuple *p;
        for (p = t->next; p != t2; p = p->next) {
            if (!(p->flags & TUPLE_IS_INSTR))
                continue;
            Tuple *o;
            for (o = p->dst; o; o = o->next) {
                if (o->kind != KIND_REG)
                    continue;
                if (((tagSYM *)o->sym)->field_c == (unsigned)lifeSym)
                    break;
                tagSYM *os = o->reg;
                if (!os || os->field_c != reg->field_c)
                    continue;
                if (os == reg)
                    break;
                if (os->size >= reg->start + reg->size)
                    continue;
                if (reg->size < os->start + os->size)
                    break;
            }
            if (o)
                break;
        }
        if (p != t2)
            continue;

        if (!NColCanMakeAvail(usePos, dstPos, reg))
            continue;
        result = NColAddToAvails(usePos, dstPos, reg, result);
    }
    return result;
}
