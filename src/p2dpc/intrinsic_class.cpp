// Tests on the numbers of the DPC intrinsics.
class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind, flags;
    char field_e[0x48 - 0xe];
    unsigned short intrinsic;
};
struct tagINTR_INFO {
    unsigned __int64 flags;                         // bits 0..3: the class
    char field_8[0x10];
};
extern const tagINTR_INFO Intrin_attrs[];

// @ 0x102347e0 exact
extern "C" int sub_102347e0(unsigned short intrinsic)
{
    return (Intrin_attrs[intrinsic].flags & 0xf) == 9;
}

// Is this one of the three barrier intrinsics?
// @ 0x10234800 exact
extern "C" int sub_10234800(Tuple *t)
{
    int result = 0;
    if (t->kind == 0x12) {
        switch (t->intrinsic) {
        case 0x958: case 0x963: case 0x998:
            result = 1;
        }
    }
    return result;
}

// @ 0x10234870 exact
extern "C" int sub_10234870(unsigned short intrinsic)
{
    if (intrinsic == 0x985 || intrinsic == 0x985 - 0x21 || intrinsic == 0x953)
        return 1;
    return 0;
}
