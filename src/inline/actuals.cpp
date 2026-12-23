// build: ltcg
// ActualsToFormals (inline.obj): the arguments of a call that is being inlined. Each argument was assigned to a
// temporary in front of the call. Where the argument's expression is substituted for the formal, that assignment goes
// away; every other formal becomes a local variable of the caller, which the assignment sets. The variables kept that
// way are bracketed by a pair of scope pragmas.
#include "accessors.h"

struct tagSYM;
struct tagSYMTAB;
struct tagCORSIG;
class Tuple;

class TupleType {
public:
    unsigned bits;                                 // bits 0..11: the size, 12..16: the base type
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    __forceinline unsigned short Size() const { return (unsigned short)bits & 0xfff; }
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                                   // 0x4
    int opcode;                                    // 0x8
    unsigned char kind;                            // 0xc
    unsigned char flags;
    unsigned short field_e;
    TupleType type;                                // 0x10
    int field_14;
    union { Tuple *prev; Tuple *ud_link; };        // 0x18
    unsigned operandFlags;                         // 0x1c
    unsigned short line;                           // 0x20
    unsigned short field_22;
    union { tagSYM *sym; unsigned short rangeNumber; }; // 0x24
    struct tagSYMLIST *scopeSymbols;               // 0x28: of a scope pragma
    int field_2c;
    Tuple *src;                                    // 0x30
    Tuple *dst;                                    // 0x34
    int field_38;
    struct tagTUPLELIST *marked;                   // 0x3c: the tuples a marklist entry stands for, or -1
    int field_40;
    int field_44;
    unsigned short intrinNum;                      // 0x48

    __forceinline bool IsOp(int op) const { return opcode == op; }
    __forceinline tagSYM *DstSym() const { return dst->sym; }

    static Tuple *FindSrcSym(Tuple *t, tagSYM *sym);
    static void RemoveSrc(Tuple *t, Tuple *src);
    static void RemoveMemRefRegs(Tuple *t, Tuple *mem);
    static void RemoveDst(Tuple *t, Tuple *dst);
    static Tuple *ReplaceDst(Tuple *t, Tuple *old, Tuple *dst);
    static Tuple *ReplaceAndUnlinkDst(Tuple *t, Tuple *old, Tuple *dst);
    static Tuple *InsertBeforeSrc(Tuple *t, Tuple *before, Tuple *src);
    static void InsertAfter(Tuple *where, Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
    static void Unlink(Tuple *t);
    static void Remove(Tuple *t, int);
    static void Free(Tuple *t);
    static Tuple *MakeSym(unsigned long opcode, TupleType type, tagSYM *sym);
    static Tuple *MakeDataAddr(unsigned long opcode, tagSYM *sym);
    static Tuple *MakePragma(unsigned long opcode);
    static Tuple *MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *src,
                               void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
};

struct tagTUPLELIST {
    Tuple *tuple;
    tagTUPLELIST *next;
};
enum tagMEMPOOL { MEMPOOL_0 = 0 };

struct tagCILMETASCOPE {
    int field_0;
};
struct Module {
    char field_0[0x2f4];
    tagCILMETASCOPE metaScope;
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[8];
    Module *module;                                // 0x8
    char field_c[0x14];
    unsigned flags;                                // 0x20
    char field_24[0x17];
    unsigned baseType : 5;                         // 0x3b
    unsigned field_3b : 27;
    unsigned char field_3f;
    char field_40[2];
    unsigned char field_42 : 5;
    unsigned char field_42_5 : 1;
    unsigned char field_42_6 : 2;
    char field_43[0x12];
    tagCORSIG *corSig;                             // 0x55
};
#pragma pack(pop)

struct tagSYM {
    TupleType type;
    tagSYMBOL *symbol;                             // 0x4
    unsigned char kind;                            // 0x8: 3 temporary, 4 local, 5 formal
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    tagSYM *base;                                  // 0xc
    tagSYM *nextEquiv;                             // 0x10
    int field_14;
    Tuple *definition;                             // 0x18
    int field_1c;
    int field_20;
    int size;                                      // 0x24
    char field_28[8];
    unsigned char alignment;                       // 0x30: log2 + 1
};

// One formal, and what the call passes for it.
struct tagARGMAP {
    tagARGMAP *next;
    Tuple *assignment;                             // sets the argument's temporary
    tagSYM *formal;
    Tuple *substitute;                             // the expression that replaces the formal, if any
};

struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *symbol;
};

