// RtcInsertAllocaChecks (gz.obj), for /RTC: every block that the function gets from _alloca is made 0x24 bytes larger,
// and a library function writes a header in front of it that keeps the blocks in a list.
#include "context.h"
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *field_0;
    Tuple *next;                // 0x04
    int opcode;
    unsigned char kind;         // 0x0c
    unsigned char field_d[3];
    TupleType type;             // 0x10
    int field_14[4];
    tagSYM *sym;                // 0x24
    int field_28[2];
    Tuple *src;                 // 0x30
    Tuple *dst;                 // 0x34
    int field_38[4];
    unsigned short intrinNum;   // 0x48

    static Tuple *FindNext(Tuple *t, unsigned char kind);
    static void InsertBefore(Tuple *where, Tuple *t);
    static void InsertAfter(Tuple *where, Tuple *t);
    static Tuple *MakeUserVar(tagSYMBOL *symbol);
    static Tuple *MakeTmpVar(TupleType type);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeDataAddr(unsigned long opcode, tagSYM *sym);
    static Tuple *MakeCodeAddr(unsigned long opcode, tagSYMBOL *symbol);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src,
                            void (*insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *src,
                               void (*insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeBinary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *a, Tuple *b,
                             void (*insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeCall(unsigned long opcode, TupleType type, Tuple *dst, Tuple *target, unsigned char convention,
                           void (*insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *AppendSrc(Tuple *t, Tuple *src);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *src);
    static void ChangeSDSUtoSDMU(Tuple *t);
};

struct tagSYM {
    char field_0[8];
    unsigned char kind;         // 0x08
    char field_9[0x18 - 9];
    Tuple *definition;          // 0x18
};

struct tagSYMBOL {
    tagSYMBOL *next;
    const char *name;           // 0x04
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *marker;              // 0x1c
};
struct tagFLOWGRAPH {
    tagBLOCK *first;
};
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;        // 0x08
    char field_c[0xe4 - 0xc];
    unsigned flags;             // 0xe4
};

enum tagMEMPOOL { POOL_0 };

extern TupleType g_103e79cc;
extern const unsigned long SymExtractOpcode[];

tagSYMBOL *newname(unsigned, long, unsigned short, tagMEMPOOL, int, unsigned long);
tagSYMBOL *libentry(const char *name, int, unsigned long);

// By value: the number is loaded before it is compared.
static __forceinline unsigned short intrinsicOf(Tuple *t)
{
    unsigned short number = t->intrinNum;
    return number;
}

static __forceinline int kindMask(Tuple *t, int kinds)
{
    int mask = (1 << t->kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x101a9cb0 forced 0,13/1,2,3,4,5,6,7,8,9,10,11,12; spill k0; reg t693 ecx; reg t694 ecx; reg s810 edx; reg s811 edx
void RtcInsertAllocaChecks(tagFUNC *func)
{
    if (!(func->flags & 0x1000))
        return;

    ((tagSYMBOL *&)tlsContext.tls_e0e8[1]) = 0;
    Tuple *list = 0;
    for (Tuple *t = func->graph->first->marker; t; t = t->next) {
        if (t->kind != 0x12 || intrinsicOf(t) != 0xd8 || !t->dst)
            continue;

        if (!((tagSYMBOL *&)tlsContext.tls_e0e8[1])) {
            Tuple *entry = Tuple::FindNext(func->graph->first->marker, 0x17);
            TupleType type = (TupleType &)tlsContext.pointerType;
            ((tagSYMBOL *&)tlsContext.tls_e0e8[1]) = newname(3, 8, 1, POOL_0, 4, 0);
            ((tagSYMBOL *&)tlsContext.tls_e0e8[1])->name = "__$AllocaPad$";
            list = Tuple::MakeUserVar(((tagSYMBOL *&)tlsContext.tls_e0e8[1]));
            Tuple::MakeUnary(0x510, type, list, Tuple::MakeIntConst(type, 0), Tuple::InsertAfter, entry);
        }

        // the size, 0x24 larger
        Tuple *next = t->next;
        Tuple *def = t->src->sym->definition;
        TupleType type = def->src->type;
        Tuple *size = Tuple::MakeTmpVar(type);
        Tuple *old = Tuple::MakeTmpUnary(0x510, type, def->src, Tuple::InsertBefore, def)->dst;
        Tuple::MakeBinary(0x52c, type, size, old, Tuple::MakeIntConst(type, 0x24), Tuple::InsertBefore, def);
        Tuple::ReplaceSrc(def, def->src, size);

        Tuple *block = t->dst;
        if (kindMask(block, 6) && block->sym->definition)
            Tuple::ChangeSDSUtoSDMU(t);

        // f(block, size, &list), then the block starts behind its header
        Tuple *listArg = Tuple::MakeTmpUnary(0x50d, (TupleType &)tlsContext.pointerType,
            Tuple::MakeDataAddr(SymExtractOpcode[list->sym->kind], list->sym), Tuple::InsertBefore, next);
        Tuple *sizeArg = Tuple::MakeTmpUnary(0x50d, size->type, size, Tuple::InsertBefore, next);
        Tuple *blockArg = Tuple::MakeTmpUnary(0x50d, block->type, block, Tuple::InsertBefore, next);
        tagSYMBOL *link = libentry("_RTC_AllocaHelper", 0, 0);
        Tuple *call = Tuple::MakeCall(0x545, g_103e79cc, 0, Tuple::MakeCodeAddr(0x505, link), 4,
                                      Tuple::InsertBefore, next);
        Tuple::AppendSrc(call, blockArg->dst);
        Tuple::AppendSrc(call, sizeArg->dst);
        Tuple::AppendSrc(call, listArg->dst);
        Tuple::MakeBinary(0x52c, block->type, block, block, Tuple::MakeIntConst(block->type, 0x20),
                          Tuple::InsertBefore, next);
    }
}
