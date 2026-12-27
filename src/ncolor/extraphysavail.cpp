// Identifying physical registers whose availability can be extended past a copy out of a candidate.
#include "tuple.h"
#include "context.h"

struct tagNCOLPHYSREGAVAILS;

enum { SYM_AUTO = 3 };                              // tagSYM::kind of a variable or temporary

struct tagSYM {
    char pad_0[8];
    unsigned char kind;                             // 0x8
    char pad_9[3];
    tagSYM *widest;                                 // 0xc
    char pad_10[0x14];
    int size;                                       // 0x24
    int offset;                                     // 0x28
};

struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;                        // 0x0
    unsigned position;                              // 0x4
};

struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next;                            // 0x0
    int field_4;                                    // 0x4
    unsigned start;                                 // 0x8
    unsigned end;                                   // 0xc
};

struct tagNCOLLIFETIME {
    int field_0;
    tagSYM *sym;                                    // 0x4
    char pad_8[0x10];
    tagNCOLTUPNUMLIST *uses;                        // 0x18
};

tagNCOLTUPRGN *NColFindFirstOverlappingAvailRegion(tagSYM *, unsigned, unsigned);
int NColCanMakeAvail(unsigned, unsigned, tagSYM *);
tagNCOLPHYSREGAVAILS *NColAddToAvails(unsigned, unsigned, tagSYM *, tagNCOLPHYSREGAVAILS *);

// ncolormd.obj's NColMdIsCopyInstr (0x10069170, copy.cpp), which the original has inlined.
static __forceinline int IsCopyInstr(Tuple *t)
{
    switch ((unsigned)t->opcode) {
    case 0x13b:
    case 0x13c:
    case 0x13d:
    case 0x142:
    case 0x143:
    case 0x326:
    case 0x327:
    case 0x32a:
    case 0x32b:
        return 1;
    case 0x154:
    case 0x159:
    case 0x33e:
    case 0x342:
        return (t->type.bits & 0x1f000) == 0x5000;
    default:
        return 0;
    }
}

// @ 0x100c8c80 forced 0,1,2,3,4,5,18,19,20,21,22,23,24,25,26,27,28,47,48,6,7,8,9,10,16,17,49,50,15,29,30,31,32,33,34,35,36,37,38,42,44,45,46,43~,41~,11,12,13,14,39,40; shrinkwrap off; reg _src$1 ecx; reg _dst$1 ecx; prio _pos$1 27; reg t525#3 eax; order 0 9 < 7 < 5
tagNCOLPHYSREGAVAILS *NColIdentifyExtraPhysAvail(tagNCOLLIFETIME *life)
{
    tagNCOLTUPNUMLIST *use = life->uses;
    tagSYM *sym = life->sym;
    tagNCOLPHYSREGAVAILS *avails = 0;

    for (; use; use = use->next) {
        unsigned pos = use->position;
        Tuple *t = tlsContext.tuples[pos];
        if (!IsCopyInstr(t))
            continue;
        Tuple *src = t->src;
        if (src->kind != KIND_REG || src->sym != sym)
            continue;
        Tuple *dst = t->dst;
        if (dst->kind != KIND_REG)
            continue;
        tagSYM *reg = dst->reg;
        if (!reg || dst->sym->kind != SYM_AUTO)
            continue;
        tagNCOLTUPRGN *rgn = NColFindFirstOverlappingAvailRegion(reg, pos, pos);
        if (!rgn || rgn->end != pos)
            continue;
        unsigned nextStart = rgn->next->start;
        if (tlsContext.blockOf[pos] != tlsContext.blockOf[nextStart])
            continue;
        Tuple *endTup = tlsContext.tuples[nextStart];
        if (endTup->opcode == 0x577 || !(endTup->flags & TUPLE_IS_INSTR))
            continue;
        if (!Tuple::FindSrcRegInterf(endTup, reg) || Tuple::FindDstRegInterf(endTup, reg))
            continue;

        Tuple *walk = t->next;
        for (; walk != endTup; walk = walk->next) {
            if (walk->flags & TUPLE_IS_INSTR) {
                Tuple *d;
                for (d = walk->dst; d; d = d->next) {
                    if (d->kind == KIND_REG) {
                        if (d->sym->widest == sym)
                            break;
                        tagSYM *dreg = d->reg;
                        if (dreg && dreg->widest == reg->widest &&
                            (dreg == reg || (dreg->offset < reg->size + reg->offset &&
                                             reg->offset < dreg->size + dreg->offset)))
                            break;
                    }
                }
                if (d)
                    break;
            }
        }
        if (walk != endTup)
            continue;

        if (NColCanMakeAvail(pos, nextStart, reg))
            avails = NColAddToAvails(pos, nextStart, reg, avails);
    }
    return avails;
}
