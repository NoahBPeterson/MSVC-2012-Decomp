// Machine-dependent probes and helper rewrites that are not yet byte-exact.
struct tagFUNC;
struct tagSYMBOL;

// @ 0x10252fb0 exact
extern __declspec(thread) int tls_11964;    // one more than the saved registers, it seems
extern __declspec(thread) int tls_11698;    // stack alignment
extern __declspec(thread) int tls_dd14;     // size of the locals
long __fastcall MdmGetRBPLocalOffset(tagFUNC *, long)
{
    long saved = (tls_11964 - 1);
    __assume(saved >= 0);                   // keeps this read first, ahead of the rounding
    return saved * -8 - ((tls_dd14 - 1 + tls_11698) & ~(tls_11698 - 1));
}

struct tagBLOCK {
    int field_0;
    volatile int kind;                      // volatile: the original compares it in memory at each test
};
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;
    char field_9[0x20 - 9];
    int storage;                            // for a register its number
    char field_24[0x64 - 0x24];
};
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};
extern TupleType g_103fa808;                // the type of a 64-bit integer
extern TupleType g_103fa80c;                // the type of a code address
extern TupleType g_103fa810;                // the type of the condition codes
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    int line;
    union {
        tagSYM *sym;
        tagSYMBOL *symbol;                  // of a reference to a label
        Tuple *def;                         // of a use of the condition codes: the operand that sets them
    };
    tagSYM *reg;
    int field_2c;
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    static Tuple *__fastcall CopyList(Tuple *);
    static Tuple *FindNext(Tuple *, unsigned char kind);
    static Tuple *FindNextInstr(Tuple *);
    static Tuple *FindSrcRegInterf(Tuple *, tagSYM *reg);
    static Tuple *FindDstRegInterf(Tuple *, tagSYM *reg);
    static Tuple *MakeLabel(tagSYMBOL *symbol);
    static int HasFallThrough(Tuple *);
    static void MoveRangeBefore(Tuple *where, Tuple *first, Tuple *last);
    static void ReplaceBranchTarget(Tuple *branch, Tuple *label, int);
    static void InsertListAfter(Tuple *, Tuple *, Tuple *);
    static void InsertListAfter(Tuple *, Tuple *);
    static Tuple *MakePhysReg(unsigned long reg, TupleType type);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeCall(unsigned long opcode, TupleType type, Tuple *dst, Tuple *address, unsigned char convention,
                           void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeCodeAddr(unsigned long opcode, tagSYMBOL *symbol);
    static Tuple *AppendSrc(Tuple *t, Tuple *src);
    static Tuple *AppendDst(Tuple *t, Tuple *dst);
};
struct EntryBlock {
    char field_0[0x1c];
    Tuple *first;
};
struct BlockList {
    EntryBlock *first;
};
struct tagFUNC {
    tagSYMBOL *symbol;
    char field_4[4];
    BlockList *blocks;
    char field_c[0x48 - 0xc];
    int lineBase;
    char field_4c[0x74 - 0x4c];
    tagSYM *frameReg;                       // 0x74
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x37];
    Tuple *label;                           // 0x37
};
#pragma pack(pop)
struct tagMOD {
    char field_0[0x394];
    unsigned flags;                         // 0x394
};
struct TLSSTATE {
    char field_0[0x850];
    tagMOD *module;                         // 0x850
    char field_854[0xdcb0 - 0x854];
    int profileLine;
    char field_dcb4[0xdcbc - 0xdcb4];
    int entryLine;
    char field_dcc0[0xdd24 - 0xdcc0];
    struct { char field_0[0x20]; int flags; } *field_dd24;
    char field_dd28[0x1073c - 0xdd28];
    int field_1073c;
    char field_10740[0x113f4 - 0x10740];
    tagSYM *registers;                      // 0x113f4
    char field_113f8[0x116b4 - 0x113f8];
    int field_116b4;                        // a register number
};
extern __declspec(thread) TLSSTATE tls_0;
#define LINE(t) (*(unsigned short *)&(t)->line)

// Inserts the probe list after the exit tuple and gives it the exit's line.
static __forceinline void InsertProbes(tagFUNC *func, Tuple *exit, Tuple *list)
{
    tls_0.entryLine = LINE(exit);
    if (LINE(exit))
        tls_0.profileLine = LINE(exit) + func->lineBase;
    for (Tuple *t = list; t; t = t->next)
        LINE(t) = (unsigned short)tls_0.entryLine;
    Tuple::InsertListAfter(exit, list, 0);
}

// Puts a copy of the probe list after each exit of the function: the exit pragma, or the return through the
// register of kind 5, of each block that ends the function; the last exit gets the list itself.
// @ 0x10253490 forced prio _list$1 last; reg _src$1 ecx; frame align pad
void __fastcall MdmInsertProfileExit(tagFUNC *func, Tuple *list)
{
    Tuple *exit = 0;
    for (Tuple *t = func->blocks->first->first; t; t = t->next) {
        if (t->kind != 0xf || (t->field_3c & 1))
            continue;
        tagBLOCK *block = t->block;
        if (block && (block->kind == 5 || block->kind == 6 || block->kind == 7 || block->kind == 8))
            continue;
        do {
            if (t->opcode == 0x597)
                break;
            if (t->flags & 1) {
                Tuple *src = t->src;
                if (src && src->kind == 1) {
                    tagSYM *sym = src->reg;
                    if (sym && sym->kind == 1 && sym->storage == 5)
                        break;
                }
            }
            t = t->prev;
        } while (t);
        if (t->flags & 1)
            t = t->prev;
        if (exit)
            InsertProbes(func, exit, Tuple::CopyList(list));
        exit = t;
        t = Tuple::FindNext(t, 0xf);
    }
    if (exit)
        InsertProbes(func, exit, list);
}

