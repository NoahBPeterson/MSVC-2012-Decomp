// src/include/mdlistw.h as fleet session s058 wrote it; its files build with this one
// Declarations shared by the mdlistw.obj functions (the "list what will be emitted" walkers).
#pragma once
#include "fleet/tuple_s058.h"

#pragma pack(push, 1)
struct tagSYMBOL {
    int field_0;
    char *name;                                     // field_4: mangled/decorated name
    void *module;                                   // 0x8: owning module
    int field_c;
    int field_10;
    int field_14;
    int sectStart;                                  // 0x18
    int argType;                                    // 0x1c
    int flags;                                      // 0x20: bit 0x2000000 marks a generated symbol
    char field_24[0x10];                            // up to 0x33
    unsigned char kind;                             // 0x34
    unsigned char field_35;
    unsigned char flags36;                          // 0x36
    unsigned char field_37;
    char field_38[3];                               // up to 0x3a
    int flags3b;                                    // 0x3b: low 5 bits are the base type
    int count;                                      // 0x3f
    char field_43[9];                               // up to 0x4b
    signed char segKind;                            // 0x4c
};
#pragma pack(pop)

typedef void (__fastcall *SymWalker)(tagSYMBOL *);

int LiUndnameComment(tagSYMBOL *symbol, int multi);            // 0x101d0960, list.obj
unsigned char __fastcall LiMdWvmUndnameComment(tagSYMBOL *symbol, unsigned char multi); // 0x101f4300
void __fastcall ModWalkToBeEmittedSyms(SymWalker walker);      // 0x101d79e0, mod.obj
void __fastcall WvmMdPrintPublic(tagSYMBOL *symbol);           // 0x101f5930
void __fastcall WvmMdPrintUninit(tagSYMBOL *symbol);           // 0x101f5ff0
void __fastcall LiMarkSymListed(tagSYMBOL *symbol);            // 0x101cec20, list.obj
void __fastcall WvmMdPrintOrg(long origin);                    // 0x101f58e0

void __fastcall LiSetColumn(int column);                       // 0x101d0570, list.obj
void __fastcall LiIndent(int column);                          // 0x101cea50, list.obj
int LiPrint(const char *format, ...);                          // 0x101cee10, list.obj (cdecl)
int LiPrintW(const unsigned short *format, ...);               // 0x101d0400, list.obj (cdecl)

extern const char szNewline[];                                 // 0x1001cb08


struct tagCALLSIGNATURE {
    int field_0;
    int field_4;
    int field_8;
    int returnType;                                     // 0xc
    int field_10;
    int count;                                          // 0x14
    struct Arg { int typeBits; int typeValue; } args[1];// 0x18
};

char *__fastcall getmem(unsigned int a, unsigned int size);        // 0x10128440, memallo.obj
extern "C" __declspec(dllimport) int __cdecl sprintf_s(char *buffer, unsigned int size, const char *format, ...);

extern __declspec(thread) int tls_98a0;                        // current output column

void __fastcall assert(const unsigned short *condition, int line); // 0x101c01d0, debug.obj

class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<const char *, ValidateNoWorkerWrite> ConstName;
extern AccessControlled<const char *, ValidateNoWorkerWrite> BssName;
extern AccessControlled<const char *, ValidateNoWorkerWrite> DataName;
extern AccessControlled<const char *, ValidateNoWorkerWrite> TextName;

int __fastcall LiNextComment(int count);                         // 0x101cedd0, list.obj
void __fastcall LiPrintFeSym(tagSYMBOL *symbol);                  // 0x101cf270, list.obj
struct initil;
struct tagMOD;
struct tagCORSIG;
struct tagFUNC;

tagSYMBOL *__fastcall symlook(unsigned long key, tagMOD *mod);       // 0x10115f20
tagSYMBOL *__fastcall get_nonimport(tagSYMBOL *symbol);              // 0x101e08c0
tagCORSIG *__fastcall ModGetCorSig(tagSYMBOL *symbol, int flag);     // 0x100efbc0
void __fastcall WvmMdPrintSig(tagCORSIG *sig, unsigned long arg);    // 0x101f5c80
TupleType __fastcall p2type(unsigned int a, unsigned long b, unsigned short c, unsigned short d); // 0x100be420
char *__fastcall WvmMdGetType(TupleType type, long value, int flag); // 0x101f48c0

// Compiler options live in a structure pointed to by a thread-local slot at 0x850.
struct tagMDOPTIONS {
    char pad[0x394];
    unsigned char flags;                                // 0x394
};
extern __declspec(thread) tagMDOPTIONS *tls_850;
extern __declspec(thread) tagSYMBOL *tls_989c;
extern __declspec(thread) tagSYMBOL *tls_dd24;

// The public LiPrintSegDef has two more arguments that the whole-program link dropped at this call site;
// name the call by its address so it keeps the one-argument form the original emitted.
tagSYMBOL *__fastcall sub_101d00b0(tagSYMBOL *symbol);

long __fastcall WvmMdPrintInit(initil *init);                    // 0x101f4e20


char *__fastcall list_segnamestring(tagSYMBOL *symbol);          // 0x101e09c0, p2symtab.obj
char *__fastcall list_namestring(tagSYMBOL *symbol);             // 0x101e0930, p2symtab.obj
char *__fastcall WvmMdGetType2(TupleType type, long value);       // 0x101f4810


// The thread's output state; the column counter lives at 0x98a0 in it.
struct tagTLSOUTPUT {
    char pad[0x98a0];
    int column;
};
extern __declspec(thread) tagTLSOUTPUT *tls_0;
