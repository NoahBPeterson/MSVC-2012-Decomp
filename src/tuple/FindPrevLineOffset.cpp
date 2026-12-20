// Source line of the nearest earlier tuple that carries a different line.
// Local Tuple layout: the shared headers do not declare FindPrevLineOffset.

class Tuple {
public:
    void *vtable;             // 0x00
    Tuple *next;              // 0x04
    int opcode;               // 0x08
    unsigned char kind;       // 0x0c
    unsigned char flags;      // 0x0d
    unsigned char field_e;    // 0x0e
    unsigned char condition;  // 0x0f
    unsigned bits;            // 0x10
    int field_14;             // 0x14
    Tuple *prev;              // 0x18
    void *block;              // 0x1c
    unsigned short line;      // 0x20

    static Tuple *__fastcall FindPrevLabelOrInstr(Tuple *t);
    static unsigned long __fastcall FindPrevLineOffset(Tuple *t);
};

// @ 0x101a21f0 open 95% schedule: same instructions and registers; the original places the early returns and the loop step blocks differently (profile block order).
unsigned long __fastcall Tuple::FindPrevLineOffset(Tuple *t)
{
    unsigned short line = t->line;
    if (line) {
        Tuple *p = FindPrevLabelOrInstr(t);
        while (p) {
            if (p->opcode != 0x578)
                break;
            p = FindPrevLabelOrInstr(p);
        }
        if (p) {
            if (p->kind != 0x1a) {
                if (p->flags & 1)
                    return p->line;
            } else {
                p = p->prev;
                while (p) {
                    if (p->flags & 1)
                        break;
                    unsigned short l = p->line;
                    if (l && l != line)
                        break;
                    p = p->prev;
                }
                if (p && !(p->flags & 1))
                    return p->line;
            }
        }
    }
    return line;
}
