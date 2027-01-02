// build: ltcg /Zc:wchar_t-
// Writing a function's final flow graph to the profile database.
#include "flow_counts.h"

#pragma pack(push, 1)
// A function's symbol as the front end made it.
struct FunctionSymbol {
    int field_0;
    const char *name;                                   // 0x4
    char field_8[0x33];
    unsigned field_3b_0 : 5;                            // 0x3b
    unsigned linkage : 4;
    unsigned field_3b_9 : 6;
    unsigned mayBeThunk : 1;
    unsigned field_3b_16 : 16;
    char field_3f[0x19];
    char *probeInfo;                                    // 0x58
    char field_5c[0x4e];
    FunctionSymbol *target;                             // 0xaa: of a thunk
    int flags;                                          // 0xae
};
// The symbol of an operand whose value was assigned once.
struct ValueSymbol {
    char field_0[8];
    unsigned char kind;                                 // 0x8
    char field_9[0x23];
    Tuple *value;                                       // 0x2c
};
#pragma pack(pop)
enum { LINKAGE_IMPORT = 3 };
enum { OPERAND_SYMBOL = 1, OPERAND_CONSTANT = 7 };      // Tuple::kind of an operand
enum { OP_RETURN = 0x54e, OP_FALL_THROUGH = 0x550, OP_EH_RETURN = 0x551, OP_PROLOG_END = 0x595, OP_EPILOG_START = 0x597 };
enum { KIND_RETURN = 0x0f, KIND_MARK = 0x16 };
enum { PROBE_SWITCH_START = 9 };
enum { NO_LINE = 0xffff };

struct ProfiledCase {
    ProfiledCase *next;
    int field_4;
    int value;                                          // 0x8
    char field_c[0xc];
    Tuple *target;                                      // 0x18
};
struct tagPOGOVALUEPROBE {
    char field_0[0x18];
    ProfiledCase *cases;                                // 0x18: the default first
};
enum POGOBRANCHSTATUS { POGOBRANCHSTATUS_NONE };
enum POGO_PROBE_FLAVORS { POGO_PROBE_FLAVOR_NONE };
extern const int PogoProbeFlavorInstInstr[][2];         // of the entry and of an exit
extern AccessControlled<int, ValidateNoWorkerWrite> PogoNoMDSThunks;

int FuncHasScopeExitFlow(tagFUNC *);
int FgFixScopeGotoFlow(tagFUNC *);
void PogoFgPrepFinalFG(tagFUNC *);
POGOBRANCHSTATUS PogoGetBranchStatus(tagPROBEINFO *);
tagPOGOVALUEPROBE *PogoSwLookupSwitch(unsigned);
Tuple *FgGetLastTuple(tagBLOCK *);
__declspec(noreturn) void assert(const unsigned short *, int);

extern "C" {
__declspec(dllimport) void __stdcall PogoDbWriteFlowGraphStart();
__declspec(dllimport) void __stdcall PogoDbWriteFlowGraphNode(int number, int firstLine, int lastLine, int instructions, int calls, int);
__declspec(dllimport) void __stdcall PogoDbWriteFlowGraphSwitch(int id, int isValue, int defaultBlock, int cases, int);
__declspec(dllimport) void __stdcall PogoDbWriteFlowGraphSwitchData(int value, int block);
__declspec(dllimport) void __stdcall PogoDbWriteFlowGraphDummy();
__declspec(dllimport) void __stdcall PogoDbWriteFlowGraphCond(int id, int copy, int merged, int status, int target, int inverted);
__declspec(dllimport) void __stdcall PogoDbWriteFlowGraphUncond(int block);
__declspec(dllimport) void __stdcall PogoDbWriteFlowGraphReturn();
__declspec(dllimport) void __stdcall PogoDbWriteFlowGraphFallThrough();
__declspec(dllimport) unsigned long __stdcall PogoDbLookupFunctionRef(const char *name, int, int flags);
__declspec(dllimport) void __stdcall PogoDbWriteFlowGraphCall(int id, int merged, int function, int copy);
__declspec(dllimport) void __stdcall PogoDbWriteFlowGraphEnd(int entry, int exit);
}

// Marked in another file; the linker needs to see here that it leaves edx alone.
__declspec(noinline) POGO_PROBE_FLAVORS PogoProbeFlavorEntry(tagSYMBOL *symbol)
{
    FunctionSymbol *function = (FunctionSymbol *)symbol;
    if (function->flags & 0x500)
        return POGO_PROBE_FLAVOR_NONE;
    return (POGO_PROBE_FLAVORS)*(unsigned short *)(function->probeInfo + 0xe7);
}

CHECKED_READ(kind)
CHECKED_READ(line)
static __forceinline bool IsProbePragma(Tuple *t) { return t->kind == KIND_PRAGMA && t->opcode == OP_PROBE; }
static __forceinline bool IsConstant(Tuple *t)
{
    unsigned char kind = t->kind;
    return kind == OPERAND_CONSTANT;
}

