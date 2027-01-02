// build: ltcg
// SwMdLowerJumpTable (switchmd.obj): turns a switch into an indirect branch through a table of labels.
#include "module.h"
#include "func.h"
#include "block.h"
#include "accessors.h"
#include "context.h"
#include "tuple.h"

struct tagSYM;
struct tagSYMBOL;

#pragma pack(push, 1)
struct LabelInfo {
    char field_0[0x47];
    unsigned short flags;                           // 0x47; bit 0: the label's address is taken
};
#pragma pack(pop)

// One case of the switch: first..last go to label.
struct CaseNode {
    void *field_0;                                  // 0x00
    CaseNode *next;                                 // 0x04
    int field_8[2];                                 // 0x08
    int first;                                      // 0x10
    int last;                                       // 0x14
    Tuple *label;                                   // 0x18
};

extern TupleType g_103fa86c;
extern TupleType g_103fa868;
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> ImageBaseSsr;
tagSYM *__fastcall SymMakeUserVar(tagSYMBOL *);

CHECKED_READ(tableIndex)

// Each read a value of its own: with a plain node->last in the test for adjoining cases below, c2 combines its result
// with contiguous in the other register.
static __forceinline int LastOf(CaseNode *node)
{
    int last = node->last;
    return last;
}

// The body in src/tuple/search.cpp; the callers below rely on the registers it leaves alone.
__declspec(noinline) int __fastcall Tuple::IsInBranchList(Tuple *label, Tuple *branch)
{
    struct Entry { int field_0; Entry *next; int field_8[2]; Tuple *branch; };
    for (Entry *e = (Entry *)label->src; e != 0; e = e->next)
        if (e->branch == branch)
            return 1;
    return 0;
}

static __forceinline void AddBranch(Tuple *label, Tuple *branch)
{
    if (!Tuple::IsInBranchList(label, branch))
        Tuple::AddToBranchList(label, branch);
}

// New instructions belong to the line of where.
static __forceinline void SetLineFrom(tagFUNC *func, Tuple *where)
{
    CContext *state = &tlsContext;
    state->line = where->line;
    if (where->line != 0)
        state->sourceLine = func->firstLine + where->line;
}

static __forceinline void EmitLabel(Tuple *label, int n, Tuple *base, Tuple *where)
{
    Tuple *address = Tuple::MakeLabelRef(label, n);
    Tuple *entry = Tuple::MakeUnaryNoDst(0x74, g_103fa868, address, Tuple::InsertBefore, where);
    Tuple::AppendSrc(entry, base);
}

static __forceinline void EmitZero(Tuple *where)
{
    Tuple *zero = Tuple::MakeIntConst(g_103fa868, 0);
    Tuple::MakeUnaryNoDst(0x74, g_103fa868, zero, Tuple::InsertBefore, where);
}

static __forceinline void EmitIndex(int index, Tuple *where)
{
    Tuple::MakeUnaryNoDst(0x74, g_103fa86c, Tuple::MakeIntConst(g_103fa86c, index), Tuple::InsertBefore, where);
}

// Two returns in these: with `return index < node->first;` c2 moves the test to the end of the loop.
static __forceinline bool IsBefore(int index, CaseNode *node)
{
    if (index < node->first)
        return true;
    return false;
}

static __forceinline bool IsUpToLast(int index, CaseNode *node)
{
    if (index <= LastOf(node))
        return true;
    return false;
}

