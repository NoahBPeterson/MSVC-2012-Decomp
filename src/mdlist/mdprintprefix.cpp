// The size and segment of a memory operand in the assembly listing: "DWORD PTR", "fs:".
#include "context.h"
#include "tuple.h"

enum { FirstSegmentRegister = 0x44 };

int __cdecl LiPrint(const char *format, ...);
char *LiSizeToMasmSz(unsigned type, int size);
int iltype(TupleType type);

extern const char *const RegName[];

// @ 0x10252750 forced frame align pad
void MdPrintPrefix(Tuple *, Tuple *operand, int size)
{
    switch (operand->opcode_u32) {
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
    unsigned segment = operand->segmentPrefix;
    if (segment)
        tlsContext.column += LiPrint("%s:", RegName[(unsigned short)(FirstSegmentRegister + segment)]);
}
