// Target-specific scheduling: functional units, issue ports and throughput.
#include "dag.h"
#include "context.h"

class Tuple {
public:
    int field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char field_d;
    unsigned char field_e;
    unsigned char field_f;
    int field_10;
    int field_14;
    Tuple *prev;
    void *field_1c;
    int field_20;
    int field_24;
};

// Is a functional unit available at the current cycle?
// @ 0x10253ca0 exact
int SchmdFuncUnitAvailable(int unit)
{
    short *p = &((short *)tlsContext.functionalUnits)[unit * 6];
    return *(int *)(p + 4) < p[0];
}

int SchmdDagIssuePort(tagDAGNODE *node);

// Find the tail of a block, looking through a bounded number of tuples.
// @ 0x10253a70 exact
Tuple *SchmdBlockTailForPreSched(Tuple *start, Tuple *second)
{
    Tuple *tail = 0;
    int count = 0;
    Tuple *t = start;
    while (t) {
        unsigned char kind = t->kind;
        switch (kind) {
        case 0x11:
            return t;
        case 0x16:
            if (t->opcode == 0x599)
                return t->prev;
            break;
        case 0x1a:
            return t;
        }
        if (count >= 0x50) {
            tail = t;
            break;
        }
        t = t->next;
        count++;
    }
    return tail;
}
