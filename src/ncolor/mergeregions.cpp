// Join consecutive tuple ranges only when the next block is a control-flow successor.
struct tagBLOCK {
    tagBLOCK *next;                             // 0
};

struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next;                        // 0
    tagNCOLTUPRGN *prev;                        // 4
    unsigned start;                             // 8
    unsigned end;                               // 0xc
};

extern __declspec(thread) unsigned *tls_f650;
extern __declspec(thread) tagBLOCK **tls_f64c;
int __fastcall NColBlIsSucc(tagBLOCK *, tagBLOCK *);

// @ 0x10186af0 forced 0,1,2,3,6,7,8,9,4,5
void __fastcall NColMergeAdjacentRanges(tagNCOLTUPRGN *list)
{
    tagNCOLTUPRGN *cur = list->next;
    if (!cur)
        return;
    do {
        unsigned end = list->end;
        if (end + 1 == cur->start) {
            tagBLOCK *block = tls_f64c[tls_f650[end]];
            tagBLOCK *succ = block->next;
            if (NColBlIsSucc(succ, block)) {
                list->end = cur->end;
                list->next = cur->next;
                if (list->next)
                    list->next->prev = list;
                continue;
            }
        }
        list = cur;
    } while ((cur = list->next) != 0);
}
