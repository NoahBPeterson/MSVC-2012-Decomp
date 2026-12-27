// build: /GS /Ob1 /EHs-c- /Oi /Zc:wchar_t-
// @ 0x101a4e80 forced 0,1,7,9,10,11,12,2,6,3,5,8/4; frame align on; conv ?db_numeric@DebugSSymbols@DebugInfoClasses@@AAEHPAD_J@Z dead=0; reg _number$1 edi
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
    // The original keeps this address in edx for all four cases: a pointer that is stepped. With one assignment c2
    // folds it into each load.
    const signed char *bytes = symbol->value;
    switch (symbol->valueSize) {
    case 1:
        value.bytes[0] = *bytes;
        number = value.bytes[0];
        break;
    case 2:
        value.bytes[0] = *bytes++;
        value.bytes[1] = *bytes;
        number = value.word;
        break;
    case 4:
        value.bytes[0] = *bytes++;
        value.bytes[1] = *bytes++;
        value.bytes[2] = *bytes++;
        value.bytes[3] = *bytes;
        number = value.dword;
        break;
    case 8:
        value.bytes[0] = *bytes++;
        value.bytes[1] = *bytes++;
        value.bytes[2] = *bytes++;
        value.bytes[3] = *bytes++;
        value.bytes[4] = *bytes++;
        value.bytes[5] = *bytes++;
        value.bytes[6] = *bytes++;
        value.bytes[7] = *bytes;
        number = value.whole;
        break;
    default:
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\dbg.cpp", 0xc2f);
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