struct FESYMMAP {
    struct MapEntry {
        MapEntry *next;
        tagSYMBOL *symbol;
        tagSYM *beSym;
    };
    MapEntry *buckets[0x400];
    __forceinline void SetBeSym(tagSYMBOL *symbol, tagSYM *beSym) { GetEntry(symbol, true, false)->beSym = beSym; }
private:
    MapEntry *GetEntry(tagSYMBOL *symbol, bool insert, bool expanding);
};

// The compiler's per-thread state, as far as it is read here.
struct ThreadState {
    char field_0[0x850];
    Module *module;                                // 0x850: the module being compiled
    int field_854;
    FESYMMAP symbols;                              // 0x858
    char field_1858[0xdcd8 - 0x1858];
    int field_dcd8;
    char field_dcdc[0xdcf4 - 0xdcdc];
    int field_dcf4;
    char field_dcf8[0xf704 - 0xdcf8];
    tagSYMTAB *symbolTable;                        // 0xf704: the function's
    char field_f708[0x123f4 - 0xf708];
    int field_123f4;
};
__declspec(thread) ThreadState tls_0;
static __forceinline ThreadState *State()
{
    ThreadState *state = &tls_0;
    __assume(state != 0);
    return state;
}
extern TupleType g_103e7a80;

CHECKED_READ(symbol)
CHECKED_READ(prev)
CHECKED_READ(next)
CHECKED_READ(definition)
CHECKED_READ(sym)
CHECKED_READ(kind)
CHECKED_READ(intrinNum)
CHECKED_READ(module)

char *getmem(unsigned pool, unsigned size);
int IsDPDebugCodegen();
int WrnUpdateMarklist(tagTUPLELIST **marks, Tuple *old, Tuple *replacement);
unsigned long MapOpcode(unsigned long opcode);
Tuple *MoveExpr(Tuple *t, int);
int SduTreeHasSideEffect(Tuple *t);
Tuple *SduRemoveNoEffect(Tuple *t, int);
void SduMoveTreeAfter(Tuple *where, Tuple *t);
void SymFree(tagSYM *sym);
void SymPromoteTmpvar(tagSYM *sym, int);
tagSYM *SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset);
void SsrChangeAlignment(tagSYMBOL *symbol, unsigned char log2);
void RecordFormalSubstitution(tagSYMBOL *symbol, tagSYM *formal);
tagCORSIG *IMetaCopyCorSigToScope(tagCILMETASCOPE *from, tagCILMETASCOPE *to, tagCORSIG *sig, int);
tagSYMBOL *newnametabwithname(char *name, tagSYMTAB *table, unsigned type, long size, unsigned short, tagMEMPOOL,
                              int storage, unsigned long flags, unsigned char, int);

// The bits of a leaf's kind or of a type's base type in a set of them, as a mask that is tested.
static __forceinline unsigned KindMask(Tuple *leaf, unsigned kinds)
{
    unsigned mask = (1u << leaf->kind) & kinds;
    __assume(mask <= kinds);
    return mask;
}
static __forceinline unsigned IntegerMask(const TupleType &type)
{
    unsigned mask = (1u << type.BaseType()) & 0x1e;
    __assume(mask <= 0x1e);
    return mask;
}

// The body from src/mdmisc/matches.cpp: with it the link sees that edx is left alone, and NeedsConversion keeps the
// formal there over the call, as the original does.
__declspec(noinline) int MdmPutShorteningConverts()
{
    if (tls_0.field_123f4 != 0)
        return 1;
    return tls_0.field_dcd8;
}

// Does the argument's assignment convert to the formal's type? Both have to be integers or pointers, and the formal
// wider than the argument (or narrower too, on a machine whose code generator puts in the shortening conversions).
static __forceinline int NeedsConversion(Tuple *t, tagSYM *const &sym)
{
    if (IntegerMask(t->type) && ((1u << sym->type.BaseType()) & 0x1e)) {
        if (MdmPutShorteningConverts() && t->type.Size() > sym->size)
            return 1;
        if (t->type.Size() < sym->size)
            return 1;
    }
    return 0;
}

static __forceinline int IsBit7(unsigned char flags)
{
    int bit = flags >> 7;
    return bit;
}
static __forceinline int IsBit4(unsigned char flags)
{
    int bit = (flags >> 4) & 1;
    return bit;
}

static __forceinline int Log2(unsigned value)
{
    int log2 = 0;
    while (value >>= 1)
        ++log2;
    return log2;
}

