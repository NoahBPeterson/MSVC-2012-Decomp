#include "staticvalue.h"

struct tagSYMBOL;
struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *symbol;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0xc];
    tagSYMBOL *segment;
    char field_10[0x10];
    unsigned flags;
    char field_24[0x17];
    unsigned attributes;
    char field_3f[8];
    tagSYMLIST *pending;
    char field_4b;
    unsigned char kind;
};
#pragma pack(pop)
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> NoDataSort;
extern AccessControlled<unsigned, ValidateNoWorkerWrite> DataSortLow, DataSortHigh;
extern AccessControlled<tagSYMLIST *, ValidateNoWorkerWrite> ToBeAllocatedSegs;
tagSYMBOL *MdmGetShortSegment(tagSYMBOL *, tagSYMBOL *);
void allocate(tagSYMBOL *);
char *getmem(unsigned, unsigned);

// @ 0x10064d20 forced 0,2,3,4,5,6,7,8,10,11,12,13,14,15,16,9~,1; reg ?g_10304038@?1??MscSortSsr@@YIHPAUtagSYMBOL@@H@Z@4V?$StaticValue@I@@A$1 esi
int MscSortSsr(tagSYMBOL *sym, int advance)
{
    unsigned index;
    static StaticValue<unsigned> g_10304038;
    index = g_10304038.value + 1;
    if (advance)
        g_10304038.value = index;
    tagSYMBOL *segment = sym->segment;
    unsigned char kind = segment->kind;
    if (kind == 0x1d || (sym->flags & 0x400000) || kind == 14 ||
        ((sym->flags & 0x20) && kind == 11))
        return 0;
    if (!MdmGetShortSegment(sym, segment) &&
        (NoDataSort.value || index > DataSortHigh.value || index < DataSortLow.value))
        return 0;
    return 1;
}

static __forceinline void prepend(tagSYMLIST *&list, tagSYMBOL *symbol)
{
    tagSYMLIST *node = (tagSYMLIST *)getmem(40, sizeof(tagSYMLIST));
    node->symbol = symbol;
    node->next = list;
    list = node;
}

// @ 0x10064cb0 forced frame align pad
void MscAddToSegment(tagSYMBOL *sym)
{
    if (MscSortSsr(sym, 1)) {
        tagSYMBOL *segment = sym->segment;
        if (!segment->pending)
            prepend(ToBeAllocatedSegs.value, segment);
        prepend(segment->pending, sym);
    } else if ((sym->attributes & 0x1e0) != 0x60) {
        allocate(sym);
    }
}
