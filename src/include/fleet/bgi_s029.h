// src/bgi/bgi.h as fleet session s029 wrote it; its files build with this one
// Shared declarations for the buffer/instrumentation objects (bgi.obj).
#pragma once
#pragma pack(push, 1)

struct tagMOD;
struct tagSYM;
struct tagFUNC;
struct tagBLOCK;
struct tagNSYMLIST { char gap[0x70]; };          // _tag_NSYMLIST
struct _tag_NSYMLIST { char gap[0x70]; };
struct Tuple;
class TupleType { public: unsigned bits; };
struct tagSYMBOL;

class Tuple {
public:
    void *vtable;                                // 0x00
    Tuple *next;                                 // 0x04
    int opcode;                                  // 0x08
    unsigned char kind;                          // 0x0c
    unsigned char flags;                         // 0x0d
    unsigned char field_e;                       // 0x0e
    unsigned char condition;                     // 0x0f
    TupleType type;                              // 0x10
    int field_14;                                // 0x14
    Tuple *prev;                                 // 0x18
    tagBLOCK *block;                             // 0x1c
    unsigned short line;                         // 0x20
    unsigned short field_22;                     // 0x22
    int field_24;                                // 0x24
    int field_28;                                // 0x28
    int field_2c;                                // 0x2c
    Tuple *src;                                  // 0x30
    Tuple *dst;                                  // 0x34
    char gap_38[0x10];                           // 0x38..0x47
    unsigned short word48;                       // 0x48
    char gap_4a[6];                              // 0x4a..0x4f
    static tagSYMBOL *__fastcall GetCallFeSym(Tuple *t);
    static void __fastcall Unlink(Tuple *t);
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
    static void __fastcall ChangeToAddress(Tuple *t);
};

struct tagSYM {
    char *name;                                  // 0x00
    char gap_04[4];                              // 0x04
    Tuple *def;                                  // 0x08
    char gap_0c[0x1c];                           // 0x0c..0x27
    int low_bound;                               // 0x28, used as a size/offset
    int high_bound;                              // 0x2c
};

struct tagSYMBOL {
    void *vtable;                                // 0x00
    char *name;                                  // 0x04
    void *field_8;                               // 0x08
    tagSYM *sym;                                 // 0x0c
    void *field_10;                              // 0x10
    char gap_14[4];                              // 0x14
    tagMOD *module;                              // 0x18
    int field_1c;                                // 0x1c
    unsigned flags_20;                           // 0x20
    int field_24;                                // 0x24
    int field_28;                                // 0x28
    void *field_2c;                              // 0x2c
    void *field_30;                              // 0x30
    unsigned char b34;                           // 0x34
    unsigned char b35;                           // 0x35
    unsigned char b36;                           // 0x36
    unsigned char b37;                           // 0x37
    unsigned char b38;                           // 0x38
    unsigned char b39;                           // 0x39
    unsigned char b3a;                           // 0x3a
    unsigned flags_3b;                           // 0x3b
    unsigned char b3f;                           // 0x3f
    unsigned char b40;                           // 0x40
    unsigned char b41;                           // 0x41
    unsigned char b42;                           // 0x42
    unsigned char b43;                           // 0x43
    unsigned char b44;                           // 0x44
    unsigned char b45;                           // 0x45
    unsigned char b46;                           // 0x46
    unsigned char b47;                           // 0x47
    unsigned short word48;                       // 0x48
    char gap_4a[6];
};

struct tagFUNC {
    char gap[0x100];
};

struct tagStringHashTable {
    unsigned buckets;
    void **table;
};

enum MemoryType { MT_UNKNOWN = 0, MT_ONE = 1, MT_TWO = 2 };
enum PadType { PT_ZERO = 0, PT_ONE = 1, PT_TWO = 2 };

#pragma pack(pop)

// ---- external functions (declarations reproduce the public mangled names) ----
tagSYMBOL *__fastcall symlook(unsigned long key, tagMOD *mod);
tagSYMBOL *__fastcall symlookglobal(unsigned long key, tagMOD *mod);
tagSYMBOL *__fastcall get_nonimport(tagSYMBOL *sym);
// Tuple::GetCallFeSym

