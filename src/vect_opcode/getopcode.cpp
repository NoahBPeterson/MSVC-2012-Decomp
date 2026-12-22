// Gives the vector opcode that implements a scalar math intrinsic, or the plain call opcode when there is none.
struct tagMOD {
    char field_0[0x398];
    unsigned flags;
};
extern __declspec(thread) tagMOD *tls_850;
class VectorOpcodeTable {
public:
    static unsigned long GetOpcode(unsigned short intrinsic);
};
// @ 0x10177650 forced 0,1,2,3,4,5,6,9,10,34,44,45,46,47,50,51,8,7,11,12,13,14,15,21,16,17,18,19,48,25,26,32,24,20,27,28,29,30,22,23,35,36,37,42,33,31,38,41,39,40,43,49
unsigned long VectorOpcodeTable::GetOpcode(unsigned short intrinsic)
{
    switch (intrinsic) {
    case 0xd:
    case 0xe:
    case 0xf:
    case 0x10:
    case 0x11:
    case 0x32f:
        return 0x56a;
    case 0x5c:
    case 0x5d:
    case 0xe6:
        return 0x559;
    }
    if (tls_850->flags & 0x200000)
        return 0x4f6;
    switch (intrinsic) {
    case 0x17:
    case 0x18:
        return 0x535;
    case 0x60:
    case 0x61:
        return 0x568;
    case 0x64:
    case 0x65:
        return 0x566;
    case 0x68:
    case 0x69:
        return 0x567;
    case 0x6a:
    case 0x6b:
        return 0x55c;
    case 0x6e:
    case 0x6f:
        return 0x55d;
    case 0x72:
    case 0x73:
        return 0x55e;
    case 0x7e:
    case 0x7f:
        return 0x55f;
    case 0x80:
    case 0x81:
        return 0x560;
    case 0x82:
    case 0x83:
        return 0x561;
    case 0x84:
    case 0x85:
        return 0x562;
    case 0x86:
    case 0x87:
        return 0x563;
    case 0x88:
    case 0x89:
        return 0x564;
    case 0x8a:
    case 0x8b:
        return 0x565;
    case 0xae:
    case 0x150:
        return 0x569;
    }
    return 0x4f6;
}
