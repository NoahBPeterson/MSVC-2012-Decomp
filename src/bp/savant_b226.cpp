// Functions of bp.obj, sehgenw.obj and ptinl.obj. The instruction list and the
// thread state are declared here as each function reads them.
#include "accessors.h"

class TupleType {
public:
    unsigned bits;           // 0x00
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagFUNC;
struct tagBLOCKLIST;
struct tagBV;
struct tagSEHINFO;
struct tagEXCEPTINFO;
struct casenode_st;
struct tagPROBEINFO;

class Tuple {
public:
    void *vtable;                                      // 0x00
    Tuple *next;                                       // 0x04
    int opcode;                                        // 0x08
    unsigned char kind;                                // 0x0c
    unsigned char flags;                               // 0x0d
    unsigned char field_e;                             // 0x0e
    unsigned char condition;                           // 0x0f
    TupleType type;                                    // 0x10
    int field_14;                                      // 0x14
    union { Tuple *prev; Tuple *ud_link; };             // 0x18
    union { tagBLOCK *block; unsigned field_1c; };      // 0x1c
    unsigned short line;                               // 0x20
    unsigned short field_22;                            // 0x22
    union { int field_24; tagSYM *sym; };               // 0x24
    int field_28;                                      // 0x28
    union { int field_2c; tagSYM *indirectSym; Tuple *parameters; };  // 0x2c
    Tuple *src;                                        // 0x30
    Tuple *dst;                                        // 0x34
    int field_38;                                      // 0x38
    union { int field_3c; Tuple *condSetterList; };     // 0x3c
    int field_40;                                      // 0x40
    int field_44;                                      // 0x44
    unsigned short field_48;                           // 0x48
    unsigned short field_4a;                            // 0x4a
    int field_4c;                                      // 0x4c
    int field_50;                                      // 0x50
    int field_54;                                      // 0x54

