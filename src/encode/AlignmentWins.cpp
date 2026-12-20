// Encoder: alignment heuristic over a tuple chain.
// Declared locally: only the fields this function reads.
class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d
    char pad_e[0x16];                               // 0x0e
    unsigned char size;                             // 0x24
};

// @ 0x101965f0 open 89% regalloc: total/count are kept in stack slots (ebp-8/-4) with count in ecx and a in ebx in the original; build puts a in ecx, spills a and total and sinks the zero inits past the a>8 test
int __fastcall AlignmentWins(Tuple *t, int a)
{
    int total = 0;
    int count = 0;
    int n = 0;
    if (a > 8)
        return 1;
    t = t->next;
    while (t) {
        if ((t->flags & 1) && t->size) {
            int s = t->size;
            total += s;
            a += s;
            if (total > 16)
                break;
            count++;
            if (a <= 16)
                n++;
        }
        if (((1 << t->kind) & 0xa0000) || t->kind == 14 || t->kind == 15)
            break;
        t = t->next;
        if (total >= 16)
            break;
    }
    if (count > n)
        return n < 5;
    return 0;
}
