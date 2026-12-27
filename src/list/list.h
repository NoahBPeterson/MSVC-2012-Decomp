// Shared declarations for the listing code (list.obj).
#pragma once
#include "tuple.h"

struct tagSYMBOL;
struct TagModule {
    char field_0[0x394];
    int field_394;
};
struct tagFUNC;
struct tagBLOCK;
struct tagMOD;
struct initil;

// The compiler's thread-local listing state.  Named fields keep the offsets the disassembly shows.
struct LiState {
    char field_0[0x850];
    TagModule *module;                              // 0x850
    char field_854[0x30];
    void *listingFile;                              // 0x884
    int field_888;
    int field_88c;
    int field_890;
    void *field_894;
    char field_898[0x8ffc];
    void *source;                                   // 0x9894
    int field_9898;
    tagSYMBOL *segment;                             // 0x989c
    int column;                                     // 0x98a0
    void *funcTable;                                // 0x98a4
    char field_98a8[0x442c];
    int field_dcd4;
    int field_dcd8;
    int field_dcdc;
    int field_dce0;
    char field_dce4[0x10];
    int field_dcf4;
    int field_dcf8;
    char field_dcfc[0x8];
    int field_dd04;
    int field_dd08;
    char field_dd0c[0x2a30];
    int debugFlag;                                  // 0x1073c
};

extern __declspec(thread) LiState tls_0;

// Extra thread-local fields used by the still-open functions.  These are overlaid on the same TLS block at the
// offsets the disassembly shows; a separate view keeps the matched functions' field offsets unchanged.
struct LiStateExtra {
    char field_0[0x6e0];
    int field_6e0;
    char pad_6e4[0x9880 - 0x6e4];
    int field_9880;
    void *field_9884;
    int field_9888;
    int field_988c;
    int field_9890;
    char pad_9894[0xdcb0 - 0x9894];
    int field_dcb0;
    char pad_dcb4[0x11698 - 0xdcb4];
    int field_11698;
};

int LiPrint(const char *fmt, ...);
int __fastcall LiGetSrcLine(char *buf, unsigned long line);
void __fastcall LiStartComment();
int __fastcall LiAlignToSz(char *p, int len);
int __fastcall LiPrintSegEnd(tagSYMBOL *seg, tagSYMBOL *next);
char *__fastcall LiSizeToMasmSz(int type, short size);
char *__fastcall MdGetSegName(tagSYMBOL *sym);
void __fastcall LiSetColumn(int col);
void __fastcall LiPrintFloatObject(int size, char *data, long value);
void __fastcall LiPrintInitData(char *data, int count);
void __fastcall LiPrintInitObject(initil *p);
int __fastcall LiUndnameComment(tagSYMBOL *sym, int flag);
void __cdecl assert(char *msg, int line);
char *__fastcall list_namestring(tagSYMBOL *sym);

extern const char szNewline[];