// The original has Tuple::RemoveSrc, WrnUpdateMarklist and Tuple::Remove in line on the path of a substituted
// argument, the one the profile found hot, and calls them on the others. These are their bodies
// (src/tuple/operand_lists.cpp, src/warn/marklist.cpp), for that path.
static __forceinline void RemoveSrcHere(Tuple *t, Tuple *src)
{
    Tuple *prev = 0;
    for (Tuple *p = t->src; p && p != src; p = p->next)
        prev = p;
    if (prev)
        prev->next = src->next;
    else
        t->src = src->next;
    if (KindMask(src, 0x60))
        Tuple::RemoveMemRefRegs(t, src);
    Tuple::Free(src);
}
static __forceinline void DropFromMarklist(tagTUPLELIST **head, Tuple *old)
{
    tagTUPLELIST *prev = 0;
    for (tagTUPLELIST *mark = *head; mark; prev = mark, mark = mark->next) {
        Tuple *t = mark->tuple;
        for (tagTUPLELIST *use = t->marked; use; use = use->next) {
            if (use->tuple != old)
                continue;
            Tuple *next = old->next;
            if (!next) {
                t->marked = (tagTUPLELIST *)-1;
                if (!prev)
                    *head = mark->next;
                else
                    prev->next = mark->next;
                break;
            }
            use->tuple = next;
        }
    }
}
static __forceinline void RemoveHere(Tuple *t)
{
    Read_prev(t)->next = Read_next(t);
    Read_next(t)->prev = Read_prev(t);
    Tuple::Free(t);
}

// Tuple::Remove ignores its second argument, and the whole-program link then drops it from the calls.
__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    Unlink(t);
    Free(t);
}

// Take the argument's temporary out of the call.
static __forceinline void RemoveArgument(Tuple *call, Tuple *assignment)
{
    Tuple::RemoveSrc(call, Tuple::FindSrcSym(call, assignment->DstSym()));
}

