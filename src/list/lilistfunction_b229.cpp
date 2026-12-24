// build: ltcg /GS
// Listing a function: its code line by line, its labels, and what profile-guided optimisation knows about it.
struct DATABUF;
struct tagSOURCEHASH;
struct tagSYM;
enum tagMEMPOOL { LISTING_POOL = 8 };

#pragma pack(push, 1)
struct TagModule {
    char field_0[0x394];
    unsigned char listing : 1, : 1, bytes : 1, : 1, sourceLines : 1, blocks : 1;    // +0x394
};
struct SymbolExtra {
    char field_0[0xe7];
    unsigned short probeFlavor;                 // +0xe7
};
struct tagSYMBOL {
    char *field_0;
    char *name;                                 // +4
    char field_8[0x10];
    long offset;                                // +0x18
    char field_1c[0x1f];
    unsigned : 15, isProfiled : 1, : 16;        // +0x3b
    char field_3f[0xd];
    unsigned char kind;                         // +0x4c, 0x20: a scenario
    char field_4d[0xb];
    SymbolExtra *extra;                         // +0x58
    char field_5c[0x52];
    unsigned pogoFlags;                         // +0xae
};
#pragma pack(pop)

struct tagBLOCK;
struct tagFUNC;

struct Parameter {                              // of a function
    int field_0;
    Parameter *next;                            // +4
    int field_8;
    unsigned char kind;                         // +0xc
    char field_d[0xf];
    unsigned char flags;                        // +0x1c
    char field_1d[7];
    tagSYM *symbol;                             // +0x24
    struct RegisterOperand *reg;                // +0x28
};
struct tagSYM {
    char field_0[8];
    unsigned char kind;                         // +8
};
struct RegisterOperand {
    char field_0[0x20];
    int reg;                                    // +0x20
};

struct BranchCounts {
    char field_0[0x16];
    unsigned char flags;                        // +0x16, 0x10: the counts are there
    char field_17[9];
    unsigned __int64 taken;                     // +0x20
    unsigned __int64 notTaken;                  // +0x28
};

class Tuple {
public:
    int field_0;
    Tuple *next;                                // +4
    unsigned opcode;                            // +8
    unsigned char kind;                         // +0xc
    unsigned char flags;                        // +0xd, 1: an instruction
    char field_e[0x12];
    unsigned short line;                        // +0x20
    char field_22[6];
    union {
        tagBLOCK *block;
        tagFUNC *function;
        tagSYMBOL *symbol;
        BranchCounts *counts;
    };                                          // +0x28
    union {
        Parameter *parameters;
        tagSYMBOL *label;
    };                                          // +0x2c
    char field_30[4];
    Tuple *labels;                              // +0x34
    int field_38;
    void *condition;                            // +0x3c, of a branch

    static Tuple *FindNextLabelOrInstrBB(Tuple *t);
};

struct Edge {
    Edge *next;
    int field_4;
    int field_8;
    tagBLOCK *to;                               // +0xc
};
struct tagBLOCK {
    tagBLOCK *next;                             // +0
    tagBLOCK *prev;                             // +4
    void *preds;                                // +8
    Edge *succs;                                // +0xc
    char field_10[0xc];
    Tuple *head;                                // +0x1c
    Tuple *tail;                                // +0x20
    char field_24[0x94];
    int number;                                 // +0xb8
};
struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};

struct tagFUNC {
    tagSYMBOL *symbol;                          // +0
    int field_4;
    tagFLOWGRAPH *graph;                        // +8
    char field_c[0x3c];
    unsigned long firstLine;                    // +0x48
    char field_4c[0x28];
    int field_74;
    int field_78;
    int field_7c;
    char field_80[0x64];
    unsigned flags;                             // +0xe4
};

int __cdecl LiPrint(const char *format, ...);
void LiDumpFuncOpts();
void LiMdFuncInit(tagFUNC *f);
void LiInitLineNumberList(tagFUNC *f);
void FgBuildFlowGraphMinimal(tagFUNC *f, bool);
void FgMergeBlock(tagFUNC *f, tagBLOCK *block, tagBLOCK *next);
int FgNumberBlocksHelper(tagFLOWGRAPH *graph, tagSYMBOL *function, int);
void FgFreeExistingGraph(tagFUNC *f);
unsigned long LinVirtualToPhysicalExtended(unsigned long line, unsigned short **file, tagSOURCEHASH **hash);
unsigned char LiFSetNewFile();
void LiPrintAssocSrcLines(unsigned long line);
unsigned long LiPrintLineNum(unsigned long line);
int decode(tagFUNC *f, Tuple *t, char *buffer, long offset, int, tagSYMBOL *, DATABUF *);
int WvmDecode(Tuple *t, char *buffer, long offset, int, DATABUF *);
int WvmMdPrintInstr(Tuple *t, long *);
int LiMdPrintValidInstr(Tuple *t, Tuple *last, char *);
void LiPrintBlock(tagFUNC *f, tagBLOCK *block, long offset);
void LiPrintFeSym(tagSYMBOL *symbol);
void LiPrintBeSym(tagSYM *symbol);
tagSYMBOL *LiPrintSegEnd(tagSYMBOL *segment);
void LiSetColumn(int column);
void LiStartComment();
int PogoGetProfileCount(unsigned, __int64 *count);
void WvmMdFuncBegin(tagFUNC *f);
void LiMdFuncBegin(tagFUNC *f);
void freemem(tagMEMPOOL pool);

