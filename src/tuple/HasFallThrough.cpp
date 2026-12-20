class Tuple {
public:
    char field_0[8];
    unsigned opcode;
    unsigned char kind;
    char field_d[0x2f];
    int field_3c;
    static int __fastcall HasFallThrough(Tuple *t);
};

extern __declspec(thread) int tls_dd28;

// @ 0x10106390 open 86% schedule: block order differs (original puts the kind==0x11 block after the tls/0xf tail, profile-driven); logic matches
int __fastcall Tuple::HasFallThrough(Tuple *t)
{
    unsigned char k = t->kind;
    if (k == 0x11) {
        if (t->field_3c)
            return 1;
        unsigned op = t->opcode;
        if (op == 0x54d)
            return 1;
        if (op <= 0x5bb)
            return 0;
        if (op == 0x627 || op >= 0x71d || op == 0x63f || op == 0x6ae || op == 0x6af)
            return 0;
        return 1;
    }
    if (k != 0x13 && (tls_dd28 || k != 0xf))
        return 1;
    return 0;
}
