// Branch prediction guard heuristic.
struct tagBLOCK;

class Tuple {
public:
    char pad_00[0x04];
    tagBLOCK *target;      // 0x04
    unsigned opcode;       // 0x08
    unsigned char kind;    // 0x0c
    unsigned char flags;   // 0x0d
    char pad_0e[0x0a];
    Tuple *prev;           // 0x18
    char pad_1c[0x14];
    Tuple *src;            // 0x30
    char pad_34[0x08];
    Tuple *dst;            // 0x3c
};

struct tagBLOCK {
    char pad_00[0x20];
    Tuple *last;           // 0x20
    Tuple *first;          // 0x24
};

extern const unsigned long long Opcode_dope[];

// @ 0x100831d0 open 67% layout: whole body; original uses two signed/unsigned comparisons for the opcode range instead of range-fold and keeps dead Opcode_dope mask test before returning -1
int __fastcall BpGuardHeuristic(tagBLOCK *b1, tagBLOCK *b2, tagBLOCK *b3)
{
    Tuple *t = b1->last->prev;
    if (t->kind != 0x11)
        return -1;
    if (!t->dst) {
        unsigned op = t->opcode;
        if (op != 0x54d && (op <= 0x5bb || op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af))
            return -1;
    }
    if (t->flags & 8)
        return -1;
    unsigned op2 = t->src->target->first->prev->opcode;
    if (!op2)
        return -1;
    if (op2 < 0x4f5) {
        if (Opcode_dope[op2] & 0x80000000u)
            return -1;
        return -1;
    }
    (void)b2;
    (void)b3;
    return -1;
}
