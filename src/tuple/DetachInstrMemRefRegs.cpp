// tuple.obj: mark the register operands of an instruction's memory references, and cut loose the marked source ones.
// Local view of Tuple: only the members this function reads are named.
class Tuple {
public:
    char field_0[4];
    Tuple *next;
    char field_8[4];
    unsigned char kind;
    char field_d[0xf];
    unsigned operandFlags;
    char field_20[0x10];
    Tuple *src;
    Tuple *dst;

    static void DetachInstrMemRefRegs(Tuple *t);
};


// @ 0x100b9780 open 77% schedule: original recomputes 1<<kind for the second test (no CSE; first test is "and eax,0x60") and splits the two loops with a shared head; mine shares the shift, gives 100 bytes vs 114 (no ebp frame).
void Tuple::DetachInstrMemRefRegs(Tuple *t)
{
    Tuple *p = t->dst, *prev = 0, *next;
    while (p) {
        unsigned m = 1 << p->kind;
        if (m & 0x60)
            p->operandFlags |= 0x8000;
        p = p->next;
    }
    p = t->src;
    while (p) {
        unsigned m = 1 << p->kind;
        next = p->next;
        if (m & 0x60)
            p->operandFlags |= 0x8000;
        if ((m & 0xffe) && (p->operandFlags & 0x80)) {
            prev->next = next;
            p->next = 0;
        } else
            prev = p;
        p = next;
    }
}
