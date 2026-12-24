// build: ltcg
// Global optimiser: a jump to a compare whose result is known on that path goes straight to
// where the compare would go.

struct tagSYMBOL;
struct tagBLOCK;
struct tagFUNC;
struct tagARC;
struct tagGOPTLIST;
struct tagGRAPH;
struct tagGRAPHNODE;
struct tagGRAPHEDGE;

enum tagMEMPOOL { tagMEMPOOL_0 = 0 };

enum TupleKind { TK_BRANCH = 0x11, TK_SWITCH = 0x13, TK_LABEL = 0x1a };

#pragma pack(push, 1)
class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    unsigned long opcode;                           // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d: 1: an instruction
    char field_e[0xa];                              // 0x0e
    union {
        Tuple *prev;                                // 0x18
        Tuple *caseLabel;                           // of a switch's case
    };
    int field_1c;                                   // 0x1c
    unsigned short line;                            // 0x20
    unsigned short field_22;                        // 0x22
    tagSYMBOL *symbol;                              // 0x24
    tagBLOCK *labelBlock;                           // 0x28: of a label
    int field_2c;                                   // 0x2c
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    int field_38;                                   // 0x38
    union {
        Tuple *field_3c;                            // 0x3c: of a branch: set when it is conditional
        Tuple *defaultLabel;                        // of a switch
    };
    Tuple *cases;                                   // 0x40: of a switch

    static Tuple *FindPrevLabelOrInstrBB(Tuple *t);
    static Tuple *FindPrevInstrBB(Tuple *t);
    static Tuple *FindNextInstr(Tuple *t);
    static void InsertAfter(Tuple *where, Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
    static void ReplaceBranchTarget(Tuple *t, Tuple *dest, int flag);
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *MakeLabel(tagSYMBOL *sym);
};

struct tagSYMBOL {
    char field_0[0x37];                             // 0x00
    Tuple *label;                                   // 0x37
};

struct tagBLOCK {
    tagBLOCK *next;                                 // 0x00
    char field_4[0x18];                             // 0x04
    Tuple *marker;                                  // 0x1c
    Tuple *last;                                    // 0x20
};

struct tagARC {
    tagARC *nextOut;                                // 0x00
    tagARC *nextIn;                                 // 0x04
    tagBLOCK *source;                               // 0x08
    tagBLOCK *destination;                          // 0x0c
};

struct tagFUNC {
    char field_0[8];                                // 0x00
    tagGRAPH *graph;                                // 0x08
    char field_c[0x3c];                             // 0x0c
    int firstLine;                                  // 0x48
};

struct GoptThreadState {
    char field_e0[0xdcb0 - 0xe0];                   // 0xe0
    int currentLine;                                // 0xdcb0
    char field_dcb4[8];                             // 0xdcb4
    int currentLineOffset;                          // 0xdcbc
    char field_dcc0[0x1b8];                         // 0xdcc0
    tagGOPTLIST *changedBlocks;                     // 0xde78
    char field_de7c[0x28c0];                        // 0xde7c
    int foldMode;                                   // 0x1073c: 2: a profile is applied
};
#pragma pack(pop)

// The thread's variables from offset 0xe0 on, where the link of this file puts them.
extern __declspec(thread) GoptThreadState tls_e0;

tagSYMBOL *__fastcall newlabel();
tagGRAPHEDGE *__fastcall GrFindEdge(tagGRAPHNODE *from, tagGRAPHNODE *to);
void __fastcall GrDeleteEdge(tagGRAPH *graph, tagGRAPHEDGE *edge);
tagARC *__fastcall FgAddArc(tagFUNC *func, tagBLOCK *src, tagBLOCK *dst);
tagGOPTLIST *__fastcall GoptListPush(tagGOPTLIST *list, void *item);
Tuple *__fastcall FgMakeGoto(Tuple *from, Tuple *to);
void __fastcall PogoFgFixRedirectedCompare(Tuple *branch, Tuple *instr, int a, int b);

static __forceinline int IsCondBranch(Tuple *t)
{
    return t->field_3c || t->opcode == 0x54d
        || (t->opcode > 0x5bb && t->opcode < 0x71d && t->opcode != 0x627 && t->opcode != 0x63f
            && t->opcode != 0x6ae && t->opcode != 0x6af);
}

static __forceinline int IsGoto(Tuple *t)
{
    return t->kind == TK_BRANCH && !IsCondBranch(t);
}

// The mask in a local keeps the `and` of the test.
static __forceinline int IsBranchOrSwitch(Tuple *t)
{
    int mask = (1 << t->kind) & (1 << TK_BRANCH | 1 << TK_SWITCH);
    if (!mask)
        return 0;
    return mask;
}

static __forceinline Tuple *BranchLabel(Tuple *t)
{
    return t->src->symbol->label;
}

