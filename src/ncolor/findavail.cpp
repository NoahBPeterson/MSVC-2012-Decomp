// build: ltcg
// The same two-way range walk appears inline in bestcoverage.cpp.
struct tagSYM {
    char pad_0[0x20];
    unsigned index;
};
struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next, *prev;
    unsigned start, end;
};

enum { NUM_REGS = 0x16c };
struct AllocatorState {
    char pad_0[0xf648];
    unsigned *blockOf;
    char pad_f654[0x8];
    tagNCOLTUPRGN **freeRanges;
    char pad_f660[0x30];
    unsigned blockCount;
};
struct ThreadBlock {
    char pad_0[8];
    AllocatorState state;
};
__declspec(thread) ThreadBlock tls_0;
// The original reads the thread state again where one plain access would be read once. Reached through a checked pointer
// (State) a field is a value of its own beside the direct read; which read uses which form was found by comparing the code.
static __forceinline AllocatorState *State()
{
    AllocatorState *state = &tls_0.state;
    __assume(state != 0);
    return state;
}

// @ 0x100c9120 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17; speed off; counts entry=10000000 fill L5#1=41926/20921119 L19#1=6229123/158557 L21#1=2502466/3726657
tagNCOLTUPRGN *NColFindFirstOverlappingAvailRegion(tagSYM *reg, unsigned first, unsigned last)
{
    unsigned block = tls_0.state.blockOf[first];
    unsigned row = block * NUM_REGS + reg->index;
    tagNCOLTUPRGN *avail = State()->freeRanges[row];
    while (row += NUM_REGS, ++block < State()->blockCount) {
        tagNCOLTUPRGN *later = tls_0.state.freeRanges[row];
        if (later && first <= later->end) {
            if (first > (later->end + avail->start) / 2) {
                tagNCOLTUPRGN *found = 0;
                for (; later && later->end >= first; later = later->prev)
                    if (later->start <= last)
                        found = later;
                return found;
            }
            break;
        }
    }
    do {
        if (avail->start > last)
            return 0;
        if (avail->end >= first)
            return avail;
        avail = avail->next;
    } while (avail);
    return 0;
}
