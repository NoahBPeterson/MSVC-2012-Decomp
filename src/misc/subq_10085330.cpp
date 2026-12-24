// build: ltcg /GS
// MscShrinkWrap from misc.obj: moves the saves of the callee-saved registers from the start of the function to the blocks
// that need them, and the restores from its end. Works out the live registers of every block, asks the MscSW helpers for
// the places, moves them until nothing changes any more, and writes the saves and restores. The shape is the 2005 source's.
#include <intrin.h>
#include <string.h>
#pragma intrinsic(memset)

struct tagBLOCK;
struct tagBV;
struct tagSYMBOL;
class Tuple;

struct tagARC {
    tagARC *next;                                   // 0x00
    tagARC *nextPred;                               // 0x04
    tagBLOCK *source;                               // 0x08
    tagBLOCK *target;                               // 0x0c
};

struct tagBLOCK {
    tagBLOCK *next;                                 // 0x00
    tagBLOCK *prev;                                 // 0x04
    tagARC *incoming;                               // 0x08
    tagARC *outgoing;                               // 0x0c
    char field_10[8];
    unsigned reached : 2;                           // 0x18, one bit each for MscSWReachOut and MscSWReachIn
    unsigned field_18_2 : 30;
    Tuple *first;                                   // 0x1c
    Tuple *last;                                    // 0x20
    unsigned used;                                  // 0x24, the callee-saved registers the block needs
    unsigned in;                                    // 0x28
    unsigned out;                                   // 0x2c
    char field_30[0x88];
    int number;                                     // 0xb8
};

struct tagGRAPH {
    tagBLOCK *first;                                // 0x00
    tagBLOCK *last;                                 // 0x04
};
struct tagFLOWGRAPH : tagGRAPH {
};

struct tagFUNC {
    tagSYMBOL *symbol;                              // 0x00
    int field_4;
    tagFLOWGRAPH *graph;                            // 0x08
    char field_c[0x4c];
    unsigned long frameRegister;                    // 0x58, a register that is saved elsewhere, or 0
    char field_5c[0x50];
    unsigned long savedRegs;                        // 0xac
    unsigned long savedAtEntry;                     // 0xb0
    int notWrapped;                                 // 0xb4
};

// A place where a register is saved or restored: a block, or an arc between two.
struct tagSHRINKLOC {
    tagSHRINKLOC *next;                             // 0x00
    tagBLOCK *block;                                // 0x04
    int field_8;
    tagARC *arc;                                    // 0x0c
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                                    // 0x04
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d, 1: an instruction
    char field_e[0xa];
    Tuple *prev;                                    // 0x18
    char field_1c[0x20];
    int field_3c;                                   // 0x3c
    static int HasFallThrough(Tuple *t);
    static Tuple *FindPrevInstr(Tuple *t);
    static Tuple *FindNextLabelOrInstrBB(Tuple *t);
};

struct RegEntry {
    char field_0[9];
    unsigned char flags;                            // 0x09, 0x10: used in this function
    char field_a[0x22];
    int bit;                                        // 0x2c
    char field_30[0x34];
};

enum tagMEMPOOL { POOL_8 = 8 };
enum LG_OPTIONS { LG_ALL = -1 };
enum { KIND_BRANCH = 0x11, KIND_BLOCK = 0x19, KIND_LABEL = 0x1a };
enum { FIRST_XMM = 0x90, LAST_REG = 0x9f, REG_COUNT = 161 };

extern const unsigned long RegAttrib[];
// The thread's own data. One struct keeps the members at their places in the whole program.
struct ThreadBlock {
    char field_0[0xdc50];
    int blockCount;                                 // 0xdc50
    char field_dc54[0x68];
    int field_dcbc;                                 // 0xdcbc
    char field_dcc0[0x48];
    int field_dd08;                                 // 0xdd08
    char field_dd0c[0x18f0];
    unsigned long calleeSaved;                      // 0xf5fc, the callee-saved registers this function uses
    char field_f600[0x1df4];
    RegEntry *registers;                            // 0x113f4
    char field_113f8[0x2dc];
    int onlyXmmSaved;                               // 0x116d4, only the XMM registers are saved here
};
__declspec(thread) ThreadBlock tls_0;

