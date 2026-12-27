// Adding symbol references and definitions to the scheduler's DAG.
#include "context.h"
struct tagSYM;
struct tagDAGNODE;

struct tagDAGSYMLIST {
    tagSYM *sym;                         // 0
    tagDAGNODE *node;                    // 4
    tagDAGSYMLIST *next;                 // 8
};

tagDAGSYMLIST *__fastcall DagGetSymListNode();

char *__fastcall getmem(unsigned pool, unsigned size);

void __fastcall DagAddSymDef(tagSYM *sym, tagDAGNODE *node);
void __fastcall DagAddSymRef(tagSYM *sym, tagDAGNODE *node);

// Record that a node defines a symbol: push it on the front of the definition list.
// @ 0x101966d0 exact
void __fastcall DagAddSymDef(tagSYM *sym, tagDAGNODE *node)
{
    tagDAGSYMLIST **head = &tlsContext.tls_da60;
    tagDAGSYMLIST *entry = DagGetSymListNode();
    entry->next = *head;
    *head = entry;
    entry->node = node;
    entry->sym = sym;
}

// Record that a node references a symbol: push it on the front of the reference list.
// @ 0x10196710 exact
void __fastcall DagAddSymRef(tagSYM *sym, tagDAGNODE *node)
{
    tagDAGSYMLIST **head = &tlsContext.references;
    tagDAGSYMLIST *entry = DagGetSymListNode();
    entry->next = *head;
    *head = entry;
    entry->node = node;
    entry->sym = sym;
}

// Take a DAGSYMLIST from the free list, or allocate one.
// @ 0x10196750 forced 0,1,3,2
tagDAGSYMLIST *__fastcall DagGetSymListNode()
{
    tagDAGSYMLIST *head = tlsContext.freeDagSyms;
    tagDAGSYMLIST *entry;
    if (head) {
        entry = head;
        tlsContext.freeDagSyms = entry->next;
    } else {
        entry = (tagDAGSYMLIST *)getmem(5, 0xc);
    }
    entry->next = 0;
    return entry;
}