static __forceinline unsigned MayBeThunk(FunctionSymbol *symbol)
{
    unsigned thunk = symbol->mayBeThunk;
    __assume(symbol != 0);
    return thunk;
}
// Instructions, labels and most pragmas: every kind from 0xc on but 0x1c and 0x1e.
static __forceinline int HasLine(unsigned char kind)
{
    int found = (1 << kind) & 0xaffff000;
    __assume(kind < 32);
    return found;
}

static __forceinline int StopsAt(Tuple *t, Tuple *branch)
{
    return t->kind == KIND_BLOCK ||
           (IsProbePragma(t) && (Read_kind(t->probe) == PROBE_SWITCH_START ||
                                 (t->probe->kind == PROBE_SPLIT && t->probe->id != branch->probe->id)));
}
// Whether the value of an operand is known here.
static __forceinline bool IsKnown(Tuple *value)
{
    if (value->kind == OPERAND_CONSTANT)
        return true;
    if (value->kind == OPERAND_SYMBOL) {
        ValueSymbol *symbol = (ValueSymbol *)value->symbol;
        if (symbol->kind == 0xd && IsConstant(symbol->value))
            return true;
    }
    return false;
}

// Writes where the counted values of a switch go. Returns how many of its cases are in the graph.
static __forceinline int WriteSwitch(Tuple *branch)
{
    ProfiledCase *cases = PogoSwLookupSwitch(branch->probe->id)->cases;
    Tuple *otherwise = cases->target ? Tuple::FindPrev(cases->target, KIND_BLOCK) : 0;
    cases = cases->next;
    int count = 0;
    for (ProfiledCase *c = cases; c; c = c->next) {
        Tuple *t = c->target;
        if (t) {
            do {
                t = t->prev;
            } while (!StopsAt(t, branch));
            if (Read_kind(t) != KIND_BLOCK)
                continue;
            c->target = t;
        }
        count++;
    }
    if (count) {
        tagPROBEINFO *start = branch->probe;
        int defaultBlock = otherwise ? otherwise->bb->number : -1;
        int isValue = (branch->type.bits & 0x1f000) == 0x1000;
        PogoDbWriteFlowGraphSwitch(start->id, isValue, defaultBlock, count, start->value.flags & 1);
        for (ProfiledCase *written = cases; written; written = written->next) {
            if (!written->target)
                PogoDbWriteFlowGraphSwitchData(written->value, -1);
            else if (written->target->kind == KIND_BLOCK)
                PogoDbWriteFlowGraphSwitchData(written->value, written->target->bb->number);
        }
    }
    return count;
}

