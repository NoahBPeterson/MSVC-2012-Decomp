// build: ltcg
// SwMdLowerJumpTable (switchmd.obj): turns a switch into an indirect branch through a table of labels.
#include "accessors.h"

class Tuple;
struct tagSYM;
struct tagSYMBOL;

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};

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

class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char field_d[3];
    TupleType type;                                 // 0x10
    int field_14;                                   // 0x14
    Tuple *prev;                                    // 0x18
    int field_1c;                                   // 0x1c
    unsigned short line;                            // 0x20
    unsigned short field_22;                        // 0x22
    unsigned short tableIndex;                      // 0x24, of a label: its place in the jump table
    unsigned short field_26;                        // 0x26
    Tuple *field_28;                                // 0x28, links the branch and the switch it came from
    LabelInfo *info;                                // 0x2c, of a label
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    int field_38;                                   // 0x38
    Tuple *defaultLabel;                            // 0x3c, of a switch, as is all that follows
    CaseNode *cases;                                // 0x40
    Tuple *indexTable;                              // 0x44, 0 when the label table is indexed directly
    Tuple *labelTable;                              // 0x48
    int field_4c;                                   // 0x4c
    unsigned char switchFlags;                      // 0x50; bit 1: there is no default

    static Tuple *__fastcall FindNextOpcode(Tuple *, unsigned long);
    static Tuple *__fastcall MakeDataAddr(unsigned long, tagSYM *);
    static Tuple *__fastcall MakeBranch(unsigned long, unsigned char, Tuple *, Tuple *, Tuple *,
                                        void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static void __fastcall InsertBefore(Tuple *, Tuple *);
    static Tuple *__fastcall AddToBranchList(Tuple *label, Tuple *branch);
    static int __fastcall IsInBranchList(Tuple *label, Tuple *branch);
    static void __fastcall RemoveFromBranchList(Tuple *label, Tuple *branch);
    static Tuple *__fastcall MakeLabelRef(Tuple *label, int);
    static Tuple *__fastcall MakeIntConst(TupleType, __int64);
    static Tuple *__fastcall MakeUnaryNoDst(unsigned long, TupleType, Tuple *,
                                            void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *__fastcall AppendSrc(Tuple *, Tuple *);
    static void __fastcall Unlink(Tuple *);
    static void __fastcall RemoveSwitch(Tuple *);
};

struct tagBLOCK {
    int field_0;
    tagBLOCK *next;                                 // 0x04
    int field_8[6];
    Tuple *last;                                    // 0x20
};

struct tagFUNC {
    char field_0[8];
    tagBLOCK *field_8;                              // 0x08
    char field_c[0x3c];
    int firstLine;                                  // 0x48
};

struct CompilerOptions { char field_0[0x394]; unsigned char flags; };

struct ThreadState {
    char field_0[0x850];
    CompilerOptions *options;                       // 0x850
    char field_854[0xdcb0 - 0x854];
    int sourceLine;                                 // 0xdcb0
    char field_dcb4[0xdcbc - 0xdcb4];
    int line;                                       // 0xdcbc
    char field_dcc0[0x1073c - 0xdcc0];
    int field_1073c;                                // 0x1073c
    char field_10740[0x107fc - 0x10740];
    unsigned field_107fc;                           // 0x107fc
};
__declspec(thread) ThreadState tls_0;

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
    ThreadState *state = &tls_0;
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
    for (CaseNode *node = t->cases; node != 0; node = node->next)
        node->label->info->flags |= 1;

    Tuple *where = 0;
    if (tls_0.field_107fc > 0)
        where = Tuple::FindNextOpcode(t, 0x59f);
    if (where == 0) {
        where = func->field_8->next->last;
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
        for (CaseNode *node = t->cases; node != 0; node = node->next)
            AddBranch(node->label, branch);
        SetLineFrom(func, where);

        int index = 0;
        for (CaseNode *entry = t->cases; entry != 0; entry = entry->next) {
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
        for (CaseNode *node = t->cases; node != 0; node = node->next)
            AddBranch(node->label, branch);

        // Number the labels that differ; a negative number is one that is not in the table yet.
        for (CaseNode *node = t->cases; node != 0; node = node->next)
            node->label->tableIndex = 0;
        int labels = 0;
        for (CaseNode *node = t->cases; node != 0; node = node->next) {
            if (Read_tableIndex(node->label) == 0)
                node->label->tableIndex = (unsigned short)-++labels;
        }
        SetLineFrom(func, where);

        int contiguous = 1;
        for (CaseNode *node = t->cases; node != 0; node = node->next) {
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
        for (CaseNode *node = t->cases; node != 0; node = node->next) {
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

    if (tls_0.field_1073c == 2 && (tls_0.options->flags & 0x20)) {
        Tuple *link = t->field_28;
        branch->field_28 = link;
        link->field_28 = t;
        Tuple::Unlink(t);
        for (CaseNode *node = t->cases; node != 0; node = node->next)
            Tuple::RemoveFromBranchList(node->label, (Tuple *)node);        // the original passes the case, not t
        Tuple::RemoveFromBranchList(t->defaultLabel, t);
    } else {
        Tuple::RemoveSwitch(t);
    }
}
