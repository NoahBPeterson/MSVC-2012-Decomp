// Functions of bp.obj, sehgenw.obj and ptinl.obj. The instruction list and the
// thread state are declared here as each function reads them.
#include "func.h"
#include "block.h"
#include "symbol.h"
#include "tuple.h"
#include "bitvector.h"
#include "accessors.h"
#include "context.h"

struct tagSYMBOL;
struct tagSEHINFO;
struct tagEXCEPTINFO;

// A symbol, as the tuple fields see it

// ---- bp.obj: BpBlockProbabilities ----

// The basic block, as these functions read it

// The compiler thread state, laid out from offset 0 as the original reads it.
struct CommonState {
    CommonState *next;       // 0x00
    int state;               // 0x04
    int last;                // 0x08
};

// One branch-prediction heuristic and the profile bits it sets
typedef int (__fastcall *BpTestFn)(tagBLOCK *, tagBLOCK *);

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
    CommonState *p = tlsContext.tls_1298c;
    tlsContext.tls_1298c = p->next;
    p->next = tlsContext.tls_12988;
    tlsContext.tls_12988 = p;
    return p;
}

// Read through an accessor: the original loads the list head once and then copies it to a second register.
CHECKED_READ(clauses)

// Closes the innermost __try or catch: its record goes to the list of closed ones.
static __forceinline void TCFpop()
{
    tagSEHINFO *outer = Read_clauses(&tlsContext)->outer;
    Read_clauses(&tlsContext)->outer = tlsContext.freeClauses;
    tlsContext.freeClauses = tlsContext.clauses;
    tlsContext.clauses = outer;
}

// @ 0x10183b80 forced 0,1,2,3,27,28,51,29,31,50,4,5,6,26,30,32,33,45,46,43,44,49,47,48,52/7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,34,35,36,37,38,39,40,41,42; frame align pad; reg t802 ecx; reg t808 ecx; reg t813 ecx; reg _found$1 eax; reg _depth$1 ecx
void __fastcall ComEhRecalcStates(tagFUNC *func)
{
    tlsContext.tls_1298c = 0;
    tlsContext.tls_12988 = 0;
    tlsContext.tls_12990 = tlsContext.level;
    tlsContext.freeClauses = 0;
    tlsContext.clauses = 0;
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
                r->field_14 = enclosing ? enclosing->field_c : tlsContext.level;
                enclosing = TCFenclosingSEHTryOrHandler();
                r->field_18 = enclosing ? enclosing->field_c : tlsContext.level;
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