    static Tuple *__fastcall FindNext(Tuple *, unsigned char);
    static Tuple *__fastcall FindNextLabelOrInstr(Tuple *);
    static Tuple *__fastcall MakeLabel(tagSYMBOL *);
    static void __fastcall InsertBefore(Tuple *, Tuple *);
    static void __fastcall InsertAfter(Tuple *, Tuple *);
    static void __fastcall ReplaceBranchTarget(Tuple *, Tuple *, int);
    static void __fastcall MoveRangeBefore(Tuple *, Tuple *, Tuple *);
    static Tuple *__fastcall MakeBranch(unsigned long, unsigned char, Tuple *, Tuple *, Tuple *,
                                        void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *__fastcall MakeIntConst(TupleType, __int64);
    static Tuple *__fastcall MakeSym(unsigned long, TupleType, tagSYM *);
    static Tuple *__fastcall MakeUnary(unsigned long, TupleType, Tuple *, Tuple *,
                                       void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *__fastcall MakeTmpCompare(unsigned long, TupleType, Tuple *, Tuple *,
                                            void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *__fastcall MakeTmpVar(TupleType);
    static Tuple *__fastcall FindDstSym(Tuple *, tagSYM *);
    static void __fastcall Remove(Tuple *, int);
    static Tuple *__fastcall FindOrMakeAnAdjacentLabel(Tuple *);
};

// A symbol, as the tuple fields see it
#pragma pack(push, 1)
struct tagSYM {
    char field_0[8];         // 0x00
    int field_8;             // 0x08
    char field_c[0x2b];      // 0x0c
    Tuple *label;            // 0x37
};
#pragma pack(pop)

extern TupleType g_103ea4a0;
extern TupleType g_103fa150;
char *__fastcall getmem(unsigned, unsigned);

// ---- bp.obj: BpBlockProbabilities ----

// The edge of a block's successor list
struct Edge {
    Edge *next;              // 0x00
    int field_4;             // 0x04
    tagBLOCK *from;          // 0x08
    tagBLOCK *to;            // 0x0c
    char field_10[0x18];     // 0x10
    __int64 probability;     // 0x28
};

// The basic block, as these functions read it
struct tagBLOCK {
    tagBLOCK *next;          // 0x00
    char field_4[8];         // 0x04
    Edge *succs;             // 0x0c
    char field_10[8];        // 0x10
    unsigned char field_18;  // 0x18
    char field_19[3];        // 0x19
    Tuple *first;            // 0x1c
    Tuple *end;              // 0x20
    char field_24[0x94];     // 0x24
    unsigned id;             // 0xb8
    char field_bc[0x14];     // 0xbc
    int field_d0;            // 0xd0
    int field_d4;            // 0xd4
};

// The compiler thread state, laid out from offset 0 as the original reads it.
struct CommonState {
    CommonState *next;       // 0x00
    int state;               // 0x04
    int last;                // 0x08
};
struct DbListEntry {
    DbListEntry *next;       // 0x00
    tagSYM *field_4;         // 0x04
    __int64 count;           // 0x08
    char field_10[0xc];      // 0x10
    Tuple *field_1c;         // 0x1c
};
struct ThreadBlock {
    char field_0[0xdb14];
    Tuple *field_db14;       // 0xdb14
    char field_db18[0x34];
    DbListEntry *field_db4c; // 0xdb4c
    char field_db50[0xdd48 - 0xdb50];
    int field_dd48;          // 0xdd48
    char field_dd4c[0x1073c - 0xdd4c];
    int field_1073c;         // 0x1073c
    char field_10740[0x12988 - 0x10740];
    CommonState *field_12988; // 0x12988
    CommonState *field_1298c; // 0x1298c
    int field_12990;         // 0x12990
    char field_12994[0x129a4 - 0x12994];
    tagSEHINFO *field_129a4;  // 0x129a4
    tagSEHINFO *field_129a8;  // 0x129a8
};
__declspec(thread) ThreadBlock tls_0;

// One branch-prediction heuristic and the profile bits it sets
typedef int (__fastcall *BpTestFn)(tagBLOCK *, tagBLOCK *);
struct BpHeuristic {
    double weight;           // 0x00
    BpTestFn test;           // 0x08
    int maskA;               // 0x10
    int maskB;               // 0x14
    int field_18;            // 0x18
    int field_1c;            // 0x1c
};
extern BpHeuristic g_100061b8[];

double DSCombine(double a, double b);
void __fastcall BpAnnotateBranchTuple(Tuple *, tagBLOCK *);
void __fastcall BpAnnotateSwitchTuple(Tuple *, tagBLOCK *);

// The opcodes the pogo pass treats apart from ordinary branches
static __forceinline int BpIsEhOpcode(unsigned op)
{
    return op <= 0x5bb || op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}

static __forceinline void BpSpreadEvenly(Edge *e, int n)
{
    int share = 100000000 / n;
    for (; e; e = e->next)
        e->probability = share;
}

void __fastcall BpBlockProbabilities(tagBLOCK *block);

// ---- sehgenw.obj: ComEhRecalcStates - recompute the EH state of every tuple ----

// A tuple's EH record, and the sub-records it points at
struct EhState {
    char field_0[0x10];      // 0x00
    int field_10;            // 0x10
    int field_14;            // 0x14
    int field_18;            // 0x18
    char field_1c[0xc];      // 0x1c
    int field_28;            // 0x28
    int field_2c;            // 0x2c
};
struct tagSEHINFO {
    union {
        tagSEHINFO *nextLink;   // 0x00: a list link
        EhState *state;         // 0x00: the state record
    };
    char field_4[4];         // 0x04
    union {
        EhState *field_8;       // 0x08
        tagSEHINFO *outer;      // 0x08: the link of the list of open __try blocks
    };
    int field_c;             // 0x0c
    EhState *field_10;       // 0x10
    int field_14;            // 0x14
    int field_18;            // 0x18
    char field_1c[4];        // 0x1c
    Tuple *field_20;         // 0x20
    char field_24[0x1c];     // 0x24
    unsigned flags;          // 0x40
};

struct tagBLOCKLIST {
    tagBLOCK *first;         // 0x00
    tagBLOCK *last;          // 0x04
};
struct tagFUNC {
    char field_0[8];
    tagBLOCKLIST *blocks;    // 0x08
};

// What a label tuple's field_2c points at; only the EH state is written here.
#pragma pack(push, 1)
struct LabelInfo {
    char field_0[0x3b];
    int ehState;             // 0x3b
};
#pragma pack(pop)

int __fastcall ComEHState();
int __fastcall ComEHStatePush();
tagSEHINFO *__fastcall TCFenclosingSEHTry();
tagSEHINFO *__fastcall TCFenclosingSEHTryOrHandler();
tagEXCEPTINFO *__fastcall TCFgetCatch();
void __fastcall TCFpushSEH(tagSEHINFO *);
void __fastcall TCFpushCatch(tagEXCEPTINFO *);
tagSYMBOL *__fastcall newlabel();
unsigned long __fastcall MapOpcode(unsigned long);

static __forceinline CommonState *EhPop()
{
    CommonState *p = tls_0.field_1298c;
    tls_0.field_1298c = p->next;
    p->next = tls_0.field_12988;
    tls_0.field_12988 = p;
    return p;
}

// Read through an accessor: the original loads the list head once and then copies it to a second register.
CHECKED_READ(field_129a4)

// Closes the innermost __try or catch: its record goes to the list of closed ones.
static __forceinline void TCFpop()
{
    tagSEHINFO *outer = Read_field_129a4(&tls_0)->outer;
    Read_field_129a4(&tls_0)->outer = tls_0.field_129a8;
    tls_0.field_129a8 = tls_0.field_129a4;
    tls_0.field_129a4 = outer;
}

// @ 0x10183b80 forced 0,1,2,3,27,28,51,29,31,50,4,5,6,26,30,32,33,45,46,43,44,49,47,48,52/7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,34,35,36,37,38,39,40,41,42; frame align pad; reg t802 ecx; reg t808 ecx; reg t813 ecx; reg _found$1 eax; reg _depth$1 ecx
void __fastcall ComEhRecalcStates(tagFUNC *func)
{
    tls_0.field_1298c = 0;
    tls_0.field_12988 = 0;
    tls_0.field_12990 = tls_0.field_dd48;
    tls_0.field_129a8 = 0;
    tls_0.field_129a4 = 0;
    Tuple *end = func->blocks->last->end;
    Tuple *t = func->blocks->first->first->next;
    while (t != end) {
        Tuple *next = t->next;
        switch (t->opcode) {
        case 0x548: {
            Tuple *found = Tuple::FindNextLabelOrInstr(t);
            if (found == t->src->sym->label) {
                int depth = 0;
                Tuple *u;
                for (u = found->next; u; u = u->next) {
                    if (u->kind == 0x16) {
                        if (u->opcode == 0x5a3)
                            depth++;
                        else if (u->opcode == 0x5a4)
                            depth--;
                    } else if (u->flags & 1) {
                        if (u->opcode == 0x547 && depth == 0)
                            break;
                        if (u->opcode == 0x548) {
                            Tuple *target = u->src->sym->label;
                            if (Tuple::FindNextLabelOrInstr(u) != target)
                                break;
                        }
                    }
                }
                tagSEHINFO *entry = ((tagSEHINFO *)TCFgetCatch())->nextLink;
                while (entry->nextLink)
                    entry = entry->nextLink;
                Tuple *where = Tuple::FindNextLabelOrInstr(entry->field_20);
                Tuple *label = Tuple::MakeLabel(newlabel());
                Tuple::InsertBefore(where, label);
                Tuple::ReplaceBranchTarget(t, label, 0);
                Tuple::MoveRangeBefore(where, found, u);
            }
            t->opcode = MapOpcode(0x547);
            next = t->next;
            break;
        }
        case 0x57e:
            TCFpushCatch((tagEXCEPTINFO *)t->field_3c);
            break;
        case 0x589:
            TCFpop();
            break;
        }
        t = next;
    }
    for (t = func->blocks->first->first; t; t = t->next) {
        if (t->kind == 0x1a) {
            ((LabelInfo *)t->field_2c)->ehState = ComEHState();
        } else if (t->kind == 0x14) {
            tagSEHINFO *r;
            switch (t->opcode) {
            case 0x56d:
                r = (tagSEHINFO *)t->field_3c;
                tagSEHINFO *enclosing;
                r->field_c = ComEHStatePush();
                enclosing = TCFenclosingSEHTry();
                r->field_14 = enclosing ? enclosing->field_c : tls_0.field_dd48;
                enclosing = TCFenclosingSEHTryOrHandler();
                r->field_18 = enclosing ? enclosing->field_c : tls_0.field_dd48;
                TCFpushSEH((tagSEHINFO *)t->field_3c);
                ((tagSEHINFO *)t->field_3c)->flags &= ~8;
                break;
            case 0x56e:
                TCFpop();
                ((tagSEHINFO *)t->field_3c)->flags |= 8;
                break;
            case 0x570:
            case 0x572:
                ((tagSEHINFO *)t->field_3c)->flags &= ~8;
                EhPop();
                break;
            case 0x57d:
                r = (tagSEHINFO *)t->field_3c;
                r->field_10->field_10 = ComEHStatePush();
                break;
            case 0x57e:
                r = (tagSEHINFO *)t->field_3c;
                r->state->field_2c = ComEHStatePush();
                break;
            case 0x57f:
                ((tagSEHINFO *)t->field_3c)->field_10->field_14 = EhPop()->last;
                break;
            case 0x586:
            case 0x58b:
                r = (tagSEHINFO *)t->field_3c;
                r->field_8->field_18 = ComEHStatePush();
                break;
            case 0x587:
            case 0x58c:
                ((tagSEHINFO *)t->field_3c)->field_8->field_14 = EhPop()->last;
                break;
            case 0x589:
                ((tagSEHINFO *)t->field_3c)->state->field_28 = EhPop()->last;
                break;
            }
        }
    }
}

// ---- ptinl.obj: PtInlFinishRemainder ----

struct tagBV {
    char field_0[4];
    unsigned char field_4;   // 0x04
};
struct PROBEINFO {
    char field_0[0x16];
    unsigned short field_16; // 0x16
    char field_18[8];
    int field_20;           // 0x20
    int field_24;           // 0x24
    int field_28;           // 0x28
    int field_2c;           // 0x2c
};
struct casenode_st {
    casenode_st *next;      // 0x00
    casenode_st *field_4;    // 0x04
    int field_8;            // 0x08
    int field_c;            // 0x0c
    int field_10;           // 0x10
    int field_14;           // 0x14
    Tuple *field_18;        // 0x18
    char field_1c[0x2c];
};

tagBV *__fastcall BvAllocPbv(int);
void __fastcall SbvFree(tagBV *);
void __fastcall PtInlCodeMotion(tagFUNC *, tagBLOCKLIST **, unsigned long *);
void __fastcall PtInlFindRemainderParams(tagFUNC *, tagBLOCKLIST *, tagBV *, tagBV *);
Tuple *__fastcall PtInlUpdateEntryParamList(tagFUNC *, Tuple *, tagBV *, tagBV *, tagBV *, unsigned long);
void __fastcall PtInlClearFuncAttribs(tagFUNC *);
void __fastcall RdrSetXmmFlagsFromTuple(tagFUNC *, Tuple *);
void __fastcall PtInlKeepBlock(tagFUNC *, tagBLOCK *, Tuple *, tagBV *, tagBV *);
void __fastcall PtInlDeleteBlock(tagFUNC *, tagBLOCK *, Tuple **, int);
unsigned int __fastcall PogoGetProfileCount(int, __int64 *);
PROBEINFO *__fastcall PogoSetBranchInfo(Tuple *, int, unsigned);
Tuple *__fastcall SwGenSwitch(casenode_st *, Tuple *);

void __fastcall PtInlFinishRemainder(tagFUNC *func, tagBLOCKLIST *list, unsigned long limit);