void MscFixOpexitGoto(tagFUNC *);
void GrInitDFOWalk(tagGRAPH *);
void FgBuildFlowGraphMinimal(tagFUNC *, bool);
void FgThreadDFOAndFreeDeadCode(tagFUNC *);
int FgFlowOpts(tagFUNC *);
int FgNumberBlocksHelper(tagFLOWGRAPH *, tagSYMBOL *, int);
void FgFindDominatorsGraph(tagFLOWGRAPH *);
void LgBuildLoopGraphMinimal(tagFUNC *, LG_OPTIONS);
void FgFreeDomInfoGraph(tagFLOWGRAPH *);
void LgFindReachableGraph(tagFLOWGRAPH *);
void FgFindPostDominators2(tagFUNC *);
void LgFreeReachInfoGraph(tagFLOWGRAPH *);
tagBV *FbvCreate(tagMEMPOOL, unsigned long);
void FbvSetBit(tagBV *, unsigned long);
Tuple *FgMakeGoto(Tuple *, Tuple *);
int MscSWGatherLiveness(tagFUNC *, Tuple *, long);
void MscSWReachOut(tagFUNC *);
void MscSWReachIn(tagFUNC *);
void MscSWSaveRestoreLoc(tagFUNC *, tagSHRINKLOC **, tagSHRINKLOC **, tagBV *);
int MscSaveLocationsDontReachExit(tagFUNC *, tagSHRINKLOC **, unsigned long);
int MscExpandSaveLoc(tagFUNC *, tagBV *, tagSHRINKLOC **, tagSHRINKLOC **, unsigned long);
int MscExpandRestoreLoc(tagFUNC *, tagBV *, tagSHRINKLOC **, tagSHRINKLOC **, int *, unsigned long);
void MscSWPrepRestoreAirlocks(tagFUNC *, int *, tagSHRINKLOC **, tagSHRINKLOC **);
Tuple *MscSWRestoreAtEndOfBlock(unsigned long, tagBLOCK *);
Tuple *MdmGenRegSave(tagFUNC *, int, Tuple *);
Tuple *MdmGenRegRestore(tagFUNC *, int, Tuple *);
void FgRedirectTransfer(tagFUNC *, tagARC *, tagBLOCK *);
void FgChangeSink(tagARC *, tagBLOCK *, tagFUNC *);

static __forceinline bool IsCalleeSaved(unsigned long reg)
{
    return (RegAttrib[reg] & 3) == 1;
}

// The registers go from 1 to 16 and, for XMM, from 0x90 to 0x9f.
static __forceinline unsigned long NextReg(unsigned long reg)
{
    return reg == 16 ? FIRST_XMM : reg + 1;
}

static __forceinline unsigned long PrevReg(unsigned long reg)
{
    return reg == FIRST_XMM ? 16 : reg - 1;
}

// The register's bit in tagBLOCK::used. The __assumes keep the compiler from sharing the results of two calls.
static __forceinline unsigned long BitOf(unsigned long reg)
{
    unsigned long hi = reg > 16 ? 16 : 0;
    __assume(hi != 1);
    RegEntry *regs = tls_0.registers;
    __assume(regs != 0);
    int n = regs[reg].bit;
    __assume(n < 32);
    n += hi;
    return 1u << n;
}

static __forceinline unsigned long SavedRegs(tagFUNC *func)
{
    unsigned long regs = func->savedRegs;
    __assume(func != 0);
    return regs;
}

static __forceinline tagSHRINKLOC *Next(tagSHRINKLOC *loc)
{
    tagSHRINKLOC *next = loc->next;
    __assume(loc != 0);
    return next;
}

static __forceinline tagARC *FirstArc(tagBLOCK *block)
{
    tagARC *arc = block->outgoing;
    __assume(block != 0);
    return arc;
}

// The range test in two steps: written as one condition the compiler folds it into a subtraction.
static __forceinline bool IsGotoOpcode(int op)
{
    if (op == 0x54d)
        return false;
    if ((unsigned)op <= 0x5bb)
        return true;
    if ((unsigned)op >= 0x71d)
        return true;
    return op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}

static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

// Is the tuple of one of several kinds, given as a bit set?
static __forceinline bool IsKind(Tuple *t, unsigned kinds)
{
    unsigned bit = (1u << t->kind) & kinds;
    return bit != 0;
}

static __forceinline bool IsGoto(Tuple *t)
{
    return KindOf(t) == KIND_BRANCH && !t->field_3c && IsGotoOpcode(t->opcode);
}

// The label or instruction that follows, not past the end of the block. Defined here as the link has it: it leaves edx alone.
__declspec(noinline) Tuple *Tuple::FindNextLabelOrInstrBB(Tuple *t)
{
    for (t = t->next; t; t = t->next) {
        if ((t->flags & 1) || t->kind == KIND_LABEL)
            return t;
        if (t->kind == KIND_BLOCK)
            break;
    }
    return 0;
}

