#include "fleet/pogo_s021.h"

// @ 0x10207440 exact
void __fastcall PogoSetDontExpandIntrin(tagFUNC *func)
{
    struct ProbeList {
        ProbeList *next;
        char pad_4[0x18];
        Tuple *first;
        Tuple *end;
        char pad_24[0xac];
        __int64 count;
    };
    struct ProbeFuncData {
        ProbeList *list;
    };
    // Binding a reference to the list-head slot keeps the loop's initial
    // null test, which the original has.
    ProbeList *&list = ((ProbeFuncData *)func->graph)->list;
    __int64 threshold = list->count / 100;
    for (ProbeList *node = list; node; node = node->next) {
        if (node->count < threshold) {
            for (Tuple *t = node->first->next; t != node->end; t = t->next) {
                if (t->kind != 0x12)
                    continue;
                if (!t->field_28)
                    continue;
                *(unsigned char *)((char *)t->field_28 + 0x4a) |= 8;
            }
        }
    }
}
