// build: ltcg
// Drop a use from the lifetime and from the first region that covers its position.
struct Range;
struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;                    // 0x0
    unsigned num;                               // 0x4
};

struct LifeRegion {
    LifeRegion *next;                           // 0x0
    char pad_4[0xc];
    Range *ranges;                              // 0x10
    char pad_14[0x4];
    tagNCOLTUPNUMLIST *uses;                    // 0x18
};

struct Range {
    Range *next;                                // 0x0
    Range *prev;
    unsigned start;                             // 0x8
    unsigned end;                               // 0xc
};

struct tagNCOLLIFETIME {
    char pad_0[0x8];
    LifeRegion *regions;                        // 0x8
    char pad_c[0xc];
    tagNCOLTUPNUMLIST *uses;                    // 0x18
    tagNCOLTUPNUMLIST *appearances;             // 0x1c
    char pad_20[0x20];
    unsigned first;                             // 0x40
};

// In the original this callee is in the same LTCG unit, so the compiler knows it leaves edx alone.
void NColRemoveFromTupList(tagNCOLTUPNUMLIST **list, unsigned position)
{
    tagNCOLTUPNUMLIST *p;
    while ((p = *list) != 0 && p->num != position)
        list = &p->next;
    *list = (*list)->next;
}

// @ 0x1009a9c0 forced 0,2,9,10,12,3,4,5,6,7,11,1,8
void NColRemoveUse(tagNCOLLIFETIME *life, unsigned point)
{
    NColRemoveFromTupList(&life->uses, point);
    NColRemoveFromTupList(&life->appearances, point);
    if (point == life->first)
        life->first = life->appearances->num;
    for (LifeRegion *r = life->regions; r; r = r->next) {
        Range *range;
        for (range = r->ranges; range; range = range->next)
            if (point >= range->start && point <= range->end)
                break;
        if (range) {
            NColRemoveFromTupList(&r->uses, point);
            return;
        }
    }
}
