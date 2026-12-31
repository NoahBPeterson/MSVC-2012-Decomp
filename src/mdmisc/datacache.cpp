// Spreads the symbols of a list over the data cache: a symbol whose offset falls into the first line of a 64 KB block
// is moved on by a line.
#include "symbol.h"
struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYM *sym;
};

// @ 0x10191030 forced 0,10,1,2,3,4,8,9,5,6,7; copyprop L13#1 off; copyprop L12#1 off; reg cacheSize ebx
void data_cache_opt(tagSYMLIST *list)
{
    if (!list)
        return;
    if (!(list->sym->flags_36 & 0x20))
        return;
    int cacheSize = 0x10000;
    int lineSize = 0x40;
    for (; list; list = list->next) {
        if (list->next && list->sym->offset_1c >= 0x8000) {
            tagSYM *sym = list->next->sym;
            int offset = sym->offset_1c;
            int distance = offset % cacheSize / 2;
            if (distance / lineSize == 0 && offset >= 0x8000)
                sym->offset_1c = offset - distance + lineSize;
        }
    }
}
