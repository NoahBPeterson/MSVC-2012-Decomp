// The first and last parts of a block can belong to different clusters.
struct tagNCOLCLUSTER {
    tagNCOLCLUSTER *next;
    unsigned id;
    unsigned first, last;
    unsigned start, end;
    unsigned field_18, field_1c;
};
struct ClusterSlot {
    unsigned first, last;
    unsigned start, end;
    char pad_10[8];
};
struct BlockData {
    char pad_0[0x24];
    unsigned start;
    char pad_28[0xc];
};
struct AllocatorTls {
    char pad_0[0xf648];
    BlockData *data;
    char pad_f64c[0xf680 - 0xf64c];
    ClusterSlot *slots;
};
__declspec(thread) AllocatorTls tls_0;

// @ 0x10188ac0 forced speed off; counts entry=1000 L18#1=1/99 L19#1=99/1 L21#1=55/45 fill; cse L0#4 off; reg t325 ecx; swap 83; swap 84; prio t348 last; prio t334 last; prio _replacement$1 last; prio t336 last
tagNCOLCLUSTER *NColMergeClusters(tagNCOLCLUSTER *head, tagNCOLCLUSTER *dest,
                                  unsigned block, int atStart)
{
    unsigned id = atStart ? tls_0.slots[block].first : tls_0.slots[block].last;
    tagNCOLCLUSTER *prev = 0;
    tagNCOLCLUSTER *src = head;
    while (src->id != id) {
        prev = src;
        src = src->next;
    }
    if (prev)
        prev->next = src->next;
    else
        head = src->next;

    dest->field_18 += src->field_18;
    unsigned first = src->first;
    unsigned last = src->last;
    unsigned replacement = dest->id;
    for (unsigned i = first; i <= last; ++i) {
        if (tls_0.slots[i].first == id)
            tls_0.slots[i].first = replacement;
        if (tls_0.slots[i].last == id)
            tls_0.slots[i].last = replacement;
    }
    if (first < dest->first)
        dest->first = first;
    if (last > dest->last)
        dest->last = last;
    dest->field_1c += src->field_1c;
    return head;
}