// Does the block a register is restored at lead to the end of the function through empty blocks only?
static __forceinline bool OnlyEmptyBlocksFollow(tagBLOCK *block, int count)
{
    int n = 0;
    for (tagARC *arc = block->outgoing; arc && n <= count; n++) {
        if (arc->next)
            return false;
        tagBLOCK *to = arc->target;
        for (Tuple *t = to->first->next; t != to->last; t = t->next) {
            if ((t->flags & 1) && !(t->kind == KIND_BRANCH && !t->field_3c && IsGotoOpcode(t->opcode)))
                return false;
        }
        arc = to->outgoing;
    }
    return true;
}

// @ 0x10085330 forced 0,3,4,5,6,7,8,9,11,15,2,16,48,49,63,12,17,18,19,20,13,21,52,53,67,68,89,110~,90,105,116,117,118,131,111,106,22,43,14,50,51,66,23,24,25,26,27,28,29,30,31,32,33,156,58,60,81,98,99,36,37,38,39,40,71,88,72,73,41,55,42,59~,82,83,119,120,100,121,69,70,91,92,107,134,108,122,123,124,132,133,138,139,109,35,101,102,128,129,130,140,141,54,74,75,148,76,78,84,85,93,94,113,114,115,87~,56,77,103,142,143,144,149,150,44,45,46,47,57,79,80,95,96,97,125,126,104,10,112,86/1,64,65,151,152,153,154,155~,61,62,34,127,135,136,137,145,146,147~; frame align on; counts entry=1000000 fill; speed off; conv ?FgBuildFlowGraphMinimal@@YIXPAUtagFUNC@@_N@Z dead=1; conv ?FgRedirectTransfer@@YIXPAUtagFUNC@@PAUtagARC@@PAUtagBLOCK@@@Z dead=0; conv ?MscExpandSaveLoc@@YIHPAUtagFUNC@@PAUtagBV@@PAPAUtagSHRINKLOC@@2K@Z dead=3; conv ?MscExpandRestoreLoc@@YIHPAUtagFUNC@@PAUtagBV@@PAPAUtagSHRINKLOC@@2PAHK@Z dead=2; conv ?MdmGenRegSave@@YIPAVTuple@@PAUtagFUNC@@HPAV1@@Z dead=0; conv ?MdmGenRegRestore@@YIPAVTuple@@PAUtagFUNC@@HPAV1@@Z dead=0; conv ?MscSWGatherLiveness@@YIHPAUtagFUNC@@PAVTuple@@J@Z align; reg _hi$1#1 edx; reg _where$1#2 ebx; reg _before$1 ebx; swap 302; swap 402; swap 410; prio _bv$1 100; cse L132#1 off; order 8 16 < 17
Tuple *MscShrinkWrap(tagFUNC *func, Tuple *entry)
{
    tagSHRINKLOC *saves[REG_COUNT];
    tagSHRINKLOC *restores[REG_COUNT];
    int moved[REG_COUNT];
    tagBLOCK *exitBlock = 0;
    tagBLOCK *b;
    unsigned long reg;

    MscFixOpexitGoto(func);
    GrInitDFOWalk(func->graph);
    if (!(func->graph->last->reached & 1))
        return entry;

    tls_0.calleeSaved = 0;
    for (reg = 1; reg <= LAST_REG; reg = NextReg(reg)) {
        if (IsCalleeSaved(reg) && (tls_0.registers[reg].flags & 0x10) && (!tls_0.onlyXmmSaved || reg >= FIRST_XMM))
            tls_0.calleeSaved |= BitOf(reg);
    }
    if (func->frameRegister)
        tls_0.calleeSaved &= ~BitOf(func->frameRegister);
    if (!tls_0.calleeSaved)
        return entry;

    FgBuildFlowGraphMinimal(func, false);
    FgThreadDFOAndFreeDeadCode(func);
    FgFlowOpts(func);
    FgNumberBlocksHelper(func->graph, func->symbol, 1);
    FgFindDominatorsGraph(func->graph);
    LgBuildLoopGraphMinimal(func, LG_ALL);
    tls_0.field_dcbc = 0;
    GrInitDFOWalk(func->graph);
    FgNumberBlocksHelper(func->graph, func->symbol, 1);
    int count = func->graph->last->number;
    tagBV *bv = FbvCreate(POOL_8, tls_0.blockCount);
    for (b = func->graph->first; b; b = b->next) {
        if (b->last->prev->opcode == 0x54e) {
            FbvSetBit(bv, b->number);
            tagARC *arc = FirstArc(b);
            if (!exitBlock)
                exitBlock = arc->target;
        }
    }

    if (tls_0.field_dd08) {
        tagARC *arc = func->graph->last->incoming;
        if (arc && !arc->nextPred) {
            Tuple *label = arc->source->first;
            Tuple *before = label->prev;
            if ((!(before->flags & 1) || Tuple::HasFallThrough(before)) && !IsKind(before, 0xa0000)
                && label->next->kind == KIND_LABEL && label->next->next->opcode == 0x597)
                FgMakeGoto(label->next, label);
        }
    }

    FgFreeDomInfoGraph(func->graph);
    FgFindDominatorsGraph(func->graph);
    LgFindReachableGraph(func->graph);
    FgFindPostDominators2(func);
    bv = FbvCreate(POOL_8, tls_0.blockCount);
    if (MscSWGatherLiveness(func, entry, tls_0.calleeSaved)) {
        int changed;
        do {
            for (b = func->graph->first; b; b = b->next) {
                b->reached = 0;
                b->in = b->out = b->used;
            }
            MscSWReachOut(func);
            MscSWReachIn(func);
            for (b = func->graph->first; b; b = b->next) {
                b->in &= b->out;
                b->used = b->in;
            }
            memset(saves, 0, sizeof(saves));
            memset(restores, 0, sizeof(restores));
            memset(moved, 0, sizeof(moved));
            MscSWSaveRestoreLoc(func, saves, restores, 0);
            changed = 0;
            for (reg = 1; reg <= LAST_REG; reg = NextReg(reg)) {
                if (!IsCalleeSaved(reg))
                    continue;
                tagBLOCK *start = func->graph->first->next;
                if (start->used & BitOf(reg)) {
                    // live from the start: nothing to gain when nothing but empty blocks follow the restore
                    if (restores[reg] && restores[reg]->block && OnlyEmptyBlocksFollow(restores[reg]->block, count)) {
                        saves[reg] = 0;
                        restores[reg] = 0;
                        continue;
                    }
                }
                tagSHRINKLOC *save = saves[reg];
                if ((save && !restores[reg]) || MscSaveLocationsDontReachExit(func, saves, reg)) {
                    if (!(BitOf(reg) & SavedRegs(func))) {
                        _ReadWriteBarrier();                    // the original reads everything again
                        func->savedRegs |= BitOf(reg);
                        func->notWrapped++;
                    }
                    restores[reg] = 0;
                    saves[reg] = 0;
                    continue;
                }
                if (save && (save->next || !save->block))
                    changed |= MscExpandSaveLoc(func, bv, saves, restores, reg);
                tagSHRINKLOC *restore = restores[reg];
                if (restore) {
                    if (!Next(restore)) {
                        if (restore->block)
                            continue;
                        if (!Next(restore)) {
                            Tuple *t = Tuple::FindPrevInstr(restore->arc->target->first);
                            if ((t->flags & 1) && !Tuple::HasFallThrough(t))
                                continue;
                        }
                    }
                    changed |= MscExpandRestoreLoc(func, bv, saves, restores, moved, reg);
                }
            }
        } while (changed);

        MscSWPrepRestoreAirlocks(func, moved, saves, restores);
        for (reg = LAST_REG; reg >= 1; reg = PrevReg(reg)) {
            if (!IsCalleeSaved(reg))
                continue;
            tagSHRINKLOC *loc;
            for (loc = saves[reg]; loc; loc = loc->next) {
                Tuple *where;
                func->savedRegs |= BitOf(reg);
                tagBLOCK *block = loc->block;
                if (loc->arc) {
                    where = block->last->prev;
                } else if (block->number == 1) {
                    where = entry;
                    func->savedAtEntry |= BitOf(reg);
                } else {
                    Tuple *first = block->first;
                    where = Tuple::FindNextLabelOrInstrBB(first);
                    if (!where || where->kind != KIND_LABEL)
                        where = first;
                }
                MdmGenRegSave(func, reg, where);
            }
            for (loc = restores[reg]; loc; loc = loc->next) {
                Tuple *where;
                if (loc->arc) {
                    where = loc->block->last->prev;
                    if (IsGoto(where))
                        where = where->prev;
                } else {
                    where = MscSWRestoreAtEndOfBlock(reg, loc->block);
                }
                while (!(where->flags & 1) && KindOf(where) != KIND_LABEL && KindOf(where) != KIND_BLOCK)
                    where = where->prev;
                MdmGenRegRestore(func, reg, where);
            }
        }
    }

    if (exitBlock) {
        for (b = func->graph->first; b; b = b->next) {
            if (b->last->prev->opcode == 0x54e) {
                tagARC *arc = b->outgoing;
                if (arc->target != exitBlock) {
                    FgRedirectTransfer(func, arc, exitBlock);
                    FgChangeSink(arc, exitBlock, func);
                }
            }
        }
    }
    LgFreeReachInfoGraph(func->graph);
    FgFreeDomInfoGraph(func->graph);
    return entry;
}
