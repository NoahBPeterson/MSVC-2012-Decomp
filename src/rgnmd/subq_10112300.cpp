// @ 0x10112300 forced 0,1,3,16,5,6,7,10,11,12,20,29,21,28,19,13,17,4,22,8,9,18/14,15,23,30,31,34,32,33,24,25,26,2,27; counts entry=1000000 fill; speed off; reg region ebx; reg f edi; frame align pad

struct tagFUNC;
struct tagSYMBOL;
#pragma pack(push, 1)
struct tagSYM {
    char field_0[0x37];
    int label;                     // 0x37
};
#pragma pack(pop)
class Tuple;
class TupleType { public: unsigned bits; TupleType() {} __forceinline TupleType(const TupleType &o) : bits(o.bits) {} };
struct tagBLOCK {
    tagBLOCK *next;                // 0x00
    char field_4[0x18];
    Tuple *first;                  // 0x1c
    Tuple *end;                    // 0x20
};
struct tagFLOWGRAPH { tagBLOCK *first, *last; };
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;           // 0x08
    char field_c[0x1c];
    int field_28;                  // 0x28
    char field_2c[0x30];
    unsigned char field_5c;        // 0x5c
    char field_5d[0x47];
    int field_a4;                  // 0xa4
    char field_a8[0x3c];
    unsigned field_e4;             // 0xe4
};
struct tagREGION;
struct tagREGIONLIST { tagREGION *region; tagREGIONLIST *next; };
struct tagREGION {
    int id;                        // 0x00
    int kind;                      // 0x04
    char field_8[4];
    tagREGIONLIST *children;       // 0x0c
    char field_10[0x14];
    int field_24;                  // 0x24
    int filterLabel;               // 0x28
    char field_2c[8];
    int field_34;                  // 0x34
    int field_38;                  // 0x38
    char field_3c[0xc];
    tagFUNC *funclet;              // 0x48
};
class Tuple {
public:
    void *field_0;                 // 0x00
    Tuple *next;                   // 0x04
    unsigned long opcode;          // 0x08
    unsigned char kind;            // 0x0c
    unsigned char flags;           // 0x0d
    unsigned char field_e;         // 0x0e
    unsigned char field_f;         // 0x0f
    TupleType type;                // 0x10
    int field_14;                  // 0x14
    Tuple *prev;                   // 0x18
    unsigned operandFlags;         // 0x1c
    unsigned short line;           // 0x20
    unsigned short field_22;       // 0x22
    tagSYM *sym;                   // 0x24
    union { int field_28; tagSYM *reg; };    // 0x28
    union { int field_2c; tagSYM *indirectSym; };  // 0x2c
    Tuple *src;                    // 0x30
    Tuple *dst;                    // 0x34
    static Tuple *MakePragma(unsigned long opcode);
    static void InsertAfter(Tuple *where, Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *MakeEntry(tagFUNC *f);
    static Tuple *MakeExit(tagFUNC *f);
    static Tuple *MakePhysReg(unsigned long reg, TupleType type);
    static Tuple *MakeIndir(unsigned long op, TupleType type, tagSYM *sym, long off, Tuple *a, Tuple *b,
                            unsigned int n, unsigned char cc);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *Volatilize(Tuple *t, int);
    static Tuple *MakeBranch(unsigned long opcode, unsigned char cond, Tuple *a, Tuple *b, Tuple *c,
                             void (__fastcall *insert)(Tuple *, Tuple *), Tuple *extra);
    static void Unlink(Tuple *t);
    static Tuple *MakeLabel(tagSYMBOL *sym);
};
void __fastcall MdmSetFramePointerRegs(tagFUNC *);
void __fastcall MdmCalculateFrameInfo(tagFUNC *);
void __fastcall MdmInsertEntryExit(tagFUNC *);
void __fastcall RgnMdCleanFunclets(tagFUNC *);
void __fastcall LoFinalRunAtEnd(tagFUNC *);
tagSYMBOL *__fastcall newlabel();

extern TupleType g_103fa848;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;

extern __declspec(thread) unsigned tls_dcbc;
extern __declspec(thread) tagFUNC *tls_dccc;       // the function being compiled
extern __declspec(thread) int tls_116b8;

// Tuple 0x13b after `where`: a physical register gets the address at an offset from register 5 (ebp).
static __forceinline void RgnMdRestoreRegister(unsigned long reg, long offset, Tuple *where)
{
    Tuple *t = Tuple::MakeUnary(0x13b, g_103fa848,
        Tuple::MakeIndir(0x4fe, g_103fa848, 0, offset, Tuple::MakePhysReg(5, g_103fa848), 0, 1, 0xff),
        Tuple::MakePhysReg(reg, g_103fa848), Tuple::InsertAfter, where);
    t->dst->operandFlags |= 0x100;
    Tuple::Volatilize(t, 0);
}

// The 0x54a tuple that ends a filter gives the region its label; it goes, and a branch to the end takes its place
// when instructions follow it.
static __forceinline void RgnMdEndFilter(tagREGION *region, tagFUNC *funclet)
{
    Tuple *last = 0;
    region->filterLabel = 0;
    Tuple *start = funclet->graph->first->first;
    Tuple *prev;
    for (Tuple *t = funclet->graph->last->end->prev; t != start; t = prev) {
        prev = t->prev;
        if (t->opcode == 0x54a) {
            region->filterLabel = t->src->sym->label;
            if (last) {
                Tuple *label = Tuple::MakeLabel(newlabel());
                Tuple::InsertAfter(last, label);
                Tuple::MakeBranch(0x103, 0, label, 0, 0, Tuple::InsertAfter, t);
            }
            Tuple::Unlink(t);
            break;
        }
        if (!last && (t->flags & 1))
            last = t;
    }
}

static __forceinline bool HasStates(tagREGION *region, tagFUNC *funclet, unsigned flags)
{
    if (flags & 0x800000)
        return region->field_34 != region->field_38;
    for (Tuple *t = funclet->graph->first->first; t; t = t->next) {
        if ((t->flags & 1) && t->field_2c)
            return true;
    }
    return false;
}

// Finishes a new funclet: its pragmas, entry and exit, the registers it restores, and the flags it takes from its
// region.
void __fastcall RgnMdPrepFunclet(tagREGION *region, tagFUNC *)
{
    tagFUNC *f = region->funclet;
    tls_dcbc = 0;
    Tuple *pragma = Tuple::MakePragma(0x595);
    Tuple::InsertAfter(f->graph->first->first, pragma);
    pragma = Tuple::MakePragma(0x597);
    Tuple::InsertBefore(f->graph->last->end, pragma);
    Tuple *entry = Tuple::MakeEntry(f);
    Tuple::InsertAfter(f->graph->first->first, entry);
    Tuple *exit = Tuple::MakeExit(f);
    Tuple::InsertBefore(f->graph->last->end, exit);
    f->field_28 = tls_dccc->field_28;
    f->field_a4 = tls_dccc->field_a4;
    f->field_5c ^= (tls_dccc->field_5c ^ f->field_5c) & 1;
    MdmSetFramePointerRegs(f);
    MdmCalculateFrameInfo(f);
    if (region->kind == 5)
        RgnMdEndFilter(region, f);
    if (tls_116b8 || region->kind == 8) {
        RgnMdRestoreRegister(3, 0x10, entry);
        if (tls_116b8)
            RgnMdRestoreRegister(2, 8, entry);
    }
    MdmInsertEntryExit(f);
    RgnMdCleanFunclets(f);
    if (!NoCodeGenPass.value)
        LoFinalRunAtEnd(f);
    if (region->children) {
        if (region->children->region->field_24 == 2)
            f->field_e4 |= 0x800000;
        else
            f->field_e4 |= 0x4000000;
    }
    if (HasStates(region, f, f->field_e4))
        f->field_e4 |= 0x1200000;
}
