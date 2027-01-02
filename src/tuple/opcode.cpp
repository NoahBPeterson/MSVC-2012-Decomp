// Opcode classification.
#include "tuple.h"

// @ 0x101e7630 exact
unsigned char __fastcall Tuple::IsOpcodeBinary(unsigned long opcode)
{
    switch (opcode) {
    case 0x52c: case 0x52d: case 0x52e:
    case 0x530: case 0x531: case 0x532: case 0x533: case 0x534:
    case 0x535: case 0x536: case 0x537: case 0x538:
    case 0x53d:
    case 0x53f: case 0x540: case 0x541: case 0x542: case 0x543: case 0x544:
        return true;
    default:
        return false;
    }
}

// @ 0x101e7670 exact
unsigned char __fastcall Tuple::IsOpcodeUnary(unsigned long opcode)
{
    switch (opcode) {
    case 0x50d: case 0x50f: case 0x510:
    case 0x512: case 0x513: case 0x514: case 0x515:
    case 0x516: case 0x517: case 0x518: case 0x519:
    case 0x51c: case 0x51d:
    case 0x524: case 0x525:
    case 0x528: case 0x547: case 0x550: case 0x58e:
        return true;
    default:
        return false;
    }
}
