// build: ltcg
// SwMdLowerJumpTable (switchmd.obj): turns a switch into an indirect branch through a table of labels.
#include <intrin.h>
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

extern "C" TupleType g_103fa868, g_103fa86c;
extern "C" tagSYMBOL *g_103fa6d8;                   // ImageBaseSsr
tagSYM *__fastcall SymMakeUserVar(tagSYMBOL *);

CHECKED_READ(line)
CHECKED_READ(tableIndex)

// The original loads the last value of a case into a register before each comparison.
static __forceinline int Read_last(CaseNode *node)
{
    int last = *(volatile int *)&node->last;
    __assume(last >= 0);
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
    tls_0.line = *(volatile unsigned short *)&where->line;
    _ReadWriteBarrier();
    if (Read_line(where) != 0)
        tls_0.sourceLine = func->firstLine + Read_line(where);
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

static __forceinline int StillContiguous(int contiguous, CaseNode *node)
{
    if (node->last != node->next->first - 1)
        return 0;
    return contiguous;
}

// @ 0x101023f0 open 89% regalloc: with frame align on, conv MakeLabelRef dead=1, spill _entry$1, reg _last$1#1 edx, reg t983 edx (the table pointer at SetLineFrom), reg t1013 ecx, prio t1013 first and prio _index$1 last, 11 instructions differ besides the block order: in the first loop the original loads entry into esi before the comparison with its last value and uses it up to the test of the next one, ours only in the inner loop (zero keeps esi around it); it compares index with the last value in edx there and in ecx in the second loop; and it has and ecx, edi; mov edi, ecx for contiguous. A second pointer (plain or read through volatile), seven spellings of the contiguous test, 194 swaps, guessed profiles and some 6000 combinations of register and priority lines do not give these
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

    Tuple *base = Tuple::MakeDataAddr(0x4fd, SymMakeUserVar(g_103fa6d8));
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
        CaseNode *entry = t->cases;
        if (entry != 0) {
            _ReadWriteBarrier();                    // keeps this test apart from the one at the end of the loop
            for (;;) {
                if (index < entry->first) {
                    int number = index++;
                    if (t->switchFlags & 2) {
                        EmitZero(where);
                    } else {
                        AddBranch(t->defaultLabel, branch);
                        EmitLabel(t->defaultLabel, number, base, where);
                    }
                    continue;
                }
                if (index <= Read_last(entry)) {
                    do
                        EmitLabel(entry->label, index, base, where);
                    while (index++ != Read_last(entry));
                }
                entry = entry->next;
                if (entry == 0)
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
            if (contiguous && node->next != 0)
                contiguous = StillContiguous(contiguous, node);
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
        CaseNode *node = t->cases;
        if (node != 0) {
            for (;;) {
                if (i < node->first) {
                    ++i;
                    EmitIndex(labels, where);
                    continue;
                }
                if (i <= Read_last(node)) {
                    do
                        EmitIndex(node->label->tableIndex, where);
                    while (i++ != Read_last(node));
                }
                node = node->next;
                if (node == 0)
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