class ValidateNoWorkerWrite;
template<class T, class Validate> class AccessControlled {
public:
    operator T() const { return value; }
private:
    T value;
};
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
extern const char *const PogoProbeFlavorNames[];
extern const char *const RegName[];
extern const __int64 Opcode_dope[];
extern const char szNewline[];

struct ListFuncTable {
    char field_0[0xc];
    void (__fastcall *functionEnd)(tagFUNC *);  // +0xc
    int field_10;
    void (__fastcall *text)(Tuple *, char *, int);          // +0x14
    void (__fastcall *bytes)(long, int, char *);            // +0x18
};

struct ThreadState {                            // named after the offset at which this file's link puts it
    char field_1f0[0x660];
    TagModule *module;                          // +0x850
    char field_854[0x9048];
    tagSYMBOL *segment;                         // +0x989c
    int column;                                 // +0x98a0
    ListFuncTable *functions;                   // +0x98a4
    char field_98a8[0x4404];
    int listingDone;                            // +0xdcac
    unsigned long line;                         // +0xdcb0
    char field_dcb4[0x10];
    unsigned short *file;                       // +0xdcc4
    char field_dcc8[0x2a74];
    int listLevel;                              // +0x1073c
    int field_10740;
    int field_10744;
    char field_10748[0x20];
    unsigned __int64 dynamicInstrs;             // +0x10768
    char field_10770[0x10];
    char profile[0x40];                         // +0x10780
    char *currentProfile;                       // +0x107c0
    char field_107c4[0x1c30];
    int isWvm;                                  // +0x123f4
};
extern __declspec(thread) ThreadState tls_1f0;

// Every read through this accessor stays a read of its own.
static __forceinline ThreadState *State() { ThreadState *state = &tls_1f0; __assume(state != 0); return state; }

// The same as in src/tuple/navigation.cpp. It is here because the original was linked as a whole: its caller below
// knows that it leaves edx alone.
__declspec(noinline) Tuple *Tuple::FindNextLabelOrInstrBB(Tuple *t)
{
    for (t = t->next; t; t = t->next) {
        if ((t->flags & 1) || t->kind == 0x1a)
            return t;
        if (t->kind == 0x19)
            break;
    }
    return 0;
}

static __forceinline unsigned char KindOf(Tuple *t) { unsigned char v = t->kind; __assume(t != 0); return v; }
static __forceinline unsigned IsProfiled(tagSYMBOL *s) { unsigned v = s->isProfiled; __assume(s != 0); return v; }

static __forceinline void NewLine()
{
    State()->column = 0;
    LiPrint(szNewline);
}

// The same as in src/list/liprintlabel.cpp, here for the same reason: it does not keep the address of printed.
__declspec(noinline) long LiPrintLabel(tagFUNC *f, Tuple *t, int *, unsigned long *printed)
{
    long offset = t->label->offset;
    if (t->line) {
        tagSOURCEHASH *hash = 0;
        int address = f->firstLine;
        address += t->line;
        State()->line = LinVirtualToPhysicalExtended(address, &State()->file, &hash);
        if (LiFSetNewFile())
            *printed = 0;
    }
    unsigned long line = State()->line;
    if (*printed != line && line != 0xfeefee && line != 0xf00f00) {
        TagModule *module = State()->module;
        *printed = line;
        if (module->sourceLines)
            LiPrintAssocSrcLines(line);
        else
            LiPrintLineNum(line);
    }
    LiPrintFeSym(t->label);
    LiPrint(":");
    NewLine();
    return offset;
}

static __forceinline int Decode(tagFUNC *f, Tuple *t, char *buffer, long *offset, int length)
{
    if (State()->isWvm)
        return WvmDecode(t, buffer + length, *offset + length, 0, 0);
    return decode(f, t, buffer + length, *offset + length, 0, 0, 0);
}

