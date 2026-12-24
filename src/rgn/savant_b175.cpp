// Batch 175: RgnPropagateRegionInfo (rgn.obj), db_entry (dbg.obj) and type_aryth (reader.obj).
// Every object file sees its own layout of the shared records, so what each function needs is declared here.
// tuple.h is not included: type_aryth calls TupleType::Init, which that header keeps private.

struct tagREGION;
struct tagBLOCK;

class Tuple {
public:
    void *vtable;               // 0x00
    Tuple *next;                // 0x04
    int opcode;                 // 0x08
    unsigned char kind;         // 0x0c
    unsigned char flags;        // 0x0d
    unsigned char field_e;
    unsigned char condition;
    int type;                   // 0x10
    int field_14;
    union { Tuple *prev; Tuple *ud_link; };
    union { tagBLOCK *block; unsigned operandFlags; tagREGION *region; };
    static int HasFallThrough(Tuple *t);
};
enum { TUPLE_IS_INSTR = 1 };
enum { KIND_LABEL = 0x1a };

enum TyBaseType { TBT_1 = 1 };
enum TyFEAlign { TFA_ZERO = 0 };
enum FPMOperation { FPM_ADD = 0x1c, FPM_MUL = 0x24 };

class TupleType {
public:
    unsigned bits;              // 0x00
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    static bool EquivType(const TupleType &a, const TupleType &b);
private:
    void Init(TyBaseType, unsigned short, TyFEAlign);
    friend TupleType __fastcall type_aryth(TupleType, TupleType);
};

unsigned char __fastcall FPMOperationIsAllowed(FPMOperation);
extern TupleType g_103ea4d8;

// The thread block, reached through tls_8; tls_850 is its module at 0x850.
struct Tls850 {
    char field_0[0x388];
    unsigned char field_388;    // 0x388
    char field_389[0xd];        // 0x389
    unsigned char field_396;    // 0x396
};
extern __declspec(thread) char tls_8[];
extern __declspec(thread) Tls850 *tls_850;

static __forceinline Tls850 *&State_850()
{
    char *state = tls_8;
    __assume(state != 0);
    return *(Tls850 **)(state + 0x848);
}

TupleType __fastcall type_aryth(TupleType a, TupleType b);

// ---- rgn.obj ----

struct tagREGIONLIST;
struct tagREGION {
    int id;                     // 0x00
    int kind;                   // 0x04
    Tuple *start;               // 0x08
    tagREGIONLIST *children;    // 0x0c
    tagREGION *parent;          // 0x10
};

struct Block {
    char field_0[0x1c];
    Tuple *first;               // 0x1c
    Tuple *last;                // 0x20
};
struct Graph {
    Block *entry, *exit;
};

struct tagSYMBOL;

// The function record: a symbol first, then the flow graph and the exception regions.
struct tagFUNC {
    tagSYMBOL *symbol;          // 0x00
    int field_4;                // 0x04
    Graph *graph;               // 0x08
    char field_c[0x20];         // 0x0c
    tagREGION *root;            // 0x2c
    char field_30[0x38];        // 0x30
    long field_68;              // 0x68
};

extern __declspec(thread) int tls_123f4;
Tuple *__fastcall RgnBacktrackFromLabelForRgnTup(Tuple *);

// The next instruction or label that has a region, if the code can run on into it.
static __forceinline tagREGION *FindRegionBelow(Tuple *t, Tuple *from)
{
    while (t) {
        if ((t->flags & TUPLE_IS_INSTR) || t->kind == KIND_LABEL) {
            if (t->region)
                return t->region;
            if ((t->flags & TUPLE_IS_INSTR) && !Tuple::HasFallThrough(t))
                break;
        }
        t = t->next;
    }
    return RgnBacktrackFromLabelForRgnTup(from)->region;
}

// @ 0x10106290 forced 0,1,4,5,6,7,8,12,13,14,2,3,9,10,18,22,23,24,19,20,29,30,15,16,17,25,11,26,27,31,32,37,35,36,21/33,34,38,39,28; lines docs/forced/10106290.txt
void __fastcall RgnPropagateRegionInfo(tagFUNC *func)
{
    Tuple *prev = 0;
    tagREGION *region = func->root;
    if (!region)
        return;
    Tuple *end = func->graph->exit->last;
    Tuple *t = func->graph->entry->first->next;
    Tuple *next;
    while (t != end) {
        next = t->next;
        if ((t->flags & TUPLE_IS_INSTR) || t->kind == KIND_LABEL) {
            if (t->region) {
                region = t->region;
                unsigned opcode = t->opcode;
                if (opcode >= 0x548 && (opcode <= 0x54a || opcode == 0x57f || opcode == 0x56e)) {
                    if (region->kind == 3 || region->kind == 2 || region->kind == 7)
                        region = region->parent;
                    else
                        region = region->parent->parent;
                }
            } else {
                if (prev && prev->kind != KIND_LABEL && !Tuple::HasFallThrough(prev)) {
                    region = FindRegionBelow(next, t);
                }
                t->region = tls_123f4 ? 0 : region;
            }
            prev = t;
        }
        t = next;
    }
}

// ---- dbg.obj ----

struct tagMOD {
    char field_0[0x394];
    union {
        unsigned flags_394;         // 0x394
        struct {
            unsigned short field_394;
            unsigned char field_396;  // 0x396, the second byte of flags_394
            unsigned char field_397;
        };
    };
};
struct tagSYMBOL {
    char field_0[8];
    tagMOD *module;             // 0x08
    char field_c[0x28];         // 0x0c
    unsigned char field_34;     // 0x34
    char field_35[6];           // 0x35
    unsigned field_3b;          // 0x3b
};
struct SepInfo {
    tagSYMBOL *field_0;         // 0x00
    char field_4[4];
    SepInfo *field_8;           // 0x08
    char field_c[4];
    long field_10;              // 0x10
};
struct FuncState {
    char field_0[0x28];
    unsigned field_28;          // 0x28
    char field_2c[0xb8];        // 0x2c
    unsigned field_e4;          // 0xe4
    char field_e8[0x10];        // 0xe8
    SepInfo *field_f8;          // 0xf8
};

extern __declspec(thread) FuncState *tls_dccc;
extern __declspec(thread) unsigned tls_dbd4;
extern const unsigned short g_100278d8[];
__declspec(noreturn) void __fastcall assert(const unsigned short *, int);

namespace DebugInfoClasses {
class DebugSSymbols {
public:
    virtual void db_inlineSiteEnd();
    virtual void db_inlineSite(void *, void *);
    virtual void db_funcend();
    void db_entry(tagFUNC *func, bool flag);
    void db_funcwalk(tagFUNC *func);
private:
    void db_procstart(tagSYMBOL *sym);
    void wmdb_procstart(tagSYMBOL *sym);
    void db_frameproc(tagSYMBOL *sym);
    void db_framecookie(tagSYMBOL *sym, long off);
    int db_locals(tagSYMBOL *sym, int n);
    void db_sepstart(tagSYMBOL *a, tagSYMBOL *b, long c, long d);
    void db_blockend();
};
}
