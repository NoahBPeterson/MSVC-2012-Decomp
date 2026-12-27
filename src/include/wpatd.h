// Whole-program analysis of virtual calls and assembly.
#pragma once

enum tagSSR_TYPE { SSR_TYPE_1 = 1 };
enum tagMEMPOOL { MEMPOOL_4 = 4 };

#pragma pack(push, 1)
struct tagSYMBOL {
    void *vtable;                               // +0
    void *section;                              // +4
    char pad_8[4];
    void *seg;                                  // +0xc
    char pad_10[0xc];
    unsigned field_1c;                          // +0x1c
    unsigned field_20;                          // +0x20
    char pad_24[0x17];
    unsigned field_3b;                          // +0x3b
    unsigned char field_3f;                     // +0x3f
};
#pragma pack(pop)


unsigned long __fastcall newkey();
tagSYMBOL *__fastcall newseg(const char *name, char *secname, unsigned key, int a4, int a5);
tagSYMBOL *__fastcall seginit(tagSYMBOL *seg);
tagSYMBOL *__fastcall newsym(tagSSR_TYPE type, tagMEMPOOL pool);
unsigned __fastcall SSSetKey(tagSYMBOL *sym, unsigned key);
tagSYMBOL *__fastcall symadd(tagSYMBOL *sym, int key);

void __fastcall PogoCreateVCallTableSymbol(int key);
