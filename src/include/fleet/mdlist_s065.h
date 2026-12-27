// src/mdlist/mdlist.h as fleet session s065 has it; files written against that version build with this one
// Shared declarations for the mdlist.obj functions.
#pragma once
#include "fleet/tuple_s065.h"

struct tagFUNC;

struct tagSYM {
    char field_0[4];
    void *field_4;
    volatile unsigned char field_8;
    unsigned char field_9;
    char field_a[2];
    tagSYM *field_c;
    char field_10[0x18];
    int field_28;
    tagSYM *field_2c;
    char field_30[6];
    unsigned char field_36;
    char field_37[1];
};

struct tagFUNC {
    tagSYM *field_0;
    char field_4[1];
};

// Only the fields read by these functions are named; the rest is padding.  The original reads an unaligned
// pointer at 0x5e, so the layout is packed.
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x3b];
    int field_3b;
    char field_3f[4];
    int field_43;
    char field_47[4];
    volatile unsigned char field_4b;
    char field_4c[0x12];
    void *field_5e;
    unsigned char field_62;
    char field_63[1];
};
#pragma pack(pop)

// The functions of mdlist.obj and the list.obj helpers they call.
int  __fastcall MdPrintInstr(Tuple *t, char *s);
void __fastcall MdPrintOrg(__int64 v);
void __fastcall MdPrintOffset(__int64 v, unsigned short sz);
void __fastcall LiMdDefaultLibs();
char *__fastcall MdGetOpcodeSuffix(int n);
char *__fastcall MdGetSymStorageSz(int n);
void __fastcall MdModuleEnd();
void __fastcall MdFuncEnd(tagFUNC *f);
void __fastcall MdModuleBegin(unsigned short *s);
void __fastcall MdPrintLocals();
void __fastcall MdPrintLocal(tagSYM *s);
void __fastcall MdPrintPrefix(Tuple *t, Tuple *t2, int n);
void __fastcall MdPrintComment(Tuple *t, char *s, int n);
void __fastcall MdPrintOpcode(Tuple *t);
unsigned char __fastcall MdPrintSpecial(Tuple *t);
void __fastcall MdPrintOperand(Tuple *t, Tuple *o, int n);

// list.obj / other externals.  LiPrint is cdecl varargs.
int  __cdecl LiPrint(const char *fmt, ...);
void __fastcall LiSetColumn(int n);
void __fastcall LiIndent(int n);
int  __fastcall LiNextComment(int n);
int  __fastcall LiUndnameComment(tagSYMBOL *s, int n);
tagSYMBOL *__fastcall LiMdX86PrintSegEnd(tagSYMBOL *s);
tagSYMBOL *__fastcall LiPrintSegEnd(tagSYMBOL *s);
void __fastcall LiPrintFeSym(tagSYMBOL *s);
void __fastcall LiPrintBeSym(tagSYM *s);
char *__fastcall LiAlignToSz(int n);
char *__fastcall LiSizeToMasmSz(unsigned n, int sz);
#define LiSizeToMasmSz1(sz, n) ((char *(__fastcall *)(unsigned, int))LiSizeToMasmSz)((unsigned)(sz), (n))
char *__fastcall MdGetSegName(tagSYMBOL *s);
char *__fastcall default_lib();
int  __fastcall iltype(TupleType t);
char *__fastcall list_namestring(tagSYMBOL *s);
__int64 __fastcall FixIval(__int64 v, __int64 *t, TupleType ty);
tagSYM *__fastcall MscGetCorrespondingXMMRegister(tagSYM *s, int n);
char __fastcall EquivType(TupleType a, const TupleType &b);
tagSYM *__fastcall get_local_base_reg(Tuple *t, int *out);
Tuple *__fastcall FindNext(Tuple *t, unsigned char kind);
void __declspec(noreturn) __fastcall assert(const unsigned short *msg, int line);

// Anonymous globals, named by address.
extern int g_10022ab8;
extern int g_10022c68;
extern int g_10022bd4;
extern int g_10022c54;
extern int g_10009fdc;
extern int g_1002d624_pad;
extern int g_103e7370;
extern int g_103e736c;
extern int g_103e7368;
extern int g_10251bd8;
extern int g_10251bc0;
extern int g_102526d4;

// Named globals.
extern char *RegName[];
extern char *CondCodeName[];
extern char *Opcode_name[];
extern __int64 Opcode_dope[];
extern char Opcode_oprnum[];
extern const char szNewline[];
extern int g_103e77ac;   // AnsiFlg
extern int g_103e77e4;   // Msdos
extern int g_10304a04;   // __tls_index

// Thread-local state, named by offset in the thread's block.  The padding puts the real variables at their
// offsets; the name `tls_0` stands for the start of the block so a SECREL relocation with the addend added
// by the linker checks out against the original's displacement.
extern __declspec(thread) char tls_pad_989c[0x989c];
extern __declspec(thread) int tls_989c;       // offset 0x989c
extern __declspec(thread) int tls_98a0;       // offset 0x98a0
extern __declspec(thread) char tls_pad_123f0[0x8b4c];
extern __declspec(thread) void *tls_123f0;    // offset 0x123f0

// A view of the whole thread block, for functions that keep its base in a register.
#pragma pack(push, 1)
struct TlsState {
    char pad1[0x989c];
    int field_989c;
    int field_98a0;
    char pad2[0x8b4c];
    void *field_123f0;
};
#pragma pack(pop)
extern __declspec(thread) TlsState tls_0;

struct LocalInfo {
    char field_0[4];
    void *field_4;
    char field_8[0x10];
    tagSYMBOL *field_18;
};

#pragma pack(push, 1)
struct LocalNode {
    char field_0[4];
    LocalInfo *field_4;
    volatile unsigned char field_8;
    char field_9[0x17];
    int field_20;
    char field_24[4];
    int field_28;
    LocalNode *next;
};
#pragma pack(pop)
