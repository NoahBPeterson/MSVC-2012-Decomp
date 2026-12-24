// mdmisc.obj and switch.obj reconstructions: the entry/exit lowering of a function,
// and choosing how a switch is emitted.
#include "tuple.h"

struct tagSYMBOL {
    char pad_0[0x18];
    int offset;              // 0x18
    char pad_1c[4];
    unsigned flags;          // 0x20
    char pad_24[0x34 - 0x24];
    unsigned char kind;      // 0x34
    char pad_35[0x42 - 0x35];
    unsigned char field_42 : 7; // 0x42
    unsigned char isParameter : 1;
};

// A register or stack symbol of the current function, 0x64 bytes each.
struct tagSYM {
    tagSYM *field_0;         // 0x00
    tagSYMBOL *symbol;       // 0x04
    unsigned char kind;      // 0x08
    unsigned char flags;     // 0x09
    unsigned char flags2;    // 0x0a
    char pad_b;
    tagSYM *base;            // 0x0c
    char pad_10[0x10];
    unsigned long field_20;  // 0x20: register number
    char pad_24[8];
    int stackOffset;         // 0x2c
    char pad_30[0x34];
};

struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYM *sym;
};

// An entry of the physical-register table.
struct RegEntry {
    char pad_0[9];
    unsigned char flags;     // 0x09
    unsigned char flags2;    // 0x0a
    char pad_b[0x2c - 0xb];
    int field_2c;            // 0x2c: register encoding
    char pad_30[0x64 - 0x30];
};

// A block of tagSYM slots.
struct SymChunk {
    SymChunk *next;          // 0x00
    tagSYM *end;             // 0x04
    int field_8;             // 0x08
    tagSYM elems[1];         // 0x0c
};

struct SymTable {
    char pad_0[0x10];
    SymChunk *first;         // 0x10
};

struct MdmTlsState {
    char pad_0[0xdcd0];
    char *field_dcd0;        // 0xdcd0: the function being lowered
    char pad_dcd4[0xebdc - 0xdcd4];
    int stacked;             // 0xebdc
    char pad_ebe0[0x1073c - 0xebe0];
    int field_1073c;         // 0x1073c: the switch mode
    char pad_10740[0x108b0 - 0x10740];
    int field_108b0;         // 0x108b0
    char pad_108b4[0x113ec - 0x108b4];
    char state[8];           // 0x113ec..0x113f4: state viewed from the +8 base elsewhere
    RegEntry *regTable;      // 0x113f4
    char pad_113f8[0x11504 - 0x113f8];
    int field_11504;         // 0x11504
    char pad_11508[0x11534 - 0x11508];
    SymTable *symTable;      // 0x11534
    char pad_11538[0x115b4 - 0x11538];
    char *field_115b4;       // 0x115b4
    char *field_115b8;       // 0x115b8
    char pad_115bc[0x11964 - 0x115bc];
    int regCount;            // 0x11964
};
extern __declspec(thread) MdmTlsState tls_0;

// The register-table entry of a physical register.
static __forceinline tagSYM *RegSym(int reg)
{
    MdmTlsState *state = &tls_0;
    __assume(state != 0);
    tagSYM *table = (tagSYM *)state->regTable;
    __assume(table != 0);
    return &table[reg];
}

struct ArgRegs {
    char pad_0[0x1c];
    unsigned *field_1c;      // 0x1c: the argument registers, 0 at the end
};

struct FuncBody {
    char pad_0[0x1c];
    Tuple *first;            // 0x1c
};

struct tagFUNC {
    tagSYMBOL *symbol;       // 0x00
    void *field_4;           // 0x04
    FuncBody **field_8;      // 0x08
    char pad_c[0x2c - 0xc];
    ArgRegs *field_2c;       // 0x2c
    char pad_30[0x4c - 0x30];
    int field_4c;            // 0x4c
    char pad_50[0x58 - 0x50];
    int field_58;            // 0x58
    unsigned char field_5c;  // 0x5c
    char pad_5d[0x70 - 0x5d];
    int field_70;            // 0x70
    tagSYM *field_74;        // 0x74
    tagSYM *field_78;        // 0x78
    tagSYM *field_7c;        // 0x7c
    tagSYM *field_80;        // 0x80
    char pad_84[0x98 - 0x84];
    int field_98;            // 0x98
    char pad_9c[1];
    unsigned char field_9d;  // 0x9d
    unsigned char field_9e[6]; // 0x9e
    int field_a4;            // 0xa4
    char pad_a8[0xac - 0xa8];
    unsigned field_ac;       // 0xac
    char pad_b0[0xb8 - 0xb0];
    int field_b8;            // 0xb8
    char pad_bc[0xe4 - 0xbc];
    union {
        unsigned field_e4;   // 0xe4
        struct {
            unsigned field_e4_0 : 13;
            unsigned field_e4_13 : 1;
        };
    };
    unsigned field_e8;       // 0xe8
};

extern int tls_index;

