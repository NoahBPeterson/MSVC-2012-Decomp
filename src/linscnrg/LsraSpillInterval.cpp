// Linear-scan allocator: split an interval, remembering the old range in a node on its list.
struct tagLSRAPRIQ;

struct LSRARANGE {
    unsigned start : 29;    // +0
    unsigned field_0b : 3;
    unsigned char kind : 3; // +4 (byte-sized unit: the original reads it with a byte load)
};

struct LSRASPILLNODE {
    unsigned field_0;       // +0
    int field_4;            // +4
    void *field_8;          // +8
    LSRASPILLNODE *next;    // +0xc
};

struct tagLSRAINTERVAL {
    int field_0;
    unsigned start : 29;    // +4
    unsigned field_4b : 3;
    unsigned char flag_lo : 2; // +8 (byte-sized unit)
    unsigned char flag_spill : 1;
    char pad_c[8]; // +0xc
    void *field_14;         // +0x14
    char pad_18[4];
    unsigned nranges;       // +0x1c
    char pad_20[4];
    LSRARANGE *ranges;      // +0x24
    LSRASPILLNODE *spills;  // +0x28
};

char *__fastcall getmem(unsigned int pool, unsigned int size);
void __fastcall LsraPriQAdd(tagLSRAPRIQ *q, tagLSRAINTERVAL *interval);

// @ 0x10196990 open 98% frame: original reserves a second (dead) 4-byte frame slot (push ecx twice) and puts the masked start of b in eax and the range pointer in esi; ours swaps them
void __fastcall LsraSpillInterval(tagLSRAINTERVAL *a, tagLSRAINTERVAL *b, tagLSRAPRIQ *q)
{
    LSRASPILLNODE *node = (LSRASPILLNODE *)getmem(8, sizeof(LSRASPILLNODE));
    node->field_0 = *((unsigned *)b + 1);
    node->field_4 = *((int *)b + 2);
    node->field_8 = a->field_14;
    node->next = a->spills;
    a->spills = node;

    unsigned i = a->nranges;
    if (i) {
        LSRARANGE *r = a->ranges;
        unsigned key = b->start;
        LSRARANGE *p = r + i;
        do {
            p--;
            i--;
            unsigned s = p->start;
            if (s >= key) {
                a->start = s;
                if (r[i].kind != 2) {
                    a->flag_lo = 0;
                    a->flag_spill = 1;
                }
                break;
            }
        } while (i);
    }
    a->field_14 = 0;
    LsraPriQAdd(q, a);
}
