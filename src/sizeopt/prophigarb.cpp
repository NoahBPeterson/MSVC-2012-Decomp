// Returns whether an instruction propagates high-half garbage from its operand.
struct OpFlags {
    char pad_00[0x39];
    unsigned char hiGarbage; // 0x39
};

struct OpWrap {
    char pad_00[0x24];
    OpFlags *flags; // 0x24
};

class Tuple {
public:
    int pad_00;
    int pad_04;
    int opcode;     // 0x08
    char pad_0c[0x28];
    OpWrap *src;    // 0x34
};

// @ 0x10142b60 forced 0,3,4,1,2
int __fastcall SzoInstrPropagatesHiGarbage(Tuple *t)
{
    switch (t->opcode) {
    case 0x510:
    case 0x515:
    case 0x516:
    case 0x52c:
    case 0x52d:
    case 0x52e:
    case 0x531:
    case 0x532:
    case 0x533:
        return t->src->flags->hiGarbage;
    case 0x530:
    case 0x534:
    case 0x537:
        return 0;
    default:
        return 0;
    }
}