enum { REG_AX = 1, REG_CX = 2, REG_SP = 5, REG_FLAGS = 0x161 };
enum { MOD_PENTER = 0x80000, MOD_PEXIT = 0x100000, MOD_CAP = 0x200000 };

tagSYMBOL *libentry(const char *name, int, unsigned long);
__declspec(noreturn) void assert(const unsigned short *file, int line);
void MdmInsertProfileEntry(tagFUNC *, Tuple *);

static __forceinline unsigned ModuleFlags(unsigned mask)
{
    tagMOD *module = tls_0.module;
    __assume(module != 0);
    return module->flags & mask;
}

// Calls the profiling hooks that the options ask for: _penter and _pexit, or the CAP functions with the address of the
// function in the first argument register.
// @ 0x10253030 forced conv ?MakeCodeAddr@Tuple@@SIPAV1@KPAUtagSYMBOL@@@Z align; frame align pad
void MdmInsertProfileCode(tagFUNC *func)
{
    if (tls_0.field_dd24->flags & 0x400)
        return;
    if (ModuleFlags(MOD_PENTER)) {
        tagSYMBOL *hook = libentry("_penter", 0, 0);
        Tuple *call = Tuple::MakeCall(0x18, g_103fa80c, Tuple::MakePhysReg(REG_AX, g_103fa80c),
                                      Tuple::MakeCodeAddr(0x505, hook), 4, 0, 0);
        Tuple::AppendSrc(call, Tuple::MakePhysReg(REG_SP, g_103fa80c));
        Tuple::AppendDst(call, Tuple::MakePhysReg(REG_SP, g_103fa80c));
        Tuple::AppendDst(call, Tuple::MakePhysReg(REG_FLAGS, g_103fa810));
        MdmInsertProfileEntry(func, call);
    }
    if (ModuleFlags(MOD_PEXIT)) {
        tagSYMBOL *hook = libentry("_pexit", 0, 0);
        Tuple *call = Tuple::MakeCall(0x18, g_103fa80c, Tuple::MakePhysReg(REG_AX, g_103fa80c),
                                      Tuple::MakeCodeAddr(0x505, hook), 4, 0, 0);
        Tuple::AppendSrc(call, Tuple::MakePhysReg(REG_SP, g_103fa80c));
        Tuple::AppendDst(call, Tuple::MakePhysReg(REG_SP, g_103fa80c));
        Tuple::AppendDst(call, Tuple::MakePhysReg(REG_FLAGS, g_103fa810));
        MdmInsertProfileExit(func, call);
    }
    if (ModuleFlags(MOD_CAP)) {
        if (ModuleFlags(MOD_PENTER) | ModuleFlags(MOD_PEXIT))
            assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\mdmisc.c", 0x5be);
        Tuple *address = Tuple::MakeCodeAddr(0x505, func->symbol);
        Tuple *list = Tuple::MakeUnary(0x13b, g_103fa808, Tuple::MakePhysReg(REG_AX, g_103fa808), address, 0, 0);
        tagSYMBOL *hook = libentry("_CAP_Enter_Function", 0, 0);
        Tuple *call = Tuple::MakeCall(0x18, g_103fa80c, Tuple::MakePhysReg(REG_AX, g_103fa80c),
                                      Tuple::MakeCodeAddr(0x505, hook), 0,
                                      Tuple::InsertListAfter, list);
        Tuple::AppendSrc(call, Tuple::MakePhysReg(REG_SP, g_103fa808));
        Tuple::AppendSrc(call, Tuple::MakePhysReg(REG_AX, g_103fa808));
        Tuple::AppendDst(call, Tuple::MakePhysReg(REG_SP, g_103fa808));
        Tuple::AppendDst(call, Tuple::MakePhysReg(REG_FLAGS, g_103fa810));
        MdmInsertProfileEntry(func, list);
        list = Tuple::MakeUnary(0x13b, g_103fa808, Tuple::MakePhysReg(REG_CX, g_103fa808), address, 0, 0);
        hook = libentry("_CAP_Exit_Function", 0, 0);
        call = Tuple::MakeCall(0x18, g_103fa808, Tuple::MakePhysReg(REG_AX, g_103fa808),
                               Tuple::MakeCodeAddr(0x505, hook), 0,
                               Tuple::InsertListAfter, list);
        Tuple::AppendSrc(call, Tuple::MakePhysReg(REG_CX, g_103fa808));
        Tuple::AppendSrc(call, Tuple::MakePhysReg(REG_SP, g_103fa808));
        Tuple::AppendDst(call, Tuple::MakePhysReg(REG_SP, g_103fa808));
        Tuple::AppendDst(call, Tuple::MakePhysReg(REG_FLAGS, g_103fa810));
        MdmInsertProfileExit(func, list);
    }
}
