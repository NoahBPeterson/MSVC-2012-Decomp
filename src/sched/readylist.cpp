// The ready list: nodes whose dependencies are all resolved, kept ordered by priority.
struct tagDAGNODE {
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    tagDAGNODE *next;        // 0x10
    tagDAGNODE *prev;        // 0x14
    int field_18;
    int field_1c;
    int field_20;
    int field_24;
    int field_28;
    int field_2c;
    unsigned priority;       // 0x30
    int field_34;
    unsigned short field_38; // 0x38
    unsigned short field_3a; // 0x3a
};

// The ready-list state is one TLS record: head at +0, tail at +4, count at +8.
struct ReadyListState {
    tagDAGNODE *head;   // tls_11420
    tagDAGNODE *tail;   // tls_11424
    int count;          // tls_11428
};
extern __declspec(thread) ReadyListState tls_11420;

// Take a node off the ready list, stitching its neighbours together.
// Reading the links in their branches lets c2 keep the node in esi and use
// ecx to stitch the neighbours together without register overrides.
// @ 0x100e5e40 forced 0,1,3,4,6,5,2
void SchRemoveFromReadyList(tagDAGNODE *node)
{
    --tls_11420.count;
    if (tls_11420.head == node)
        tls_11420.head = node->next;
    else
        node->prev->next = node->next;
    if (tls_11420.tail == node)
        tls_11420.tail = node->prev;
    else
        node->next->prev = node->prev;
    node->next = 0;
    node->prev = 0;
}

// Insert a node by descending priority; equal priorities are ordered by the 16-bit field at 0x3a.
// @ 0x100e5ea0 forced 0,1,2,3,4,6,7,8,10,11,12,13,5~,9
void SchAddToReadyList(tagDAGNODE *node)
{
    ++tls_11420.count;
    tagDAGNODE *cur = tls_11420.head;
    if (!cur) {
        tls_11420.tail = node;
        tls_11420.head = node;
        node->next = 0;
        node->prev = 0;
        return;
    }
    unsigned prio = node->priority;
    tagDAGNODE *ins = 0;
    do {
        if (prio > cur->priority) { ins = cur; break; }
        if (prio == cur->priority) {
            if ((unsigned short)node->field_3a < (unsigned short)cur->field_3a) { ins = cur; break; }
        }
        cur = cur->next;
    } while (cur);
    if (!ins) {
        tls_11420.tail->next = node;
        node->prev = tls_11420.tail;
        tls_11420.tail = node;
        node->next = 0;
        return;
    }
    node->next = ins;
    node->prev = ins->prev;
    if (ins->prev)
        ins->prev->next = node;
    else
        tls_11420.head = node;
    ins->prev = node;
}
