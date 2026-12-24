// misc.obj: MscCxxGenChkHelper and MscFixGotoLinenumber; getflags.obj: substr.

struct tagFUNC;
struct tagSYMBOL;
struct tagSYM;

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;                               // 0x00
    Tuple *next;                                // 0x04
    unsigned long opcode;                       // 0x08
    unsigned char kind;                         // 0x0c
    unsigned char flags;                        // 0x0d
    unsigned char field_e;                      // 0x0e
    unsigned char condition;                    // 0x0f
    TupleType type;                             // 0x10
    int field_14;                               // 0x14
    Tuple *prev;                                // 0x18
    void *field_1c;                             // 0x1c
    unsigned short line;                        // 0x20
    unsigned short field_22;                    // 0x22
    tagSYM *sym;                                // 0x24
    int field_28;                               // 0x28
    int field_2c;                               // 0x2c
    Tuple *src;                                 // 0x30
    Tuple *dst;                                 // 0x34
    int field_38;                               // 0x38
    int field_3c;                               // 0x3c

    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *MakeLabel(tagSYMBOL *sym);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeTmpCompare(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                 void (__fastcall *fn)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeBranch(unsigned long opcode, unsigned char cond, Tuple *a, Tuple *b, Tuple *c,
                             void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                            void (__fastcall *fn)(Tuple *, Tuple *), Tuple *c);
    static Tuple *FindNextInstr(Tuple *t);
    static unsigned long FindPrevLineOffset(Tuple *t);
};

// A reference to a label: one per branch that targets it, listed from the label tuple's src (+0x30).
struct BranchRef {
    void *field_0;
    BranchRef *next;                            // 0x04
    char pad_8[8];
    Tuple *branch;                              // 0x10
    int field_14;
    unsigned mark;                              // 0x18
};

// The symbol of a branch's target operand (src +0x24).
#pragma pack(push, 1)
struct BranchTargetSym {
    char pad_0[0x37];
    Tuple *label;                               // 0x37
};
#pragma pack(pop)

struct tagARC;
struct tagBLOCK {
    tagBLOCK *next;                             // 0x00
    tagBLOCK *prev;                             // 0x04
    tagARC *incoming;                           // 0x08
    tagARC *outgoing;                           // 0x0c
    char field_10[12];                          // 0x10
    Tuple *marker;                              // 0x1c
    Tuple *last;                                // 0x20
};
struct tagFLOWGRAPH {
    tagBLOCK *first;                            // 0x00
    tagBLOCK *last;                             // 0x04
};

// The thread-local compiler state, at offset 0 of the thread block.
struct tagMOD {
    char field_0[0x394];
    union {
        unsigned flags;                         // 0x394
        unsigned char flagByte;                 // its low byte, read on its own
    };
};
struct ThreadState {
    char field_0[0x850];
    tagMOD *mod;                                // 0x850
};
extern __declspec(thread) ThreadState tls_0;

struct tagFUNC {
    tagSYMBOL *symbol;                          // 0x00
    int field_4;                                // 0x04
    tagFLOWGRAPH *graph;                        // 0x08
};

// Tuple kinds and the branch opcodes (as fgopt's tail merging reads them).
enum {
    KIND_RETURN = 0x0f,
    KIND_BRANCH = 0x11,
    KIND_SWITCH = 0x13,
    KIND_BLOCK = 0x19,
    KIND_LABEL = 0x1a,
};
enum { OPCBRANCH = 0x54d };

#define IS_CBRANCH_OP(op)                                                                       \
    ((op) == OPCBRANCH || ((op) > 0x5bb && (op) < 0x71d && (op) != 0x627 && (op) != 0x63f &&   \
                           (op) != 0x6ae && (op) != 0x6af))
#define IS_CBRANCH(t) ((t)->field_3c || IS_CBRANCH_OP((unsigned long)(t)->opcode))
#define IS_GOTO(t) ((t)->kind == KIND_BRANCH && !IS_CBRANCH(t))

tagSYMBOL *funcnewlabel(tagFUNC *);

#include "accessors.h"
CHECKED_READ(line)

// Whether a branch to the label stands on a later line.
static __forceinline bool HasLaterBranch(Tuple *label, Tuple *next)
{
    unsigned short line = Read_line(next);
    for (BranchRef *ref = (BranchRef *)label->src; ref; ref = ref->next) {
        Tuple *branch = ref->branch;
        if (branch->kind == KIND_BRANCH && branch->line > line && branch->line && line)
            return true;
    }
    return false;
}

// @ 0x10096bd0 forced 0,1,42,2,3,4,39,40,41,5,6,7,13,14,15,16,25,26,27,28,38,29,30,31,37,32,33,36,17,18,19,34,35/8,9,10,11,12,20,21,22,23,24; reg _nextInstr$1 edi; reg t426 edx
void __fastcall MscFixGotoLinenumber(tagFUNC *func)
{
    if (!(tls_0.mod->flags & 0x1000) && !(tls_0.mod->flagByte & 1))
        return;
    for (Tuple *t = func->graph->last->last; t; t = t->prev) {
        if (!IS_GOTO(t))
            continue;
        Tuple *nextInstr = Tuple::FindNextInstr(t);
        if (!nextInstr || t->line != nextInstr->line || !t->line)
            continue;
        if (IS_GOTO(nextInstr))
            continue;
        Tuple *label = t->next;
        if (label && label->kind == KIND_LABEL) {
            Tuple *labelNext = label->next;
            Tuple *after = ((BranchTargetSym *)t->src->sym)->label->next;
            if (after) {
                // The checked reads keep the tests for 0 after both comparisons.
                if (Read_line(after) == Read_line(labelNext) && Read_line(after)
                    && Read_line(labelNext)) {
                    if (HasLaterBranch(label, labelNext))
                        continue;
                }
            }
        }
        t->line = (unsigned short)Tuple::FindPrevLineOffset(t);
    }
}

// ---- getflags.obj ----

typedef unsigned short WChar;

struct cmdtab {
    WChar *name;                    // 0x00
    int *value;                     // 0x04: what the option writes, read as the type's own table
    unsigned char code;             // 0x08
    unsigned char flags;            // 0x09
    char field_a[2];                // 0x0a
};

// The 12-byte entries the letter options of one command table point at.
struct CmdLetter {
    int letter;                     // 0x00: a character, 0 ends the table
    int kind;                       // 0x04
    int *target;                    // 0x08
};

// The 16-byte entries of a string option's table.
struct CmdString {
    WChar *name;                    // 0x00
    int kind;                       // 0x04
    int *target;                    // 0x08
    int value;                      // 0x0c
};

extern WChar *g_103f9894;
extern const WChar g_1003a688[];

int __fastcall getnumber(const WChar *text);
int __fastcall tailsubstr(const WChar *a, const WChar *b, int);
WChar *__fastcall p2wcsdup(const WChar *s);
void __fastcall assert(const WChar *file, int line);
__declspec(noreturn) void __cdecl fatal(int, ...);

void __fastcall substr(const cmdtab *cmd, const WChar *str, int len);