char __fastcall FeSymIsReadOnly(tagSYMBOL *sym);
int __cdecl strncmp(const char *a, const char *b, unsigned n);
int __cdecl strcmp(const char *a, const char *b);
#define strncmp_prefix strncmp
int __fastcall HasEmptyBody(tagFUNC *fn);
tagSYM *__fastcall SSGetBESym(tagSYMBOL *sym);
tagSYM *__fastcall SSGetSym(tagSYMBOL *sym);
int __fastcall MaxAlignment(struct _tag_NSYMLIST *list);
void __fastcall InsertSymbol(struct _tag_NSYMLIST *list, tagSYMBOL *sym);
void __fastcall InsertSymbolTail(struct _tag_NSYMLIST *list, tagSYMBOL *sym);
tagSYMBOL *__fastcall CreateGuardSymbol(tagFUNC *fn, char *name, unsigned, int);
void __fastcall ShouldColorGlobalUnused();

void __fastcall AnalyzeCall(tagFUNC *fn, Tuple *t);
void __fastcall WrapFunctionCall(tagFUNC *fn, Tuple *t, Tuple *src, char *name);
void __fastcall InsertIndirectCallCheck(tagFUNC *fn, Tuple *t);
Tuple *__fastcall InsertIndirectCallCheckLib(tagFUNC *fn, Tuple *t, Tuple *src);
int __fastcall IsBetween(Tuple *a, Tuple *b, Tuple *c);
int __fastcall HasBrokenSDSUSrc(Tuple *t, Tuple *end);
void __fastcall BreakBranchSDSU(Tuple *t);
void __fastcall BreakIntrinsicSDSU(Tuple *t, Tuple *src);
void __fastcall BreakCallSDSU(Tuple *t, Tuple *src);
void __fastcall BreakSrcSDSU(Tuple *t);
int __fastcall IsBlockBoundary(Tuple *t);
int __fastcall IsInstructionList(tagFUNC *fn, Tuple *t);
void __fastcall HandlePogo(Tuple *t);

Tuple *__fastcall Unlink(Tuple *t);
unsigned long __fastcall ModHashName(const char *name);
char *__fastcall getmem(unsigned pool, unsigned size);
void __fastcall ColorMemory(tagFUNC *fn, Tuple *t, Tuple *addr, int, __int64, Tuple *type, MemoryType mt);
void __fastcall ColorLocal(tagFUNC *fn, tagSYMBOL *sym, int, __int64, Tuple *t);
Tuple *__fastcall AddressOfLocal(tagSYMBOL *sym, Tuple *t);

Tuple *__fastcall MakeExcept(unsigned opcode, TupleType type);
TupleType __fastcall IntrinsicWriteType(Tuple *t);
Tuple *__fastcall MakeIntConst(TupleType type, __int64 value);
Tuple *__fastcall MakeTmpVar(TupleType type);
Tuple *__fastcall MakeUnary(unsigned opcode, TupleType type, Tuple *src, Tuple *dst, void (*fn)(Tuple *, Tuple *));
Tuple *__fastcall Copy(Tuple *src, Tuple *dst, int pool);
Tuple *__fastcall MakeSym(unsigned opcode, TupleType type, tagSYM *sym);
void __fastcall ChangeToAddress(Tuple *t);
void __fastcall InsertBefore(Tuple *where, Tuple *t);
void __fastcall InsertAfter(Tuple *where, Tuple *t);
void __fastcall AppendSrc(Tuple *t, Tuple *src);
Tuple *__fastcall ReplaceSrc(Tuple *t, Tuple *a, Tuple *b);

tagSYMBOL *__fastcall libentry(const char *name, int, unsigned);
Tuple *__fastcall MakeCodeAddr(unsigned, tagSYMBOL *sym);
Tuple *__fastcall MakeCall(unsigned opcode, TupleType type, Tuple *addr, Tuple *src, Tuple *dst, unsigned char, void (*fn)(Tuple *, Tuple *));
Tuple *__fastcall MakeTmpUnary(unsigned opcode, TupleType type, Tuple *src, void (*fn)(Tuple *, Tuple *));
Tuple *__fastcall MakeLabel(tagSYMBOL *sym);
tagSYMBOL *__fastcall newlabel();
Tuple *__fastcall MakeTmpCompare(TupleType type, Tuple *a, Tuple *b, void (*fn)(Tuple *, Tuple *));
Tuple *__fastcall MakeBranch(unsigned opcode, unsigned char cc, Tuple *target, Tuple *a, Tuple *b, void (*fn)(Tuple *, Tuple *));
Tuple *__fastcall RangeCheckFailInstruction(Tuple *t, Tuple *src);
Tuple *__fastcall BreakSDSU(Tuple *t);
void __fastcall SSSetPASIndex(tagSYMBOL *sym, int index);
void __fastcall SSSetPASIndex(tagSYM *sym, int index);