static __forceinline int IsBranch(Tuple *t)
{
    return t->kind == 0x11
        && (t->condition || t->opcode == 0x54d
            || t->opcode > 0x5bb && t->opcode < 0x71d && t->opcode != 0x627 && t->opcode != 0x63f
               && t->opcode != 0x6ae && t->opcode != 0x6af);
}

// @ 0x101cfb10 open 93% regalloc: with decode's 1st, WvmMdPrintInstr's 2nd and LiMdPrintValidInstr's 3rd argument dead (conv) and `frame align pad`, two things are left: the original ends the decode loop in a jump to its top, ours in a copy of the test, and length and the thread block have each other's register (esi, edi). With the loop test in an inline helper both agree, but offset and last then live elsewhere
__declspec(noinline) Tuple *LiPrintInstr(tagFUNC *f, Tuple *t, long *offset)
{
    char buffer[0x40];
    Tuple *last = t;
    switch (t->opcode) {
    case 0x517:
    case 0x54e:
    case 0x58f:
        return t;
    }
    int length = 0;
    if (State()->module->listing) {
        while (!State()->isWvm && (Opcode_dope[last->opcode] & 0x100)) {
            length += Decode(f, last, buffer, offset, length);
            last = last->next;
        }
        length += Decode(f, last, buffer, offset, length);
        if (State()->module->bytes)
            State()->functions->bytes(*offset, length, buffer);
        LiSetColumn(0x18);
        *offset += length;
    } else {
        LiSetColumn(8);
    }
    if (State()->isWvm) {
        WvmMdPrintInstr(t, 0);        // nothing reads the 2nd argument
        State()->functions->text(t, buffer, length);
    } else if (!LiMdPrintValidInstr(t, last, 0)) {
        return last;
    }
    NewLine();
    if (State()->listLevel == 2 && IsBranch(t)) {
        BranchCounts *counts = t->counts;
        if (counts && (counts->flags & 0x10)) {
            unsigned __int64 total = counts->taken + counts->notTaken;
            LiStartComment();
            if (total)
                State()->column += LiPrint("\t\ttaken %I64u(%u%%), not-taken %I64u(%u%%)",
                                           counts->taken, (unsigned)(counts->taken * 100 / total),
                                           counts->notTaken, (unsigned)(counts->notTaken * 100 / total));
            else
                State()->column += LiPrint("\t\ttaken %I64u, not-taken %I64u", counts->taken, counts->notTaken);
            NewLine();
        }
    }
    return last;
}

// Does the control flow leave block for its successor in the listing without a label or an instruction between them?
static __forceinline int FallsThrough(tagBLOCK *block)
{
    if (!Tuple::FindNextLabelOrInstrBB(block->head))
        return 1;
    Tuple *t = block->tail;
    do
        t = t->next;
    while (!(t->flags & 1) && t->kind != 0x1a && t->kind != 0x19 && t->kind != 0x18);
    return t->kind == 0x19 || t->kind == 0x18;
}

static __forceinline void MergeBlocks(tagFUNC *f)
{
    for (tagBLOCK *block = f->graph->last; block; block = block->prev) {
        if (!block->prev)
            break;
        Edge *succ = block->succs;
        tagBLOCK *follower;
        if (succ && !succ->next && (follower = block->next) == succ->to) {
            if (FallsThrough(block))
                FgMergeBlock(f, block, follower);
        } else if (!block->preds && KindOf(block->head->next) == 0x18 && !Tuple::FindNextLabelOrInstrBB(block->head)) {
            block = block->prev;
            FgMergeBlock(f, block, block->next);
        }
    }
}

// Finds the source line of t; true when that is in another file than the last.
static __forceinline unsigned char SetLine(tagFUNC *f, Tuple *t)
{
    tagSOURCEHASH *hash = 0;
    unsigned long address = t->line + f->firstLine;
    State()->line = LinVirtualToPhysicalExtended(address, &State()->file, &hash);
    return LiFSetNewFile();
}

