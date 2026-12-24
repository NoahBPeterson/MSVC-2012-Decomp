// Shared declarations for the fgopt.obj routines.
#pragma once

struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagFUNC;
struct tagBV;
struct tagARC;

class TupleType {
public:
    unsigned bits;                                  // 0x0
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    static bool __fastcall EquivType(const TupleType &, const TupleType &);
};

class Tuple {
public:
    void *vtable;                                   // 0x0
    Tuple *next;                                    // 0x4
    int opcode;                                     // 0x8
    unsigned char kind;                             // 0xc
    unsigned char flags;                            // 0xd
    unsigned char field_e;                          // 0xe
    unsigned char condition;                        // 0xf
    TupleType type;                                 // 0x10
    int field_14;                                   // 0x14
    Tuple *prev;                                    // 0x18
    tagBLOCK *block;                                // 0x1c
    unsigned short line;                            // 0x20
    unsigned short field_22;                        // 0x22
    void *field_24;                                 // 0x24
    void *field_28;                                 // 0x28
    void *field_2c;                                 // 0x2c
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    int field_38;                                   // 0x38
    int field_3c;                                   // 0x3c

    unsigned char __fastcall get_kind();
    static Tuple *__fastcall FindPrevInstr(Tuple *);
    static Tuple *__fastcall FindNextInstrSegment(Tuple *);
    static int __fastcall HasBranchLabel(Tuple *);
    static void __fastcall Remove(Tuple *);
    static void __fastcall Remove(Tuple *, int);
    static void __fastcall MoveAfter(Tuple *, Tuple *);
    static void __fastcall RemoveLabel(Tuple *);
    static void __fastcall InvertCBranch(Tuple *);
    static void __fastcall ReplaceBranchTarget(Tuple *, Tuple *, int);
    static Tuple *__fastcall UnlinkSrc(Tuple *, Tuple *);
    static void __fastcall TransferSrcs(Tuple *, Tuple *);
    static void __fastcall TransferDsts(Tuple *, Tuple *);
    static Tuple *__fastcall AppendSrc(Tuple *, Tuple *);
    static void __fastcall MoveBefore(Tuple *, Tuple *);
    static void __fastcall RemoveBranch(Tuple *);
    static void __fastcall RemoveDst(Tuple *, Tuple *);
    static void __fastcall RemoveSrc(Tuple *, Tuple *);
    static void __fastcall RemoveSwitch(Tuple *);
    static tagSYMBOL *__fastcall GetCallFeSym(Tuple *);
    static Tuple *__fastcall FindReg(Tuple *, Tuple *, tagSYM *);
    static Tuple *__fastcall FindDstRegInterf(Tuple *, Tuple *, tagSYM *);
    static unsigned char __fastcall QuerySideEffectHelper(Tuple *, unsigned char);
};

struct tagBLOCK {
    tagBLOCK *next;                                 // 0x0
    void *field_4;                                  // 0x4
    void *field_8;                                  // 0x8
    void *field_c;                                  // 0xc
    char pad_10[0x1c - 0x10];
    Tuple *marker;                                  // 0x1c
    Tuple *last;                                    // 0x20
};

struct tagFLOWGRAPH {
    tagBLOCK *first;                                // 0x0
    tagBLOCK *last;                                 // 0x4
};

struct tagFUNC {
    void *sym;                                      // 0x0
    void *field_4;                                  // 0x4
    tagFLOWGRAPH *graph;                            // 0x8
};

struct tagBV;

// fgopt.obj helpers.
void __fastcall FgRemoveAllDeadCodeAfterBranchOrReturn(tagFUNC *);
unsigned __fastcall FgRemoveDeadCodeAfterBranchOrReturn(tagFUNC *, Tuple *);
int __fastcall FgPretendToRemoveExitGoto(Tuple *);
unsigned char __fastcall FgRemoveLabelIfUnused(Tuple *);
unsigned char __fastcall FgCanRemoveLabel(Tuple *);
int __fastcall FgSafeLocation(Tuple *);
int __fastcall FgStartsExceptBlock(Tuple *);
Tuple *__fastcall FgSkipExceptBlock(Tuple *);
Tuple *__fastcall SduRemoveNoEffectDef(Tuple *);
void __fastcall MdmRemoveJumpTableCode(Tuple *);
void __fastcall WvmDeleteExpression(Tuple *, unsigned);
Tuple *__fastcall PpSsaFindDef(Tuple *, Tuple **);
int __fastcall MscIsTupCopy(Tuple *, int);
void __fastcall FgInvertAndSwapBranches(Tuple *, Tuple *);
int __fastcall FgDoCommonHeadMerge(tagFUNC *, Tuple *, Tuple *);
int __fastcall FgDoCommonTailMerge(tagFUNC *, Tuple *, Tuple *, unsigned, int *);
void __fastcall FgRemoveDeadRelocatedLabels();
void __fastcall FgCoalesceNBRefs(Tuple *, Tuple *);
int __fastcall FgCantCoalesceLabel(Tuple *);
void __fastcall FgCoalesceLabel(Tuple *, Tuple *);
int __fastcall LgTransferDest(tagARC *, Tuple *, Tuple *, tagFUNC *);
unsigned char __fastcall SbvTestBit(tagBV *, unsigned);

// Global and thread-local state.
extern int g_103e7364;
extern __declspec(thread) int tls_index;
extern __declspec(thread) int tls_1073c;
extern __declspec(thread) int tls_10734;
extern __declspec(thread) int tls_107fc;
extern __declspec(thread) int tls_123f4;
extern __declspec(thread) int tls_dd28;
extern __declspec(thread) int tls_dcf4;
extern __declspec(thread) int tls_850;
extern __declspec(thread) int tls_113ec;
