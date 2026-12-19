// Allocates and advances through a circular list of COFF relocation buffer chunks.
struct tagCOFF_RELOC {
    int count;           // 0x00
    int capacity;        // 0x04
    tagCOFF_RELOC *next; // 0x08
};

extern tagCOFF_RELOC *(__fastcall *g_103e6fb4)(int size);

// @ 0x1011e4f0 forced 0,1,8,3,4,5,7,2,6
tagCOFF_RELOC *__fastcall CoffGetNextRelocCommon(tagCOFF_RELOC *cur)
{
    if (!cur || cur->count == cur->capacity) {
        int cap = cur ? cur->capacity * 2 : 10;
        tagCOFF_RELOC *n = g_103e6fb4(cap * 10 + 12);
        n->count = 0;
        n->capacity = cap;
        if (!cur) {
            n->next = n;
        } else {
            n->next = cur->next;
            cur->next = n;
        }
        cur = n;
    }
    cur->count++;
    return cur;
}
