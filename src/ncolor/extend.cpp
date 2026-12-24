// build: ltcg
// Can the previous assignment extend to this tuple?
#include "fleet/tuple_s003.h"

struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next, *prev;
    unsigned start, end;
};
struct tagSYM {
    unsigned short type;
    char pad_2[0xa];
    tagSYM *home;
    char pad_10[0x14];
    int size;
    int offset;
};
struct tagNCOLREGION {
    tagNCOLREGION *next;
    char pad_4[0xc];
    tagNCOLTUPRGN *ranges;
    char pad_14[8];
    tagSYM *reg;
};
struct tagBLOCK {
    char pad[0xac];
    void *loop;
};
struct ExtraAvail {
    ExtraAvail *next;
    void *instr;
    tagSYM *reg;
};
struct tagNCOLLIFETIME {
    char pad_0[8];
    tagNCOLREGION *regions;
};
struct AllocatorState {
    char pad_0[0xf644];
    tagBLOCK **blocks;
    unsigned *blockOf;
    char pad_f654[0x88];
    ExtraAvail *extra;
};
struct ThreadBlock {
    char pad_0[8];
    AllocatorState state;
};
__declspec(thread) ThreadBlock tls_0;

// The matched text is in prior.cpp. The body stands here again because the code below depends on the compiler knowing that the
// address of `start` is only written through here and kept nowhere.
static __declspec(noinline) tagNCOLREGION *NColRegionPrior(tagNCOLLIFETIME *life, unsigned limit, unsigned *bestOut)
{
    tagNCOLREGION *bestRegion = 0;
    unsigned best = 0;
    for (tagNCOLREGION *region = life->regions; region; region = region->next)
        for (tagNCOLTUPRGN *range = region->ranges; range; range = range->next)
            if (limit > range->end && range->end > best) {
                best = range->end;
                bestRegion = region;
            }
    *bestOut = best;
    return bestRegion;
}
int NColExternalFlowEntersRange(unsigned, unsigned, tagNCOLTUPRGN *);
tagNCOLTUPRGN *NColFindFirstOverlappingAvailRegion(tagSYM *, unsigned, unsigned);
int NColPhysregUseInRange(tagNCOLLIFETIME *, tagSYM *, unsigned, unsigned);

// @ 0x100c8a70 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,20,21,22,13,14,16,17,18,19,15,23; speed off; counts entry=10000000 fill L4#1=9980000/20000 L7#1=9960040/19960 L9#1=9940120/19920 L11#1=9382424/557696 L13#1=9363659/18765 L16#1=18727/9344932 L16#2=65349/9279583 L16#3=7482481/1797102 @47=7467516 @48=14965 L20#1=881/28498
int NColCanExtendAlreadyProcessed(unsigned pos, tagNCOLLIFETIME *life, Tuple *tuple, tagNCOLLIFETIME *other)
{
    unsigned start;
    tagNCOLREGION *prior = NColRegionPrior(life, pos, &start);
    if (!prior)
        return 0;
    tagSYM *reg = prior->reg;
    if (!reg)
        return 0;
    if (((unsigned short)tuple->type.bits ^ reg->type) & 0xfff)
        return 0;
    if (tls_0.state.blocks[tls_0.state.blockOf[start]]->loop != tls_0.state.blocks[tls_0.state.blockOf[pos]]->loop)
        return 0;
    if (NColExternalFlowEntersRange(start, pos, prior->ranges))
        return 0;
    tagNCOLTUPRGN *avail = NColFindFirstOverlappingAvailRegion(reg, start, pos);
    if (!avail || avail->start > start || avail->end < pos)
        return 0;
    for (ExtraAvail *a = tls_0.state.extra; a; a = a->next) {
        tagSYM *s = a->reg;
        if (reg->home != s->home)
            continue;
        if (reg != s && (reg->offset >= s->size + s->offset || s->offset >= reg->size + reg->offset))
            continue;
        return 0;
    }
    return !NColPhysregUseInRange(other, reg, start, pos);
}
