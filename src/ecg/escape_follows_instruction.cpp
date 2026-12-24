// Whether ECGEscapeAnalysisWalkSSAUses, its only known caller here, goes on from an instruction to its results.
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind, flags;
    char field_e[0x17];
    unsigned char field_25;
};
extern __declspec(thread) int tls_114c8;

// @ 0x1018abd0 forced 0,1,3,4,5,6,7,15,17,16,18,19/2,8,9,10,11,12,13,14
int sub_1018abd0(Tuple *t)
{
    if (!(t->flags & 1))
        return 0;
    if (t->kind == 0x15 && t->opcode == 0x555)
        return 0;
    int opcode = t->opcode;
    if (opcode == 0x54e || opcode == 0x54c || opcode == 0x547 || opcode == 0x54d)
        return 0;
    if (t->kind == 0x14 && opcode != 0x577 && opcode != 0x574 && opcode != 0x58f && opcode != 0x583
        && opcode != 0x571 && opcode != 0x56f && opcode != 0x573)
        return 0;
    if (tls_114c8 && t->field_25 == 0x12)
        return 0;
    return opcode != 0x545;
}
