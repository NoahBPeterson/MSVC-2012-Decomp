// build: /GS
// code.obj: the size of one instruction's code.

struct tagFUNC;
class Tuple {
public:
    char field_0[8];
    unsigned long opcode;          // 0x08
};

int decode(tagFUNC *func, Tuple *t, char *buf, long, int, struct tagSYMBOL *, struct DATABUF *);
unsigned long MapOpcode(unsigned long op);

// Decodes the instruction into a scratch buffer for its size, and writes the opcode it maps to back.
// @ 0x100494b0 exact
int csize(tagFUNC *func, Tuple *t)
{
    char buf[0x48];                // the decode writes past its first four bytes
    unsigned long op = t->opcode;
    int size = decode(func, t, buf + 4, 0, 0, 0, 0);
    t->opcode = MapOpcode(op);
    return size;
}
