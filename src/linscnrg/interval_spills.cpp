#include "context.h"
struct tagLSRAPRIQ;
struct tagFUNC;
struct Position {
    unsigned number : 29;
    unsigned flags : 3;
};
struct Reference {
    Position position;
    unsigned char kind : 3;
};
struct Spill {
    Position position;
    unsigned flags;
    unsigned long priqIndex;
    Spill *next;
};
struct tagLSRAINTERVAL {
    void *symbol;
    Position position;
    union {
        unsigned flags;
        unsigned char lowFlags;
    };
    int field_c, field_10;
    unsigned long priqIndex;
    int field_18;
    int count;
    int field_20;
    Reference *refs;
    Spill *spills;
};
struct IntervalNode {
    char field_0[0x34];
    IntervalNode *next;
    int field_38;
    tagLSRAINTERVAL *interval;
};
char *getmem(unsigned, unsigned);
void LsraPriQAdd(tagLSRAPRIQ *, tagLSRAINTERVAL *);
void LsraInsertStores(tagLSRAINTERVAL *);
void LsraInsertReloads(tagLSRAINTERVAL *);
void LsraColorInterval(tagLSRAINTERVAL *);

// @ 0x10196990 forced frame align pad; speed off
void LsraSpillInterval(tagLSRAINTERVAL *victim, tagLSRAINTERVAL *current, tagLSRAPRIQ *q)
{
    Spill *spill = (Spill *)getmem(8, sizeof(Spill));
    spill->position = current->position;
    spill->flags = current->flags;
    spill->priqIndex = victim->priqIndex;
    spill->next = victim->spills;
    victim->spills = spill;
    for (int i = victim->count; i; ) {
        --i;
        unsigned number = victim->refs[i].position.number;
        if (number >= current->position.number) {
            victim->position.number = number;
            if (victim->refs[i].kind != 2)
                victim->lowFlags = (victim->lowFlags & ~3) | 4;
            break;
        }
    }
    victim->priqIndex = 0;
    LsraPriQAdd(q, victim);
}

// @ 0x101474a0 forced 0,5,1,2,4,6,11,7,8,10,12,16,13,14,15,17,3,9
void LsraAssignRegsAndSpills(tagFUNC *)
{
    for (IntervalNode *p = tlsContext.tls_ed48; p; p = p->next)
        if (!p->interval->field_18 && p->interval->spills)
            LsraInsertStores(p->interval);
    for (IntervalNode *p = tlsContext.tls_ed48; p; p = p->next)
        if (!p->interval->field_18 && p->interval->spills)
            LsraInsertReloads(p->interval);
    for (IntervalNode *p = tlsContext.tls_ed48; p; p = p->next)
        if (!p->interval->field_18)
            LsraColorInterval(p->interval);
}
