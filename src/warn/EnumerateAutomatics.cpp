// Numbers the automatic variables chained from each entry of the symbol table.
struct AutoOwner {
    char field_0[0x35];
    unsigned char field_35;
};

struct AutoEntry {
    char field_0[4];
    AutoOwner *owner;
    unsigned char kind;
    char field_9[3];
    AutoEntry *self;
    AutoEntry *chain;
    char field_14[0x24];
    int number;
    char field_3c[0x64 - 0x3c];
};

struct AutoBlock {
    AutoBlock *next;
    AutoEntry *end;
    char field_8[4];
};

struct AutoTable {
    char field_0[0x10];
    AutoBlock *head;
};
extern __declspec(thread) AutoTable *tls_11534;

// @ 0x10104070 open 89% layout: the original enters the loop by a jump to its bottom test; ours tests first
unsigned long __fastcall EnumerateAutomatics(void)
{
    unsigned long count = 0;
    for (AutoBlock *b = tls_11534->head; b; b = b->next) {
        for (AutoEntry *e = (AutoEntry *)((char *)b + 0xc); e < b->end; e++) {
            if (e->kind == 0x10)
                continue;
            if ((e->self == e && !e->owner) || e->owner->field_35 || e->kind != 4) {
                for (AutoEntry *p = e; p; p = p->chain)
                    p->number = 0;
            } else {
                for (AutoEntry *p = e; p; p = p->chain)
                    p->number = ++count;
            }
        }
    }
    return count;
}