static __forceinline unsigned short LineOf(Tuple *t)
{
    __assume(t != 0);
    return t->line;
}

static __forceinline void SetCurrentLine(Tuple *t, tagFUNC *func)
{
    tls_e0.currentLineOffset = LineOf(t);
    if (LineOf(t))
        tls_e0.currentLine = LineOf(t) + func->firstLine;
}

// @ 0x10162520 forced 0,17,18,25,26,32,33,34,1,2,3,20,27,28,29,49,50,53,54,55,41,42,7,8,10,19,11,12,15,16,13,14,21,4,5,6,22,23,43,45,46,35,36,38,39,57,9,66,68,69,51,40,59,60,78,58~,24,30,31,47,48,61,52,56/62,63,73,74,79,80,81,91,92,64,65,75,76,77,88,89,90,67,82,83,84,93,94,95,99,100,101,44,70,71,72,85,86,87,96,97,98,37,102,103; speed off; counts entry=10000000 fill L57#1=9999999/1 L63#1=9999999/1
tagARC *__fastcall GoptRedirectConstantCompareJump(tagFUNC *func, tagARC *arc, Tuple *use, int taken,
                                                   tagBLOCK *dest, Tuple *copy)
{
    tagBLOCK *source = arc->source;
    tagBLOCK *destination = arc->destination;
    Tuple *label = destination->marker->next;

    // Where the compare goes when its result is known.
    Tuple *target;
    if (taken) {
        target = BranchLabel(use);
    } else if (IsGoto(use->next)) {
        target = BranchLabel(use->next);
    } else {
        target = use->next->next;
        if (target->kind != TK_LABEL) {
            SetCurrentLine(use, func);
            target = Tuple::MakeLabel(newlabel());
            Tuple::InsertAfter(use->next, target);
            target->labelBlock = dest->next;
        }
    }

    // The branch at the end of the source block that goes to the compare.
    Tuple *branch = Tuple::FindPrevLabelOrInstrBB(source->last);
    int isSwitch = 0;
    int redirect = 1;
    if (branch && IsGoto(branch)) {
        Tuple *prev = Tuple::FindPrevInstrBB(branch);
        if (BranchLabel(branch) != label) {
            if (prev->opcode == 0x512)
                prev = Tuple::FindPrevInstrBB(prev);
            branch = prev;
        } else if (prev && prev->kind == TK_BRANCH && IsCondBranch(prev) && BranchLabel(prev) == label) {
            branch = prev;
        }
    } else if (branch && IsBranchOrSwitch(branch)
               && !(branch->kind == TK_BRANCH && IsCondBranch(branch) && BranchLabel(branch) != label)) {
        if (branch->kind == TK_SWITCH) {
            isSwitch = 1;
            if (copy) {
                Tuple::InsertBefore(branch, Tuple::Copy(copy, tagMEMPOOL_0));
                copy = 0;
            }
            if (branch->defaultLabel != label) {
                for (branch = branch->cases; branch; branch = branch->next) {
                    if (branch->caseLabel == label)
                        break;
                }
            }
        }
    } else {
        // The block falls through into the compare: give it a goto.
        SetCurrentLine(Tuple::FindNextInstr(source->last), func);
        branch = FgMakeGoto(target, source->last);
        redirect = 0;
    }

    if (tls_e0.foldMode == 2)
        PogoFgFixRedirectedCompare(branch, use, target == BranchLabel(use), redirect == 0);
    if (copy)
        Tuple::InsertBefore(branch, Tuple::Copy(copy, tagMEMPOOL_0));
    if (redirect)
        Tuple::ReplaceBranchTarget(branch, target, 1);
    if (destination == target->labelBlock)
        return arc->nextOut;

    // A switch can have several arcs to the same block.
    do {
        arc = (tagARC *)GrFindEdge((tagGRAPHNODE *)source, (tagGRAPHNODE *)destination);
        if (!arc)
            break;
        GrDeleteEdge(func->graph, (tagGRAPHEDGE *)arc);
        arc = FgAddArc(func, source, target->labelBlock);
        // Through a pointer: with the address taken, the store to currentLineOffset may change t->line, which
        // is therefore read again.
        tagGOPTLIST **changed = &tls_e0.changedBlocks;
        *changed = GoptListPush(*changed, destination);
    } while (isSwitch);
    return arc;
}

// The same body as in tuple/navigation.cpp: the caller relies on edx, which it leaves alone.
Tuple *Tuple::FindPrevLabelOrInstrBB(Tuple *t)
{
    for (t = t->prev; t; t = t->prev) {
        if (t->flags & 1)
            return t;
        if (t->kind == 0x18)
            break;
        if (t->kind == TK_LABEL)
            return t;
    }
    return 0;
}
