class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };

struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;             // 0x20
    char field_24[0x5c];
    tagSYMBOL *next;            // 0x80
    tagSYMBOL **prevLink;       // 0x84
};
struct tagMOD {
    char field_0[0x24];
    void *field_24;
    char field_28[0x360];
    unsigned char flags388;     // 0x388
};
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Eentry_list;
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;
void __fastcall SsrSortInitializerEvalOrder(tagSYMBOL *head, tagSYMBOL *rest);

// @ 0x100f27e0 open 92% layout: profile block order (epilogue inline, unlink block cold); also cmp [mod+0x24] uses ebx not esi
void __fastcall SsrOrderInitializer()
{
    tagSYMBOL *head = 0;
    tagSYMBOL *tail = 0;
    tagSYMBOL *prev = 0;
    if (!Eentry_list.value || (ModListHead.value->flags388 & 4) || !ModListHead.value->field_24)
        return;
    tagSYMBOL **link = &Eentry_list.value;
    for (tagSYMBOL *sym = *link; sym; sym = *link) {
        if (sym->flags & 0x400000) {
            // move the symbol from the entry list to the end of the new list
            tagSYMBOL *after = sym->next;
            *link = after;
            if (after)
                after->prevLink = link;
            if (tail) {
                tail->next = sym;
                sym->prevLink = &tail->next;
            } else {
                head = sym;
                sym->prevLink = &head;
            }
            tail = sym;
            sym->next = 0;
        } else {
            link = &sym->next;
            prev = sym;
        }
    }
    SsrSortInitializerEvalOrder(head, prev);
}
