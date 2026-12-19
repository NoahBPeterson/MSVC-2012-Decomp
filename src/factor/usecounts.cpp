// factor.obj: counting the uses of a tuple's factors.

class Tuple {
public:
    char field_0[4];
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    char field_c[0x30 - 0x0c];
    Tuple *src;                     // 0x30
};

void FactHashAdd(Tuple *t);

// Adds each factor of t to the hash; a factor whose opcode is c counts the factors of its own source instead, and
// one of opcode b recurses with 0x4f6 in place of b.
// @ 0x10189a50 open 100% frame: the original saves edi in the prologue and pops it on the null path; this build pushes it after the null test, with every option of tools/check.py --try
void FactUseCounts(Tuple *t, const unsigned long b, const unsigned long c)
{
    for (Tuple *e = t->src; e; e = e->next) {
        Tuple *f;
        if (e->opcode == c)
            f = e->src;
        else
            f = e;
        if (f->opcode != b) {
            FactHashAdd(f);
        } else {
            FactUseCounts(f, 0x4f6, c);
        }
    }
}
