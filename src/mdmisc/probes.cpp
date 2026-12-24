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
    int storage;
};
class TupleType {
public:
    unsigned bits;
};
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
    tagSYM *sym;
    tagSYM *reg;
    int field_2c;
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    static Tuple *__fastcall CopyList(Tuple *);
    static Tuple *FindNext(Tuple *, unsigned char kind);
    static void InsertListAfter(Tuple *, Tuple *, Tuple *);
};
struct EntryBlock {
    char field_0[0x1c];
    Tuple *first;
};
struct BlockList {
    EntryBlock *first;
};
struct tagFUNC {
    char field_0[8];
    BlockList *blocks;
    char field_c[0x48 - 0xc];
    int lineBase;
};
struct TLSSTATE {
    char field_0[0xdcb0];
    int profileLine;
    char field_dcb4[0xdcbc - 0xdcb4];
    int entryLine;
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
// @ 0x10253490 open 96% regalloc: whole body; the original keeps the operand of the instruction in ecx, and the thread block of the first insertion in ebx with the list spilled across it; ours spills the thread block, so the stack slots differ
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

// @ 0x10252c60 open other: large early-exit rewrite not yet reconstructed
void __fastcall MdmEarlyExits(tagFUNC *) {}

// @ 0x10253030 open other: large profile instrumentation not yet reconstructed
void __fastcall MdmInsertProfileCode(tagFUNC *) {}