// @ 0x101023f0 forced 0,1,2,3,5,7,8,9,10,11,12,13,14,15,16,17,18,25,26,27,28,29,68,74,75,19,21,23,24,6,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,54,55,56,58,59,60,61,62,63,64,65,66,67,52,53,22/4,57,20,69,70,71,72,73; frame align on; conv ?MakeLabelRef@Tuple@@SIPAV1@PAV1@H@Z dead=1; reg t1039 ecx; reg t1040 ecx; prio t1039 first; cjoin _func$1 _index$1
void __fastcall SwMdLowerJumpTable(Tuple *t, tagFUNC *func)
{
    for (CaseNode *node = (CaseNode *)t->cases; node != 0; node = node->next)
        ((LabelInfo *)node->label->indirectSym_ptr)->flags |= 1;

    Tuple *where = 0;
    if (((unsigned &)tlsContext.separated) > 0)
        where = Tuple::FindNextOpcode(t, 0x59f);
    if (where == 0) {
        where = func->blocks_8_block->prev->last;
        while (where->kind != 0x18)
            where = where->prev;
    }

    Tuple *base = Tuple::MakeDataAddr(0x4fd, SymMakeUserVar(ImageBaseSsr.value));
    Tuple *branch;
    if (t->indexTable == 0) {
        branch = Tuple::MakeBranch(0x103, 0, t->src, 0, 0, Tuple::InsertBefore, t);
        Tuple *table = t->labelTable;
        Tuple::InsertBefore(where, table);
        Tuple::AddToBranchList(table, branch);
        for (CaseNode *node = (CaseNode *)t->cases; node != 0; node = node->next)
            AddBranch(node->label, branch);
        SetLineFrom(func, where);

        int index = 0;
        for (CaseNode *entry = (CaseNode *)t->cases; entry != 0; entry = entry->next) {
            while (IsBefore(index, entry)) {
                int number = index++;
                if (t->switchFlags & 2) {
                    EmitZero(where);
                } else {
                    AddBranch(t->defaultLabel, branch);
                    EmitLabel(t->defaultLabel, number, base, where);
                }
            }
            while (IsUpToLast(index, entry)) {
                EmitLabel(entry->label, index, base, where);
                if (index++ == LastOf(entry))
                    break;
            }
        }
    } else {
        branch = Tuple::MakeBranch(0x103, 0, t->src, 0, 0, Tuple::InsertBefore, t);
        Tuple *table = t->labelTable;
        Tuple::InsertBefore(where, table);
        Tuple::AddToBranchList(table, branch);
        Tuple::AddToBranchList(t->defaultLabel, branch);
        for (CaseNode *node = (CaseNode *)t->cases; node != 0; node = node->next)
            AddBranch(node->label, branch);

        // Number the labels that differ; a negative number is one that is not in the table yet.
        for (CaseNode *node = (CaseNode *)t->cases; node != 0; node = node->next)
            node->label->tableIndex = 0;
        int labels = 0;
        for (CaseNode *node = (CaseNode *)t->cases; node != 0; node = node->next) {
            if (Read_tableIndex(node->label) == 0)
                node->label->tableIndex = (unsigned short)-++labels;
        }
        SetLineFrom(func, where);

        int contiguous = 1;
        for (CaseNode *node = (CaseNode *)t->cases; node != 0; node = node->next) {
            Tuple *label = node->label;
            if ((short)Read_tableIndex(label) < 0) {
                label->tableIndex = (unsigned short)(0xffff - Read_tableIndex(label));
                EmitLabel(label, label->tableIndex, base, where);
            }
            if (contiguous && node->next != 0 && LastOf(node) != node->next->first - 1)
                contiguous = 0;
        }
        if (!contiguous) {
            if (t->switchFlags & 2)
                EmitZero(where);
            else
                EmitLabel(t->defaultLabel, 0, base, where);
        }

        Tuple *indexTable = t->indexTable;
        Tuple::InsertBefore(where, indexTable);
        Tuple::AddToBranchList(indexTable, branch);
        int i = 0;
        for (CaseNode *node = (CaseNode *)t->cases; node != 0; node = node->next) {
            while (IsBefore(i, node)) {
                ++i;
                EmitIndex(labels, where);
            }
            while (IsUpToLast(i, node)) {
                EmitIndex(node->label->tableIndex, where);
                if (i++ == LastOf(node))
                    break;
            }
        }
    }

    if (tlsContext.profileMode == 2 && (tlsContext.module->flags_u8 & 0x20)) {
        Tuple *link = t->branches;
        branch->branches = link;
        link->branches = t;
        Tuple::Unlink(t);
        for (CaseNode *node = (CaseNode *)t->cases; node != 0; node = node->next)
            Tuple::RemoveFromBranchList(node->label, (Tuple *)node);        // the original passes the case, not t
        Tuple::RemoveFromBranchList(t->defaultLabel, t);
    } else {
        Tuple::RemoveSwitch(t);
    }
}