int __fastcall CeilDiv(int a, int b);
__int64 __fastcall allshl(__int64 a, int b);
struct _tag_StringHashTable;
extern void **tls_array_2c;
void __fastcall AnalyzeGlobal(int, void *);
void __fastcall CreateFunctionInitializers();
void __fastcall CreateBitmapReferences();
int __fastcall CanInsertRangeCheck(tagFUNC *, Tuple *, Tuple *, unsigned __int64);
Tuple *__fastcall RangeCheckFailInstruction(Tuple *t, Tuple *src);
void *__fastcall StringHashGet(struct _tag_StringHashTable *table, const char *name);
void __fastcall StringHashPut(struct _tag_StringHashTable *table, const char *name, void *value);
int __fastcall error(int, int, const char *, ...);
int __fastcall warning(int, int, const char *, ...);
char *__fastcall und_namew(tagSYM *sym);

tagSYMBOL *__fastcall newnametabwithname(char *name, struct tagSYMTAB *tab, int, unsigned, int, int, int, int, int, int, int);
void __fastcall SsrSegmap(tagSYMBOL *sym, int seg);
void __fastcall SymMakeUserVar(tagSYMBOL *sym);
tagSYMBOL *__fastcall newsym(int type, int pool);
unsigned __fastcall newkey();
void __fastcall SSSetKey(tagSYMBOL *sym, unsigned key);
tagSYMBOL *__fastcall symadd(tagSYMBOL *sym, int);
void __fastcall to_be_emitted(tagSYMBOL *sym);
void __fastcall to_be_emitted(tagSYMBOL *sym, int);
char *__fastcall pstrdup(const char *s, int pool);
tagNSYMLIST *__fastcall ReverseList(tagNSYMLIST *list);
void __fastcall SetStackAlignment(tagFUNC *fn);
void __fastcall ChangeSymbolAlignment(tagSYMBOL *sym, unsigned align);
int __fastcall allotemp(__int64, __int64);
void __fastcall InsertGuardAfter(tagSYMBOL *sym, int);
void __fastcall SetProtected(tagNSYMLIST list);
void __fastcall AnalyzeInit(tagSYMBOL *sym);
void __fastcall walk_syms_with_context(int, void *, void (*fn)(void *, tagSYMBOL *));

const char *__fastcall _GetWrapperName(char *a, const char *b);
tagSYMBOL *__fastcall GetWrapper(const char *name);
void __fastcall AnalyzeEmittedSymbol(tagSYMBOL *sym, tagNSYMLIST *list);
int __fastcall GlobalIsUnsafeCandidate(tagSYMBOL *sym);
int __fastcall ShouldColorGlobal(tagSYMBOL *sym);
int __fastcall ShouldNotInstrument(tagFUNC *fn);
int __fastcall MEMIntrinsicIsSafe(tagFUNC *fn, Tuple *t);
int __fastcall BLKIntrinsicIsSafe(tagFUNC *fn, Tuple *t);
unsigned __int64 __fastcall BitPattern(__int64 value, MemoryType mt, int n);

// ---- globals (address-named) ----
extern unsigned char g_103e7f6d;                    // SymbolEmission::DeferSymbolEmission
extern int g_103e7f6c;                              // padding ahead of it
extern int g_103e78a4;                              // Ltcg
extern int g_103e79a0;
extern int g_103e79a4;
extern int g_103e79a8;
extern int g_103e79ac;
extern int g_103e79b0;
extern int g_103e7964;
extern int g_103e7968;
extern int g_103e796c;
extern int g_103e7970;
extern int g_103e797c;
extern int g_103e7980;
extern void *g_103e7994;
extern int g_103e799c;
extern int g_103e7940;
extern int g_103e7948;
extern int g_103e7d7c;
extern int g_103e7d90;
extern int g_103e79c0;
extern int g_103e79c8;
extern int g_103e79d0;
extern int g_103e739c;                              // ModListHead
extern unsigned char Symtab0[0x100];
extern int global_symtab_lock;
extern int __tls_index;

extern __declspec(thread) char tls_850[0x400];
extern __declspec(thread) char tls_dccc[0x40];
extern __declspec(thread) int tls_b95c[4];
extern __declspec(thread) int tls_b96c[4];
extern __declspec(thread) int tls_11534[4];
extern __declspec(thread) int tls_dcb0;