// @ 0x10060930 forced frame align on; speed off; counts entry=1000 fill L7#1=3/7 L10#1=3/7 L11#1=9/1 L17#1=8/2 L21#1=999/1 L32#1=1/0 L38#1=1/0 L48#1=1/0 L55#1=1/9 L66#1=1/0 L75#1=9/1 L80#1=9/1 L84#2=1/0 L106#1=4/6 L107#1=99/1 L109#1=17/3 L111#1=19/1 L123#1=999/1 L130#1=3/7 L136#1=99/1 L138#1=8/2 L144#1=1/0; reg _leaf$1 esi; cse L84#6 off; cse L86#2 off; reg _next$1 esi; reg _value$1 ecx; reg _temporary$1 eax; lines docs/forced/10060930.txt
Tuple *ActualsToFormals(Tuple *call, tagARGMAP *map, Tuple *where, Tuple *end, tagSYM **result, int,
                        tagTUPLELIST **marks)
{
    tagSYMLIST *scope = 0;
    Tuple *start = where;
    Tuple *assignments = where;

    *result = 0;
    for (; map; map = map->next) {
        map->formal->base->field_1c = 0;

        Tuple *value = map->substitute ? map->substitute : map->assignment;
        if (value->kind == 3) {
            tagSYM *sym = value->sym;
            if (Read_symbol(value->sym) && IsBit7(Read_symbol(value->sym)->field_3f))
                sym->base->symbol->field_3f &= 0x7f;
        }

        if (!map->substitute) {
            // The formal becomes a local variable with a symbol of its own.
            Tuple *assignment = map->assignment;
            tagSYM *formal;
            if (NeedsConversion(assignment, map->formal))
                formal = map->formal;
            else
                formal = SymMakeEquiv(map->formal, map->assignment->type, assignment->type.Size(), 0);
            map->formal = formal->base;
            unsigned char alignment = (unsigned char)(1i64 << (unsigned char)(map->formal->alignment - 1));
            tagSYMBOL *parameter = map->formal->symbol;
            unsigned long flags = parameter->flags;
            unsigned type = parameter->baseType;
            tagSYMBOL *symbol = newnametabwithname(0, tls_0.symbolTable, type, formal->size, 1, MEMPOOL_0, 4,
                                                   flags & 0x44000000, 0, 1);
            if (State()->field_dcf4 || IsDPDebugCodegen()) {
                tagSYMLIST *entry = (tagSYMLIST *)getmem(0, sizeof(tagSYMLIST));
                entry->symbol = symbol;
                entry->next = scope;
                scope = entry;
            }
            if (map->formal->symbol->flags & 0x2000000) {
                tagSYMBOL *old = map->formal->symbol;
                tagCORSIG *sig = Read_module(old) == Read_module(State())
                    ? old->corSig
                    : IMetaCopyCorSigToScope(&Read_module(old)->metaScope, &Read_module(State())->metaScope,
                                             old->corSig, 0);
                symbol->flags |= 0x2000000;
                symbol->corSig = sig;
            }
            State()->symbols.SetBeSym(symbol, map->formal);
            if (IsDPDebugCodegen() && map->formal->symbol)
                RecordFormalSubstitution(map->formal->symbol, map->formal);
            if (map->formal->symbol)
                State()->symbols.SetBeSym(map->formal->symbol, 0);
            map->formal->symbol = symbol;
            SsrChangeAlignment(symbol, (unsigned char)Log2(alignment));
            symbol->field_42_5 = IsBit4(map->formal->field_b);
            for (tagSYM *sym = map->formal; sym; sym = sym->nextEquiv)
                sym->kind = 4;

            Tuple::Unlink(map->assignment);
            Tuple::InsertAfter(assignments, map->assignment);
            if (where == assignments)
                where = map->assignment;
            MoveExpr(map->assignment, 0);

            // The assignment now sets the variable instead of the argument's temporary.
            assignment = map->assignment;
            if (NeedsConversion(assignment, formal)) {
                assignment->opcode = MapOpcode(0x514);
                RemoveArgument(call, map->assignment);
                SymFree(map->assignment->DstSym());
                Tuple::ReplaceDst(map->assignment, map->assignment->dst, Tuple::MakeSym(0x4fc, formal->type, formal));
                map->assignment->type = formal->type;
                continue;
            }
            unsigned long opcode = 0x510;
            if (assignment->opcode != 0x50d)
                opcode = 0x525;
            assignment->opcode = MapOpcode(opcode);
            RemoveArgument(call, map->assignment);
            SymFree(map->assignment->DstSym());
            if (map->assignment->opcode == 0x525) {
                Tuple *leaf = map->assignment->src;
                if (KindMask(leaf, 6) && Read_definition(leaf->sym)
                    && Read_kind(Read_definition(Read_sym(leaf))) == 0x12
                    && Read_intrinNum(Read_definition(Read_sym(leaf))) == 0x21b) {
                    // An intrinsic that returns the value gets the variable's address instead.
                    Tuple *definition = Read_definition(Read_sym(leaf));
                    Tuple *address = Tuple::MakeTmpUnary(0x50d, g_103e7a80, Tuple::MakeDataAddr(0x4fc, formal),
                                                         Tuple::InsertBefore, definition);
                    Tuple::InsertBeforeSrc(definition, definition->src, address->dst);
                    definition->intrinNum = 0x21c;
                    Tuple::RemoveDst(definition, definition->dst);
                    if (where == map->assignment)
                        where = map->assignment->prev;
                    WrnUpdateMarklist(marks, map->assignment, 0);
                    Tuple::Remove(map->assignment, 0);
                    map->assignment = 0;
                    continue;
                }
            }
            Tuple *variable = Tuple::MakeSym(0x4fc, map->assignment->type, formal);
            Tuple *old = map->assignment->dst;
            Tuple::ReplaceAndUnlinkDst(map->assignment, old, variable);
            Tuple::Free(old);
        } else {
            Tuple *leaf = map->substitute;
            if (!leaf->ud_link) {
                if (leaf->kind == 6)
                    leaf = leaf->src;
                if (KindMask(leaf, 6) && Read_definition(leaf->sym)) {
                    Tuple *definition = Read_definition(leaf->sym);
                    if (SduTreeHasSideEffect(definition) && where != definition) {
                        SduMoveTreeAfter(where, definition);
                        where = SduRemoveNoEffect(definition, 0);
                    } else {
                        SduRemoveNoEffect(definition, 0);
                    }
                }
            } else if (leaf->kind == 2) {
                tagSYM *temporary = leaf->sym;
                if (temporary->kind == 3 && !temporary->definition)
                    SymPromoteTmpvar(temporary, 0);
            }
            if (where == map->assignment)
                where = where->prev;
            RemoveSrcHere(call, Tuple::FindSrcSym(call, map->assignment->DstSym()));
            SymFree(map->assignment->DstSym());
            DropFromMarklist(marks, map->assignment);
            RemoveHere(map->assignment);
            SymFree(map->formal->base);
            if (!(map->substitute->operandFlags & 0x40))
                Tuple::Free(map->substitute);
        }
    }

    *result = 0;
    if (where->next->opcode == 0x57a && !where->next->dst)
        where = where->next;
    if (scope) {
        Tuple *open = Tuple::MakePragma(0x598);
        open->line = 0;
        open->scopeSymbols = scope;
        open->rangeNumber = 1;
        Tuple::InsertAfter(start, open);
        if (start == where)
            where = open;
        Tuple *close = Tuple::MakePragma(0x599);
        close->line = 0;
        close->rangeNumber = 1;
        close->scopeSymbols = scope;
        while (!end->IsOp(0x593))
            end = end->prev;
        Tuple::InsertBefore(end, close);
    }
    return where;
}
