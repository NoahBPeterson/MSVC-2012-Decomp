// Initializes the thread-local register table for a symbol, creating one if absent.
#include "context.h"
struct tagSYM {
    char pad_00[0x30];
    tagSYM *regTable; // 0x30
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char pad_00[0xb2];
    tagSYM *regInfo; // 0xb2
};
#pragma pack(pop)

tagSYM *__fastcall RegCreateRegTable();

// @ 0x10093bb0 forced 0,2,3/1; frame align pad
void __fastcall RegInit(tagSYMBOL *sym)
{
    tagSYM *info = sym->regInfo;
    if (info)
        tlsContext.registers = info->regTable;
    else
        tlsContext.registers = RegCreateRegTable();
}
