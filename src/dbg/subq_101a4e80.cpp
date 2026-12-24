// build: /GS /Ob1 /EHs-c- /Oi
// @ 0x101a4e80 open 93% other: with frame align on and conv of db_numeric dead=0 what is left is the address of the value, which the original computes once into edx with no test (c2 folds it into every load unless it has two assignments; __assume, accessors, volatile, barriers, copy loops, struct copies and copyprop off do not stop that), number in edi:esi for esi:edi, and block order
// DebugInfoClasses::DebugSSymbols::db_constant(tagSYMBOL *): S_CONSTANT (0x1107) record:
// length, type, the numeric leaf of the value and the name.
#include "record_layout.h"
#include <string.h>

struct tagSYMBOL {
    char field_0[0x2c];
    unsigned long typeIndex;
    char field_30[0x38];
    signed char value[8];           // +0x68: 1, 2, 4 or 8 bytes, not aligned
    short valueSize;                // +0x70
};
char *und_name_aux(tagSYMBOL *, int, int);
extern const unsigned short g_100278d8[];
__declspec(noreturn) void assert(const unsigned short *, int);

union ConstantValue {
    __int64 whole;
    signed char bytes[8];
    short word;
    long dword;
};

namespace DebugInfoClasses {
void DebugSSymbols::db_constant(tagSYMBOL *symbol)
{
    ConstantValue value = { 0 };
    __int64 number;
    char leaf[0x100];
    // The original keeps this address in edx for all four cases. With one assignment c2 folds it into each load;
    // the null test keeps it, and is itself not in the original.
    const signed char *bytes = 0;
    if (symbol)
        bytes = symbol->value;

    switch (symbol->valueSize) {
    case 1:
        value.bytes[0] = bytes[0];
        number = value.bytes[0];
        break;
    case 2:
        value.bytes[0] = bytes[0];
        value.bytes[1] = bytes[1];
        number = value.word;
        break;
    case 4:
        value.bytes[0] = bytes[0];
        value.bytes[1] = bytes[1];
        value.bytes[2] = bytes[2];
        value.bytes[3] = bytes[3];
        number = value.dword;
        break;
    case 8:
        value.bytes[0] = bytes[0];
        value.bytes[1] = bytes[1];
        value.bytes[2] = bytes[2];
        value.bytes[3] = bytes[3];
        value.bytes[4] = bytes[4];
        value.bytes[5] = bytes[5];
        value.bytes[6] = bytes[6];
        value.bytes[7] = bytes[7];
        number = value.whole;
        break;
    default:
        assert(g_100278d8, 0xc2f);
    }

    const char *name = und_name_aux(symbol, 0, 1);
    unsigned nameLength = strlen(name) + 1;
    int leafLength = db_numeric(leaf, number);
    this->bytes.AppendWord(nameLength + leafLength + 6);
    this->bytes.AppendWord(0x1107);
    this->bytes.AppendDWord(symbol->typeIndex);
    this->bytes.Append((const unsigned char *)leaf, leafLength);
    this->bytes.Append((const unsigned char *)name, nameLength);
}
}
