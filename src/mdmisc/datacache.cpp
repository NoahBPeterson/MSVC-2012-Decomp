// Spreads the symbols of a list over the data cache: a symbol whose offset falls into the first line of a 64 KB block
// is moved on by a line.
struct tagSYM {
    unsigned char field_0[0x1c];
    int offset;                     // 0x1c
    unsigned char field_20[0x36 - 0x20];
    unsigned char flags;            // 0x36
};
struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYM *sym;
};

// @ 0x10191030 forced 0,10,1,2,3,4,8,9,5,6,7; copyprop L13#1 off; copyprop L12#1 off; reg cacheSize ebx
void data_cache_opt(tagSYMLIST *list)
{
    if (!list)
        return;
    if (!(list->sym->flags & 0x20))
        return;
    int cacheSize = 0x10000;
    int lineSize = 0x40;
    for (; list; list = list->next) {
        if (list->next && list->sym->offset >= 0x8000) {
            tagSYM *sym = list->next->sym;
            int offset = sym->offset;
            int distance = offset % cacheSize / 2;
            if (distance / lineSize == 0 && offset >= 0x8000)
                sym->offset = offset - distance + lineSize;
        }
    }
}