// @ 0x1011b3f0 forced 0,97/1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,89,90,91,92,93,94,95,96,56,57,58,59,60,61,62,63,64,68,65,66,67,69,70,71,72,73,74,75,76,77,78,79,80,81,82,83,84,85,86,87,88; conv ?LiMdFuncInit@@YIXPAUtagFUNC@@@Z dead=0; conv ?FgBuildFlowGraphMinimal@@YIXPAUtagFUNC@@_N@Z dead=1; conv ?LiPrintLabel@@YIJPAUtagFUNC@@PAVTuple@@PAHPAK@Z dead=2; conv ?LiPrintInstr@@YIPAVTuple@@PAUtagFUNC@@PAV1@PAJ@Z dead=0; conv ?LiPrintBlock@@YIXPAUtagFUNC@@PAUtagBLOCK@@J@Z dead=0,2; frame align pad+callee; reg _symbol$1 ecx; reg _follower$1 edx; prio _follower$1 first
void LiListFunction(tagFUNC *f)
{
    int saved78 = f->field_78;
    int saved74 = f->field_74;
    int saved7c = f->field_7c;
    if (!State()->module->listing)
        return;
    LiDumpFuncOpts();
    LiMdFuncInit(f);
    if (State()->module->sourceLines)
        LiInitLineNumberList(f);
    if (State()->module->blocks) {
        if (State()->listLevel == 2 && (f->flags & 0x8000))
            State()->field_10744 = 0;
        FgBuildFlowGraphMinimal(f, false);
        MergeBlocks(f);
        FgNumberBlocksHelper(f->graph, f->symbol, 1);
    }
    State()->listingDone = 0;
    long offset = -1;
    unsigned long printed = 0;
    State()->line = printed;
    Tuple *next;
    for (Tuple *t = f->graph->first->head; t; t = next) {
        if (State()->module->blocks && t->kind == 0x19 && t->block && t->block->number > 0)
            LiPrintBlock(f, t->block, offset);
        if (t->flags & 1) {
            if (t->line)
                printed = SetLine(f, t) ? 0 : printed;
            unsigned long line = State()->line;
            if (printed != line && line != 0xfeefee && line != 0xf00f00) {
                printed = line;
                if (State()->module->sourceLines)
                    LiPrintAssocSrcLines(line);
                else
                    LiPrintLineNum(line);
            }
            next = LiPrintInstr(f, t, &offset)->next;
            continue;
        }
        next = t->next;
        switch (t->kind) {
        case 0x1a:
            offset = LiPrintLabel(f, t, 0, &printed);
            for (t = t->labels; t; t = t->next)
                LiPrintLabel(f, t, 0, &printed);
            break;
        case 0x18:
            State()->functions->functionEnd(f);
            break;
        case 0x17: {
            tagFUNC *function = t->function;
            unsigned isProfiled = IsProfiled(function->symbol);
            if (State()->isWvm) {
                WvmMdFuncBegin(function);
            } else {
                offset = f->symbol->offset;
                LiMdFuncBegin(function);
            }
            if (PogoMasterFlag == 1 && !(function->flags & 0x80000) && isProfiled) {
                unsigned flags = function->symbol->pogoFlags;
                if (flags & 0x400) {
                    LiStartComment();
                    State()->column += LiPrint(" External Pogo thunk for ");
                    LiPrintFeSym(f->symbol);
                    NewLine();
                } else if (State()->listLevel == 1 && !(flags & 0x800)) {
                    LiStartComment();
                    LiPrint(" %s probes", PogoProbeFlavorNames[function->symbol->extra->probeFlavor]);
                    NewLine();
                }
            }
            if (State()->listLevel == 2 && isProfiled && !(function->flags & 0x80000)) {
                __int64 count;
                State()->currentProfile = State()->profile;
                PogoGetProfileCount(0, &count);
                LiStartComment();
                LiPrint(" %I64u dynamic instrs", State()->dynamicInstrs);
                NewLine();
                LiStartComment();
                LiPrint(" entered %I64u times", count);
                NewLine();
            }
            for (Parameter *p = t->parameters; p; p = p->next) {
                if (p->kind == 1 && !(p->flags & 0x80) && p->symbol->kind != 1) {
                    LiStartComment();
                    State()->column += LiPrint(" ");
                    LiPrintBeSym(p->symbol);
                    LiPrint(" = %s", RegName[p->reg->reg]);
                    NewLine();
                }
            }
            if (State()->isWvm)
                offset += 0xc;
            if (t->line && SetLine(f, t))
                printed = 0;
            break;
        }
        case 0x16:
            if (t->opcode == 0x59f) {
                NewLine();
                LiStartComment();
                tagSYMBOL *symbol = t->symbol;
                if (symbol->kind == 0x20)
                    State()->column += LiPrint(" Scenario dead code below");
                else
                    tls_1f0.column += LiPrint(" User annotated segment '%s' below", symbol->name);
                NewLine();
            }
            break;
        }
    }
    f->field_74 = saved74;
    f->field_78 = saved78;
    f->field_7c = saved7c;
    State()->listingDone = 1;
    freemem(LISTING_POOL);
    if (State()->module->blocks)
        FgFreeExistingGraph(f);
    State()->segment = LiPrintSegEnd(State()->segment);
}