// @ 0x1020f010 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,71,72,73,74,75,76,77,78,79,80,81,82,83,84,85,86,87,88,89,90,91,92,93,94,95,96,97,98,99,100,101,102,103,107,104,105,106,108,109,110,111,112,113,114,115,116,117,118,119,120,121,122,123,124,125,126,127,128,129,130,131,132,133,134,135,136,137,138,139,140,141,142,143,171,144,145,146,147,148,149,150,151,152,153,154,155,156,157,158,159,160,161,162,163,164,165,166,167,168,169,170,172,173,174,175,176; reg _lastLine$1 edi; reg _firstLine$1#2 edx; reg t1610 ecx; reg t1600 ecx; reg s1803 edx
void PogoFgWriteFinalFG(tagFUNC *func)
{
    if (FuncHasScopeExitFlow(func))
        FgFixScopeGotoFlow(func);
    PogoFgPrepFinalFG(func);
    PogoDbWriteFlowGraphStart();
    tagBLOCK *next = func->graph->first->next;
    while (next->number == -3)
        next = next->next;
    int line = 0;
    int longestExit = 0;
    int entrySize = 0;
    while (next != func->graph->last) {
        tagBLOCK *block = next;
        next = next->next;
        int inExit = 0, inEntry = 0, instructions = 0;
        int exitSeen = 0, entryDone = 0;
        int calls = 0;
        Tuple *branch = 0;
        int firstLine = NO_LINE, lastLine = 0;
        // Blocks that were put in later belong to the one before them.
        tagBLOCK *stop = next;
        while (next->next && next->number < -1)
            next = next->next;
        if (stop->number != -3)
            stop = next;
        Tuple *end = stop->first->prev->next;
        for (Tuple *t = block->first, *following; t != end; t = following) {
            following = t->next;
            unsigned char kind = t->kind;
            if (HasLine(kind)) {
                if (Read_line(t)) {
                    if (firstLine >= t->line)
                        firstLine = t->line;
                    if (lastLine <= t->line)
                        lastLine = t->line;
                }
            }
            if ((t->flags & TUPLE_IS_INSTR) && !(IsProbePragma(t))) {
                if (!entryDone)
                    inEntry++;
                if (exitSeen)
                    inExit++;
                instructions++;
                if (kind == KIND_CALL) {
                    if (t->probe && t->probe->kind != PROBE_CALL && t->probe->id)
                        calls++;
                } else if (kind == KIND_PRAGMA) {
                    if (t->probe)
                        calls++;
                }
            } else if (IsProbePragma(t)) {
                if (Read_kind(t->probe) == PROBE_SWITCH_START) {
                    if (!IsKnown(t->label_30))
                        branch = t;
                } else if (t->probe->kind == PROBE_CALL) {
                    calls++;
                }
            } else if (kind == KIND_MARK) {
                switch (t->opcode) {
                case OP_PROLOG_END:
                    entryDone = 1;
                    break;
                case OP_EPILOG_START:
                    exitSeen = 1;
                    break;
                }
            }
        }
        if (!branch) {
            Tuple *last = block->last->prev;
            if (last->opcode == OP_FALL_THROUGH || (IsJump(last) && !Tuple::HasBranchLabel(last)))
                continue;
        }
        if (firstLine == NO_LINE)
            firstLine = lastLine = line;
        else
            line = lastLine;
        // What the probes added to the entry and the exits is not the function's own.
        if (entryDone) {
            instructions -= inEntry;
            inEntry -= PogoProbeFlavorInstInstr[PogoProbeFlavorEntry(func->symbol)][0];
            if (inEntry > 0)
                entrySize += inEntry;
        }
        if (exitSeen) {
            instructions -= inExit;
            inExit -= PogoProbeFlavorInstInstr[PogoProbeFlavorEntry(func->symbol)][1];
            if (inExit > 0 && longestExit <= inExit)
                longestExit = inExit;
        }
        PogoDbWriteFlowGraphNode(block->number, firstLine, lastLine, instructions, calls, 0);

        if (!branch || !WriteSwitch(branch)) {
            tagBLOCK *tail = stop->prev;
            Tuple *last = FgGetLastTuple(tail);
            while (!(last->flags & TUPLE_IS_INSTR) && last->kind != KIND_LABEL && last->kind != KIND_BLOCK)
                last = last->prev;
            if (IsConditional(last) && last->opcode != OP_JUMP_IF) {
                tagPROBEINFO *probe = last->probe;
                int merged = probe->branch.type;
                if (merged > 2) {
                    if (merged == 3)
                        PogoDbWriteFlowGraphFallThrough();
                    else
                        PogoDbWriteFlowGraphDummy();
                } else {
                    tagBLOCK *to = last->label_30->symbol->label->bb;
                    PogoDbWriteFlowGraphCond(probe->id, probe->branch.copy, merged, PogoGetBranchStatus(probe), to->number,
                                             (probe->branch.flags >> 11) & 1);
                }
            } else if (last->kind == KIND_RETURN || last->opcode == OP_RETURN) {
                PogoDbWriteFlowGraphReturn();
            } else if (IsJump(last)) {
                tagBLOCK *to = tail->succs->destination;
                while (to->number < -1) {
                    to = to->next;
                    if (!to)
                        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\pogofg.c", 705);
                }
                PogoDbWriteFlowGraphUncond(to->number);
            } else if (last->opcode == OP_EH_RETURN) {
                if (last->condition_3c)
                    PogoDbWriteFlowGraphUncond(last->condition_3c->bb->number);
                else
                    PogoDbWriteFlowGraphReturn();
            } else {
                PogoDbWriteFlowGraphFallThrough();
            }
        }
        if (calls) {
            Tuple *last = next->first->prev;
            for (Tuple *t = block->first; t != last->next; t = t->next) {
                if (t->kind == KIND_CALL && t->probe && t->probe->kind == PROBE_CALL)
                    continue;
                if (t->kind == KIND_CALL) {
                    tagPROBEINFO *probe = t->probe;
                    int flags = 0;
                    if (!probe || !probe->id)
                        continue;
                    FunctionSymbol *symbol = (FunctionSymbol *)Tuple::GetCallFeSym(t);
                    const char *name;
                    if (!symbol) {
                        name = "<Indirect Call>";
                    } else {
                        if (probe->call.flag_10) {
                            flags = 0x40000000;
                        } else if (MayBeThunk(symbol)) {
                            if (!PogoNoMDSThunks && (symbol->flags & 0x10))
                                symbol = symbol->target;
                            if (symbol->linkage == LINKAGE_IMPORT)
                                flags = 0x80000000;
                        }
                        name = symbol->name;
                    }
                    unsigned long function = PogoDbLookupFunctionRef(name, probe->call.forceInline, flags);
                    PogoDbWriteFlowGraphCall(probe->id, probe->branch.type, function, probe->call.valueId);
                } else if (IsProbePragma(t)) {
                    if (t->probe->kind == PROBE_CALL)
                        PogoDbWriteFlowGraphCall(t->probe->id, -1, -1, 0);
                } else if (t->kind == KIND_PRAGMA && t->probe) {
                    PogoDbWriteFlowGraphCall(t->probe->id, -1, -1, 0);
                }
            }
        }
    }
    PogoDbWriteFlowGraphEnd(entrySize, longestExit);
}