void __fastcall MdmRegArgInfoClear();
void __fastcall MdmSetFramePointerRegs(tagFUNC *func);
unsigned long __fastcall MdmGenProlog(tagFUNC *func);
void __fastcall MdmGenEpilog(tagFUNC *func, unsigned long prologFlags);
tagSYMLIST *__fastcall StkGetOverlayedSyms(tagSYM *sym);
void __fastcall StkUpdateOverlayOffsets(int, int);   // reads neither
long __fastcall MdmGetRBPLocalOffset(tagFUNC *func, long offset);   // reads neither

// The thread's state as c2 reaches it in some places: through a pointer at offset 8.
struct MdmStateAt8 {
    char pad_8[0x113f4 - 8];
    tagSYM *regTable;        // 0x113f4
};
extern __declspec(thread) MdmStateAt8 tls_8;

static __forceinline tagSYM *RegSymAt8(int reg)
{
    MdmStateAt8 *state = &tls_8;
    __assume(state != 0);
    return &state->regTable[reg];
}

static __forceinline int IsParameterSymbol(tagSYMBOL *symbol)
{
    unsigned bit = symbol->isParameter;
    __assume(symbol != 0);
    return bit;
}

static __forceinline void ShiftSymbol(tagSYMBOL *symbol, int delta)
{
    int offset = symbol->offset;
    __assume(symbol != 0);
    symbol->offset = offset + delta;
}

// Move the locals that no parameter overlays.
static __forceinline void ShiftLocals(int delta)
{
    for (SymChunk *chunk = tls_0.symTable->first; chunk; chunk = chunk->next) {
        for (tagSYM *sym = chunk->elems; sym < chunk->end; ++sym) {
            unsigned char kind = sym->kind;
            if (kind == 0x10)
                continue;
            unsigned char overlaid = (sym->flags2 >> 1) & 1;
            if ((kind == 3 || kind == 4) && !overlaid) {
                if (kind == 3) {
                    if (sym->flags & 0x20)
                        sym->stackOffset += delta;
                } else if (kind == 4 && sym->base == sym) {
                    sym->symbol->offset += delta;
                }
            }
        }
    }
}

static __forceinline int SavedRegs()
{
    int count = tls_0.regCount - 1;
    __assume(count >= 0);
    return count;
}

// @ 0x100922a0 forced 0,3,4,24,27,1,5,28,29,51,52,53,71,72,7,8,9,10,11,30,12,13,14,46,15,16,17,18,50,19,20,21,23,22,31,32,33,34,35,36,37,45,38,63,39,2,41,42,43,44,65,70,66,67,68,74,75,79,69~,76,77,78,55,56,57,60,61,48,49,25,26~,40,58,73,59,6,54,62~,47,64/80,81,82,83,84,85,86,87,88,89,90,91,92,93,94,95,96,97,98,99,100,101,102,103,104,105,106,107,108,109,110,111,112,113,114,115,116,117,118,119,120,121,122,123,124,125; conv ?StkUpdateOverlayOffsets@@YIXHH@Z dead=0,1; conv ?MdmGetRBPLocalOffset@@YIJPAUtagFUNC@@J@Z dead=0,1; conv ?MdmGenEpilog@@YIXPAUtagFUNC@@K@Z dead=1; reg _i$1 ebx; reg _t$1 ecx; reg _shift$1 ebx; prio _shift$1 first; reg t1545 ecx; reg _chunk$1#4 ecx; counts entry=1000 L24#1=1000/0 L60#1=1000/0 L77#1=1000/0 L79#1=1000/0 L86#1=1000/0 L19#5=1000/0 fill; speed off
void __fastcall MdmInsertEntryExit(tagFUNC *func)
{
    tagSYMBOL *symbol = func->symbol;
    int delta;
    int delta2;

    ArgRegs *args = func->field_2c;
    unsigned *regs;
    if (args && (regs = args->field_1c) != 0) {
        MdmRegArgInfoClear();
        for (int i = 0; regs[i]; ++i)
            RegSymAt8(regs[i])->flags |= 0x10;
    }
    if (symbol->flags & 0x400)
        return;

    MdmSetFramePointerRegs(func);
    func->field_e4_13 = !(func->field_e4 & 0x1000) && !(func->field_e8 & 0x100) && !(func->field_5c & 1) &&
                        !(func->field_e4 & 0x800) &&
                        !((func->field_e8 & 0x4000000) && func->field_7c == RegSymAt8(6));
    MdmGenEpilog(func, MdmGenProlog(func));
    if (func->field_e4 & 0x80000)
        return;

    if ((func->field_e8 & 0x4000000) && func->field_78 == RegSym(6)) {
        delta = 8;
        delta2 = 8;
        if (func->field_74 == RegSym(5))
            delta2 = func->field_70 + 8 + tls_0.regCount * 8;
    } else {
        delta = func->field_70 + tls_0.regCount * 8;
        if (func->field_78 != RegSym(5))
            delta -= func->field_b8;
        delta2 = delta;
    }

    for (SymChunk *chunk = tls_0.symTable->first; chunk; chunk = chunk->next)
        for (tagSYM *sym = chunk->elems; sym < chunk->end; ++sym)
            if (sym->kind != 0x10)
                sym->flags2 &= ~2;

    Tuple *t = (*func->field_8)->first->next;
    while (t && t->kind != 0x17)
        t = t->next;
    for (Tuple *param = t->parameters; param; param = param->next) {
        if (tls_0.stacked) {
            for (tagSYMLIST *p = StkGetOverlayedSyms(param->sym); p; p = p->next) {
                tagSYM *sym = p->sym;
                if (sym->kind != 5) {
                    sym->flags2 |= 2;
                    if (sym->kind == 3)
                        sym->stackOffset += delta2;
                    else
                        ShiftSymbol(sym->symbol, delta2);
                }
            }
        }
        param->sym->base->symbol->offset += delta;
    }

    if (func->field_5c & 1) {
        int adjust = 0;
        if ((func->field_e8 & 0x4000000) && func->field_7c == RegSym(6))
            adjust = SavedRegs() * -8 - func->field_70 + func->field_b8;
        else if (!(func->field_e4 & 0x1000) && !(func->field_e8 & 0x100) && func->field_7c == RegSym(5))
            adjust = func->field_b8;
        for (SymChunk *chunk = tls_0.symTable->first; chunk; chunk = chunk->next) {
            for (tagSYM *sym = chunk->elems; sym < chunk->end; ++sym) {
                if (sym->kind != 0x10 && sym->base == sym) {
                    tagSYMBOL *s = sym->symbol;
                    if (s && s->kind == 1 && IsParameterSymbol(s))
                        s->offset += func->field_4c + adjust;
                }
            }
        }
    }

    if (func->field_e8 & 0x40)
        *(int *)(tls_0.field_115b4 + 0x18) = delta;
    if (func->field_e8 & 0x80) {
        int offset = delta - 8;
        if (func->field_e8 & 0xc000000)
            offset -= 8;
        *(int *)(tls_0.field_115b8 + 0x18) = offset;
    }

    if ((func->field_e8 & 0x4000000) && func->field_74 == RegSym(6))
        ShiftLocals(MdmGetRBPLocalOffset(func, 0));
    else if (func->field_74 == RegSym(5) || func->field_b8 != func->field_a4) {
        int shift = func->field_b8;
        if (shift != func->field_a4)
            shift = func->field_a4 - shift;
        ShiftLocals(shift);
    }
    if (tls_0.stacked)
        StkUpdateOverlayOffsets(0, 0);
}

