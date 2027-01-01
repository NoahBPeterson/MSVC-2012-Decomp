// Initializes the thread-local register table for a symbol, creating one if absent.
#include "fesymbol.h"
#include "symbol.h"
#include "context.h"

#pragma pack(push, 1)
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
