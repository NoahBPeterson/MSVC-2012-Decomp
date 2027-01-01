// mdmisc.obj and switch.obj reconstructions: the entry/exit lowering of a function,
// and choosing how a switch is emitted.
#include "fesymbol.h"
#include "symbol.h"
#include "tuple.h"
#include "context.h"
#include "func.h"


// A register or stack symbol of the current function, 0x64 bytes each.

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

struct tagBESYMTAB {
    char pad_0[0x10];
    SymChunk *first;         // 0x10
};

// The register-table entry of a physical register.
static __forceinline tagSYM *RegSym(int reg)
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    tagSYM *table = (tagSYM *)((RegEntry *&)state->registers);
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

void __fastcall MdmRegArgInfoClear();
void __fastcall MdmSetFramePointerRegs(tagFUNC *func);
unsigned long __fastcall MdmGenProlog(tagFUNC *func);
void __fastcall MdmGenEpilog(tagFUNC *func, unsigned long prologFlags);
tagSYMLIST *__fastcall StkGetOverlayedSyms(tagSYM *sym);
void __fastcall StkUpdateOverlayOffsets(int, int);   // reads neither
long __fastcall MdmGetRBPLocalOffset(tagFUNC *func, long offset);   // reads neither

// The thread's state as c2 reaches it in some places: through a pointer at offset 8.

static __forceinline tagSYM *RegSymAt8(int reg)
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return &state->registers[reg];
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
    for (SymChunk *chunk = tlsContext.symtab->first; chunk; chunk = chunk->next) {
        for (tagSYM *sym = chunk->elems; sym < chunk->end; ++sym) {
            unsigned char kind = sym->kind;
            if (kind == 0x10)
                continue;
            unsigned char overlaid = (sym->flags_a >> 1) & 1;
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
    int count = tlsContext.tls_11964 - 1;
    __assume(count >= 0);
    return count;
}

// @ 0x100922a0 forced 0,3,4,24,27,1,5,28,29,51,52,53,71,72,7,8,9,10,11,30,12,13,14,46,15,16,17,18,50,19,20,21,23,22,31,32,33,34,35,36,37,45,38,63,39,2,41,42,43,44,65,70,66,67,68,74,75,79,69~,76,77,78,55,56,57,60,61,48,49,25,26~,40,58,73,59,6,54,62~,47,64/80,81,82,83,84,85,86,87,88,89,90,91,92,93,94,95,96,97,98,99,100,101,102,103,104,105,106,107,108,109,110,111,112,113,114,115,116,117,118,119,120,121,122,123,124,125; conv ?StkUpdateOverlayOffsets@@YIXHH@Z dead=0,1; conv ?MdmGetRBPLocalOffset@@YIJPAUtagFUNC@@J@Z dead=0,1; conv ?MdmGenEpilog@@YIXPAUtagFUNC@@K@Z dead=1; reg _i$1 ebx; reg _t$1 ecx; reg _shift$1 ebx; prio _shift$1 first; reg t1544 ecx; reg _chunk$1#4 ecx; counts entry=1000 L24#1=1000/0 L60#1=1000/0 L77#1=1000/0 L79#1=1000/0 L86#1=1000/0 L19#5=1000/0 fill; speed off
void __fastcall MdmInsertEntryExit(tagFUNC *func)
{
    tagSYMBOL *symbol = func->symbol;
    int delta;
    int delta2;

    ArgRegs *args = (ArgRegs *)func->regions_2c;
    unsigned *regs;
    if (args && (regs = args->field_1c) != 0) {
        MdmRegArgInfoClear();
        for (int i = 0; regs[i]; ++i)
            RegSymAt8(regs[i])->flags |= 0x10;
    }
    if (symbol->flags & 0x400)
        return;

    MdmSetFramePointerRegs(func);
    func->field_e4_13 = !(func->flags_e4& 0x1000) && !(func->flags_e8& 0x100) && !(func->flags_5c & 1) &&
                        !(func->flags_e4& 0x800) &&
                        !((func->flags_e8& 0x4000000) && func->reg7c == RegSymAt8(6));
    MdmGenEpilog(func, MdmGenProlog(func));
    if (func->flags_e4& 0x80000)
        return;

    if ((func->flags_e8& 0x4000000) && func->reg78 == RegSym(6)) {
        delta = 8;
        delta2 = 8;
        if (func->frame_74 == RegSym(5))
            delta2 = func->frame_70 + 8 + tlsContext.tls_11964 * 8;
    } else {
        delta = func->frame_70 + tlsContext.tls_11964 * 8;
        if (func->reg78 != RegSym(5))
            delta -= func->frameOffset_b8;
        delta2 = delta;
    }

    for (SymChunk *chunk = tlsContext.symtab->first; chunk; chunk = chunk->next)
        for (tagSYM *sym = chunk->elems; sym < chunk->end; ++sym)
            if (sym->kind != 0x10)
                sym->flags_a &= ~2;

    Tuple *t = (*(FuncBody **)func->body)->first->next;
    while (t && t->kind != 0x17)
        t = t->next;
    for (Tuple *param = t->parameters; param; param = param->next) {
        if (tlsContext.stacked) {
            for (tagSYMLIST *p = StkGetOverlayedSyms(param->sym); p; p = p->next) {
                tagSYM *sym = p->sym;
                if (sym->kind != 5) {
                    sym->flags_a |= 2;
                    if (sym->kind == 3)
                        sym->stackOffset += delta2;
                    else
                        ShiftSymbol(sym->symbol, delta2);
                }
            }
        }
        param->sym->base->symbol->offset += delta;
    }

    if (func->flags_5c & 1) {
        int adjust = 0;
        if ((func->flags_e8& 0x4000000) && func->reg7c == RegSym(6))
            adjust = SavedRegs() * -8 - func->frame_70 + func->frameOffset_b8;
        else if (!(func->flags_e4& 0x1000) && !(func->flags_e8& 0x100) && func->reg7c == RegSym(5))
            adjust = func->frameOffset_b8;
        for (SymChunk *chunk = tlsContext.symtab->first; chunk; chunk = chunk->next) {
            for (tagSYM *sym = chunk->elems; sym < chunk->end; ++sym) {
                if (sym->kind != 0x10 && sym->base == sym) {
                    tagSYMBOL *s = sym->symbol;
                    if (s && s->kind == 1 && IsParameterSymbol(s))
                        s->offset += func->alignment + adjust;
                }
            }
        }
    }

    if (func->flags_e8& 0x40)
        *(int *)(((char *&)tlsContext.argSave) + 0x18) = delta;
    if (func->flags_e8& 0x80) {
        int offset = delta - 8;
        if (func->flags_e8& 0xc000000)
            offset -= 8;
        *(int *)(((char *&)tlsContext.tls_115b8) + 0x18) = offset;
    }

    if ((func->flags_e8& 0x4000000) && func->frame_74 == RegSym(6))
        ShiftLocals(MdmGetRBPLocalOffset(func, 0));
    else if (func->frame_74 == RegSym(5) || func->frameOffset_b8 != func->alignment_a4) {
        int shift = func->frameOffset_b8;
        if (shift != func->alignment_a4)
            shift = func->alignment_a4 - shift;
        ShiftLocals(shift);
    }
    if (tlsContext.stacked)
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