// Choosing how a switch is emitted: a jump table, a linear search or a binary split.

struct casenode_st {
    casenode_st *next;       // 0x00
    casenode_st *prev;       // 0x04
    int lo;                  // 0x08
    int hi;                  // 0x0c
    int loIdx;               // 0x10
    int hiIdx;               // 0x14
    Tuple *t;                // 0x18
    int field_1c;            // 0x1c
    int field_20;            // 0x20
    int field_24;            // 0x24
    int field_28;            // 0x28
    int field_2c;            // 0x2c
    int field_30;            // 0x30
    int field_34;            // 0x34
    int field_38;            // 0x38
    int field_3c;            // 0x3c
};

void __fastcall SwNumCases(casenode_st *node, long count, unsigned long *total,
                           unsigned __int64 *range, unsigned long *piece, unsigned int *singles);
int __fastcall SwSelectType(casenode_st *node, unsigned __int64 a2, unsigned long a3,
                            long a4, unsigned int a5, Tuple *t);
int __fastcall SwNoDefPossibleCollapseCount(casenode_st *node, Tuple *t);
casenode_st *__fastcall SwCopyNodeList(casenode_st *list, Tuple *t);
void __fastcall Unlink(Tuple *t);
long __fastcall SwTidyCases(casenode_st *node, int flag);
void __fastcall Free(void *p);
void __fastcall PogoSwDeadSwitch(Tuple *t);
Tuple *__fastcall SwLinearSearch(casenode_st *node, Tuple *t, long a3, Tuple *a4, Tuple *a5,
                                 __int64 a6, __int64 a7);
Tuple *__fastcall SwJumpTable(casenode_st *node, Tuple *t, long a3, unsigned long a4,
                              unsigned long a5, Tuple *a6, Tuple *a7, int a8,
                              tagPROBEINFO *probe, __int64 a10, __int64 a11);
void __fastcall SwSplitList(casenode_st *node, long a2, long a3, unsigned __int64 a4,
                            casenode_st **out, long *indexOut);
Tuple *__fastcall SwBinarySearch(casenode_st *node, Tuple **out, Tuple *a3, Tuple *a4);
void __fastcall InsertListAfter(Tuple *where, Tuple *list, int);
void __fastcall PogoSwAdjustBinarySplit(casenode_st *node);
void __fastcall InsertAfter(Tuple *where, Tuple *t);
Tuple *__fastcall MakeBranch(unsigned opcode, unsigned char cond, Tuple *a, Tuple *b,
                             void *fn, Tuple *extra);


