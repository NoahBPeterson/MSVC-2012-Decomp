// The size and segment of a memory operand in the assembly listing: "DWORD PTR", "fs:".
#include "context.h"

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;                                   // +8
    unsigned char kind;                             // +0xc
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                                 // +0x10
    int field_14;
    Tuple *prev;
    unsigned field_18 : 10;                         // +0x1c
    unsigned segment : 3;                           // 0 without a segment prefix
};

enum { FirstSegmentRegister = 0x44 };

int __cdecl LiPrint(const char *format, ...);
char *LiSizeToMasmSz(unsigned type, int size);
int iltype(TupleType type);

extern const char *const RegName[];

// @ 0x10252750 forced frame align pad
void MdPrintPrefix(Tuple *, Tuple *operand, int size)
{
    switch (operand->opcode) {
    case 0x4fd:
        if (operand->kind != 2)
            return;
        break;
    case 0x4fc:
    case 0x4fe:
    case 0x4ff:
    case 0x500:
    case 0x501:
    case 0x504:
        break;
    default:
        return;
    }
    int type = iltype(operand->type);
    if (size != 0x20) {
        switch (type) {                             // a vector no wider than 16 bytes
        case 0x14: type = 0xd; break;
        case 0x15: type = 0x12; break;
        case 0x16: type = 0x11; break;
        }
    }
    tlsContext.column += LiPrint("%s PTR ", LiSizeToMasmSz(type, size));
    unsigned segment = operand->segment;
    if (segment)
        tlsContext.column += LiPrint("%s:", RegName[(unsigned short)(FirstSegmentRegister + segment)]);
}
