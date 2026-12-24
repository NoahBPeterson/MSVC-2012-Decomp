// For each address in the value table, the set of the symbols that are read or written through it.
#include "pool.h"
#include <map>

enum tagMEMPOOL { MP_INDIR = 13 };
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;      // the number of the first bit, a multiple of 64
    unsigned __int64 bits;       // 0x4
    tagSBV *next;                // 0xc
};
#pragma pack(pop)
struct tagBV {
    tagSBV *head;
    unsigned char pool;          // 0x4
};
struct tagSYM {
    char pad_0[0x20];
    unsigned id;                 // 0x20
};
class Tuple {
public:
    char pad_0[0x24];
    tagSYM *sym;                 // 0x24
    char pad_28[8];
    Tuple *src;                  // 0x30
};
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
tagSBV *__fastcall SbvAlloc(tagBV *bv);
extern const unsigned __int64 BIT_masks[64];

static __forceinline tagBV *NewSet(tagMEMPOOL pool)
{
    tagBV *set = BvAllocPbv(pool);
    set->pool = (unsigned char)pool;
    return set;
}

static __forceinline tagSBV *SbvGetOrAddNode(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    tagSBV **link = &bv->head;
    tagSBV *node = *link;
    while (node) {
        if (node->firstBit == first)
            return node;
        if (node->firstBit >= first)
            break;
        link = &node->next;
        node = *link;
    }
    node = SbvAlloc(bv);
    node->firstBit = first;
    node->next = *link;
    *link = node;
    return node;
}

static __forceinline void SetBit(tagBV *bv, unsigned long bit)
{
    tagSBV *node = SbvGetOrAddNode(bv, bit);
    node->bits |= BIT_masks[bit & 63];
}

class IndirMap {
public:
    void AddIndir(Tuple *t);
    typedef std::map<unsigned, tagBV *, std::less<unsigned>, UTCPoolAllocator<13, std::pair<unsigned, tagBV *> > > Table;
    Table table;
};

// Note that the symbol of `t` is reached through the address `t->src`. The library's map does all the work: find and
// the second operator[] are inlined here, the first operator[] is a call.
// @ 0x100cee50 forced 0,3,4,1,2,5,6,7,8,9,10,13,14,11,12,15,16,18,22,23,24,19,20,21/17; inline ?find@?$_Tree@V?$_Tmap_traits@IPAUtagBV@@U?$less@I@std@@V?$UTCPoolAllocator@$0N@U?$pair@IPAUtagBV@@@std@@@@$0A@@std@@@std@@QAE?AV?$_Tree_iterator@V?$_Tree_val@U?$_Tree_simple_types@U?$pair@$$CBIPAUtagBV@@@std@@@std@@@std@@@2@ABI@Z yes; inline ??A?$map@IPAUtagBV@@U?$less@I@std@@V?$UTCPoolAllocator@$0N@U?$pair@IPAUtagBV@@@std@@@@@std@@QAEAAPAUtagBV@@ABI@Z#2 yes; inline ?_Lbound@?$_Tree@V?$_Tmap_traits@IPAUtagBV@@U?$less@I@std@@V?$UTCPoolAllocator@$0N@U?$pair@IPAUtagBV@@@std@@@@$0A@@std@@@std@@IAEPAU?$_Tree_node@U?$pair@$$CBIPAUtagBV@@@std@@PAX@2@ABI@Z yes; inline ??$insert@U?$pair@IPAUtagBV@@@std@@@?$_Tree@V?$_Tmap_traits@IPAUtagBV@@U?$less@I@std@@V?$UTCPoolAllocator@$0N@U?$pair@IPAUtagBV@@@std@@@@$0A@@std@@@std@@QAE?AV?$_Tree_iterator@V?$_Tree_val@U?$_Tree_simple_types@U?$pair@$$CBIPAUtagBV@@@std@@@std@@@std@@@1@V?$_Tree_const_iterator@V?$_Tree_val@U?$_Tree_simple_types@U?$pair@$$CBIPAUtagBV@@@std@@@std@@@std@@@1@$$QAU?$pair@IPAUtagBV@@@1@@Z no; prio __Pnode$1 last; csplit @1; corder @1<@5<@0; slot @1 -4
void IndirMap::AddIndir(Tuple *t)
{
    unsigned id = t->src->sym->id;
    if (table.find(id) == table.end())
        table[id] = NewSet(MP_INDIR);
    tagSYM *sym = t->sym;
    SetBit(table[id], sym->id);
}
