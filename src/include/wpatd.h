// Whole-program analysis of virtual calls and assembly.
#pragma once
#include "fesymbol.h"

enum tagSSR_TYPE { SSR_TYPE_1 = 1 };
enum tagMEMPOOL { MEMPOOL_4 = 4 };



unsigned long __fastcall newkey();
tagSYMBOL *__fastcall newseg(const char *name, char *secname, unsigned key, int a4, int a5);
tagSYMBOL *__fastcall seginit(tagSYMBOL *seg);
tagSYMBOL *__fastcall newsym(tagSSR_TYPE type, tagMEMPOOL pool);
unsigned __fastcall SSSetKey(tagSYMBOL *sym, unsigned key);
tagSYMBOL *__fastcall symadd(tagSYMBOL *sym, int key);

void __fastcall PogoCreateVCallTableSymbol(int key);
