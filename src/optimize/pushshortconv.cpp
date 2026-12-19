// Recursively pushes short-conversion operations down through operand trees.
class Tuple {
public:
    int pad_00;
    Tuple *next;        // 0x04
    int opcode;         // 0x08
    unsigned char kind; // 0x0c
    char pad_0d[0x23];
    Tuple *srcs;        // 0x30
};

Tuple *__fastcall OptPushShortConvert(Tuple *t, Tuple *parent);

// @ 0x101b07d0 open 86% frame: whole body; original reserves a dead push ecx/pop ecx slot, saves edi at entry, and places the recursive call block at the end
Tuple *__fastcall OptPushShortConvertWayDown(Tuple *t, Tuple *parent)
{
    Tuple *res = OptPushShortConvert(t, parent);
    if ((1 << res->kind) & 0xffe) {
        for (Tuple *s = res->srcs; s; ) {
            Tuple *next = s->next;
            if (s->opcode == 0x514)
                OptPushShortConvertWayDown(s, res);
            s = next;
        }
    }
    return res;
}
