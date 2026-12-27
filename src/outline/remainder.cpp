// build: /Zc:wchar_t-
// Remaining outline.obj functions, recorded as open pending a byte-exact source.
#include <string.h>
#pragma intrinsic(memset)

struct tagFUNC;
struct tagSYM;
struct tagSYMBOL;
struct tagBLKNEST;
struct tagBESYMTAB;
enum tagMEMPOOL { POOL_0, POOL_LOCAL = 8 };

class TupleType {
public:
    union { unsigned bits; unsigned short size : 12; };
    unsigned BaseType() const { return bits >> 12 & 0x1f; }
    unsigned short Size() const { return (unsigned short)bits & 0xfff; }
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

// Tuple::kind of a leaf that is the address of a symbol
enum { KIND_ADDRESS = 3 };

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;                 // +0xc
    unsigned char field_d : 7;          // +0xd
    unsigned char isGcPtrRef : 1;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                     // +0x10
    int field_14;
    Tuple *prev;
    unsigned operandFlags;              // +0x1c
    unsigned short line;
    unsigned short field_22;
    int field_24;
    int field_28;
    int field_2c;
    Tuple *src;                         // +0x30
    Tuple *dst;                         // +0x34

    void set_isGcPtrRef(unsigned char value);
    static Tuple *FindNext(Tuple *t, unsigned char kind);
    static Tuple *GetListTail(Tuple *list);
    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *MakeSym(unsigned long opcode, TupleType type, tagSYM *sym);
    static Tuple *MakeSymSimple(tagSYM *sym);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeIndir(unsigned long opcode, TupleType type, tagSYM *sym, long offset, Tuple *base, Tuple *index,
                            unsigned pas, unsigned char restrictIndex);
    static Tuple *MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *src, void (*insert)(Tuple *, Tuple *),
                               Tuple *where);
    static Tuple *MakeTmpBinary(unsigned long opcode, TupleType type, Tuple *src1, Tuple *src2,
                                void (*insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *ReplaceSrc(Tuple *instr, Tuple *old, Tuple *leaf);
    static Tuple *ReplaceDst(Tuple *instr, Tuple *old, Tuple *leaf);
    static void SetSymbolTag(Tuple *instr, tagSYM *sym);
};

char *__fastcall getmem(unsigned pool, unsigned size);

struct tagCORSIG {
    unsigned size;
    unsigned char data[1];
};
struct tagCORSIGBUILDER;
struct tagCILMETASCOPE;

#pragma pack(push, 1)
// The metadata record of a managed symbol.
struct SymMetadata {
    char field_0[0x10];
    unsigned long token;                // +0x10
    signed char kind;                   // +0x14
};
// What the compiler keeps about a function.
struct FunctionInfo { char field_0[0x30]; tagSYM *registers; };
struct tagSYMBOL {
    char field_0[4];
    char *name;                         // +4
    char field_8[0x28 - 8];
    unsigned long hash;                 // +0x28
    char field_2c[0x36 - 0x2c];
    unsigned char field_36;             // +0x36
    char field_37[0x54 - 0x37];
    SymMetadata *metadata;              // +0x54
    char field_58[0x9e - 0x58];
    unsigned long token;                // +0x9e
    char field_a2[0xb2 - 0xa2];
    FunctionInfo *info;                 // +0xb2
};
#pragma pack(pop)
struct tagMOD { char field_0[0x2f4]; char scope[0x44]; unsigned attributeCtor; };

// tagSYM::kind
enum {
    SYM_REGISTER = 1,
    SYM_LOCAL_3 = 3,
    SYM_LOCAL_4 = 4,                    // has a block nesting depth
    SYM_LOCAL_5 = 5,
    SYM_LOCAL_6 = 6,
    SYM_FREE = 0x10,                    // an unused entry of the table
};

// One entry of the per-thread symbol table.
struct tagSYM {
    TupleType type;
    tagSYMBOL *symbol;                  // +4
    unsigned char kind;                 // +8
    char field_9[3];
    tagSYM *owner;                      // +0xc: the symbol this one is a part of, or itself
    tagSYM *next;
    char field_14[0x20 - 0x14];
    unsigned long key;                  // +0x20: what SymKeyToSym takes; the number of a register
    unsigned size;                      // +0x24
    int offset;                         // +0x28: in its owner
    char field_2c[0x30 - 0x2c];
    unsigned char restrictIndex;        // +0x30
    char field_31[0x38 - 0x31];
    unsigned char nestDepth;            // +0x38: the block nesting depth of a local
    // What the split finds out about the symbol.
    unsigned char usedOutside;          // +0x39: the parent uses it
    unsigned char usedInside;           // +0x3a: the outlined code uses it
    unsigned char byAddress;            // +0x3b: passed to the outlined function by address
    unsigned char field_3c;             // +0x3c: set by OtlSplitSymtabCallbackNew
    unsigned char field_3d;             // +0x3d
    char field_3e[2];
    tagSYM *copy;                       // +0x40: its copy in the outlined function's table
    char field_44[0x64 - 0x44];
};
struct SymChunk {
    SymChunk *next;
    tagSYM *end;
    unsigned field_8;
    tagSYM items[1];                    // +0xc
};
struct tagBESYMTAB { char field_0[0x10]; SymChunk *head; };
struct tagSYMWALKDATA {
    tagSYM **link;                      // where the instruction refers to the symbol
    Tuple *leaf;
    Tuple *instr;
    int isDst;
};
struct OutlineTls {
    char field_0[0x850];
    tagMOD *mod;                        // +0x850
    char field_854[0xebc0 - 0x854];
    int hasPas;                         // +0xebc0
    char field_ebc4[0x113f4 - 0xebc4];
    tagSYM *registers;                  // +0x113f4
    char field_113f8[0x11534 - 0x113f8];
    tagBESYMTAB *symbols;               // +0x11534
    char field_11538[0x11570 - 0x11538];
    tagBLKNEST *nestRoot;               // +0x11570
    tagBLKNEST **nestLookup;            // +0x11574: the nest node of every block number
    char field_11578[0x123f4 - 0x11578];
    int managed;                        // +0x123f4
};
extern __declspec(thread) OutlineTls tls_0;

tagCORSIGBUILDER *__fastcall IMetaGetNewCorsigBuilder(unsigned long, int);
unsigned long __fastcall WvmGetCorsigFromTupleList(tagCORSIGBUILDER *, Tuple *, unsigned char);
unsigned int __fastcall IMetaGetMethodParentToken(tagCILMETASCOPE *, unsigned int);
tagCORSIG *__fastcall IMetaGetCorsigFromCorsigBuilder(tagCORSIGBUILDER *, int);
unsigned long __fastcall IMetaAddNewMemberDef(tagCILMETASCOPE *, char *, unsigned long, unsigned char, tagCORSIG *, tagCORSIG *, unsigned long, unsigned char, unsigned int);
unsigned long __fastcall IMetaAddCustomAttribute(tagCILMETASCOPE *, unsigned, unsigned *, char *, const unsigned short *, int);

// One node of the debug-scope list: a nesting level and the neighbours.
struct DebugScope {
    unsigned short level;
    char pad_2[6];
    DebugScope *prev;
    DebugScope *next;
    char pad_10[8];
};

struct tagBLKNEST {
    tagBLKNEST *next;
    tagBLKNEST *child;
    tagBLKNEST *lastChild;
    tagBLKNEST *field_c;                // the parent
    Tuple *field_10;
    Tuple *field_14;
    int field_18;                       // the nesting depth
    DebugScope *first_scope;
    DebugScope *last_scope;
    unsigned char flag;                 // +0x24
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                       // +0x1c
};
struct tagFLOWGRAPH {
    tagBLOCK *first;
};

struct tagFUNC {
    tagSYMBOL *symbol;                  // +0
    int field_4;
    tagFLOWGRAPH *graph;                // +8
    char pad_c[0x28 - 0xc];
    DebugScope *scopes;                 // +0x28
    char pad_2c[0x68 - 0x2c];
    tagSYMBOL *field_68;                // +0x68
};

// The symbols a block-begin tuple declares.
struct SymList {
    SymList *next;
    tagSYMBOL *symbol;
};

tagSYM *__fastcall SSGetBESym(tagSYMBOL *);
void __fastcall OtlFillBlkNestLookup(tagBLKNEST *);

// The block number kept in a block tuple.
#define NEST_INDEX(t) (*(unsigned short *)&(t)->field_24)

// @ 0x101dfae0 forced shrinkwrap off; recalc k0 on
void __fastcall OtlSplitDebugInfo(tagFUNC *a, tagFUNC *b, tagBLKNEST *nest)
{
    if (a->scopes == 0)
        return;
    DebugScope *root = (DebugScope *)getmem(0, sizeof(DebugScope));
    DebugScope *head = (DebugScope *)getmem(0, sizeof(DebugScope));
    root->level = 0;
    root->next = head;
    head->level = 1;
    head->prev = root;
    b->scopes = root;

    DebugScope *first = nest->first_scope;
    DebugScope *last = nest->last_scope;
    if (nest->field_10->field_2c == 0) {
        if (first == last)
            return;
        first = first->next;
    }
    tagBLKNEST *p = nest->field_c;
    while (p->last_scope == last) {
        p->last_scope = first->prev;
        if (p->first_scope == last)
            p->first_scope = first->prev;
        if (p->next)
            p = p->next;
        else {
            p = p->field_c;
            if (p == 0)
                break;
        }
    }

    first->prev->next = last->next;
    if (last->next)
        last->next->prev = first->prev;
    first->prev = 0;
    last->next = 0;
    head->next = first;
    unsigned short delta = first->level - 2;
    do {
        first->level -= delta;
        first = first->next;
    } while (first);
}

// @ 0x101de350 forced frame align pad; conv ?IMetaAddCustomAttribute@@YIKPAUtagCILMETASCOPE@@IPAIPADPBGH@Z dead=5; conv ?IMetaGetNewCorsigBuilder@@YIPAUtagCORSIGBUILDER@@KH@Z dead=0,1; conv ?WvmGetCorsigFromTupleList@@YIKPAUtagCORSIGBUILDER@@PAVTuple@@E@Z dead=2; conv ?IMetaAddNewMemberDef@@YIKPAUtagCILMETASCOPE@@PADKEPAUtagCORSIG@@2KEI@Z dead=3,6,7; conv ?IMetaGetCorsigFromCorsigBuilder@@YIPAUtagCORSIG@@PAUtagCORSIGBUILDER@@H@Z align; reg t261 esi
void __fastcall OtlCreateMetadataForOutlinee(tagFUNC *a, tagFUNC *b)
{
    tagCORSIGBUILDER *builder = IMetaGetNewCorsigBuilder(0, 0);
    Tuple *entry = Tuple::FindNext(b->graph->first->first, 0x17);
    unsigned long count = WvmGetCorsigFromTupleList(builder, (Tuple *)entry->field_2c, 0);
    tagCORSIG *retSig = (tagCORSIG *)getmem(8, 5);
    retSig->data[0] = 1;                // void
    retSig->size = 1;
    tagSYMBOL *from = a->symbol;
    tagSYMBOL *to = b->symbol;
    unsigned parent = IMetaGetMethodParentToken((tagCILMETASCOPE *)tls_0.mod->scope, from->token);
    char *name = to->name;              // read before the inner call
    to->token = IMetaAddNewMemberDef((tagCILMETASCOPE *)tls_0.mod->scope, name, count, 0, retSig,
                                     IMetaGetCorsigFromCorsigBuilder(builder, 8), 0, 0, parent);
    to->metadata->token = to->token;
    SymMetadata *md = from->metadata;
    if (md && md->kind >= 0 && md->kind <= 5) {
        to->metadata->kind = 3;
        IMetaAddCustomAttribute((tagCILMETASCOPE *)tls_0.mod->scope, to->metadata->token,
                                &tls_0.mod->attributeCtor, 0, L"System.Runtime.CompilerServices.SuppressMergeCheckAttribute", 0);
    } else
        to->metadata->kind = 6;
}

struct tagBV { int field_0; unsigned char pool; };
// Where a walk over the bits of a tagBV stands.
struct tagSBVNEXTPOS { void *node; unsigned bits[2]; };
enum { REGISTER_COUNT = 364, NO_BIT = -1 };

tagBESYMTAB *SymSwapSymtab(tagBESYMTAB *);
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long size, long offset);
tagSYM *SymKeyToSym(unsigned long key);
void SymFree(tagSYM *);
void ItfRemoveSym(tagSYM *);
void SymWalkFunction(tagFUNC *, void (*callback)(tagSYMWALKDATA *), int);
void OtlSplitSymtabCallbackNew(tagSYMWALKDATA *);
void OtlSplitSymtabCallbackOld(tagSYMWALKDATA *);
void OtlSplitSymtabCallbackRewrite(tagSYMWALKDATA *);
void OtlSplitSharedSymbol(tagSYM *, tagFUNC *, tagFUNC *, tagBESYMTAB *, Tuple *call, Tuple *after, int);
void OtlCopyUnsharedSymbol(tagSYM *, tagFUNC *, tagFUNC *, tagBESYMTAB *);
tagBV *BvAllocPbv(tagMEMPOOL);
void SbvSetBit(tagBV *, unsigned long);
unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);
void SbvFree(tagBV *);

// The assumption keeps the first read of the table apart from the one in the loop test.
static __forceinline tagSYM *Registers()
{
    OutlineTls *state = &tls_0;
    __assume(state != 0);
    return state->registers;
}

// Builds the symbol table of the outlined function `to` out of that of `from`: a symbol both use becomes a parameter,
// the others move. `moved` collects the hashes of the symbols that `from` has lost.
// @ 0x101e0040 forced conv ?OtlSplitSharedSymbol@@YIXPAUtagSYM@@PAUtagFUNC@@1PAUtagBESYMTAB@@PAVTuple@@3H@Z dead=6; prio unused 25; frame align pad
tagBESYMTAB *OtlSplitSymbolTable(tagFUNC *from, tagFUNC *to, tagBLKNEST *nest, Tuple *call, int flag, tagBV *moved)
{
    tagBESYMTAB *oldTable = SymSwapSymtab(0);
    tagBESYMTAB *newTable = SymSwapSymtab(oldTable);
    for (SymChunk *chunk = tls_0.symbols->head; chunk; chunk = chunk->next) {
        for (tagSYM *sym = chunk->items; sym < chunk->end; sym++) {
            if (sym->kind != SYM_FREE) {
                sym->usedOutside = sym->kind == SYM_LOCAL_5 && !sym->field_3d;
                sym->usedInside = 0;
                sym->byAddress = 0;
                sym->field_3c = 0;
                sym->copy = 0;
            }
        }
    }
    tagSYM *reg = Registers();
    tagSYM *newRegisters = to->symbol->info->registers;
    while (++reg < tls_0.registers + REGISTER_COUNT)
        reg->copy = &newRegisters[reg->key];
    if (from->field_68)
        SSGetBESym(from->field_68)->usedOutside = 1;
    SymWalkFunction(to, OtlSplitSymtabCallbackNew, 0);
    SymWalkFunction(from, OtlSplitSymtabCallbackOld, 0);

    Tuple *lastArgument = Tuple::GetListTail(call->src);
    tagBV *unused = BvAllocPbv(POOL_LOCAL);
    unused->pool = POOL_LOCAL;
    for (SymChunk *chunk = tls_0.symbols->head; chunk; chunk = chunk->next) {
        for (tagSYM *sym = chunk->items; sym < chunk->end; sym++) {
            if (sym->kind != SYM_FREE && sym->owner == sym && sym->usedInside) {
                if ((sym->kind == SYM_LOCAL_3 || sym->kind == SYM_LOCAL_4 || sym->kind == SYM_LOCAL_5 || sym->kind == SYM_LOCAL_6)
                    && !sym->field_3d
                    && (sym->usedOutside || (sym->kind == SYM_LOCAL_4 && sym->nestDepth < nest->field_18)))
                    OtlSplitSharedSymbol(sym, from, to, newTable, call, lastArgument, flag);
                else {
                    OtlCopyUnsharedSymbol(sym, from, to, newTable);
                    if (!sym->usedOutside && !sym->field_3d)
                        SbvSetBit(unused, sym->key);
                }
            }
        }
    }

    tls_0.symbols = newTable;
    SymWalkFunction(to, OtlSplitSymtabCallbackRewrite, 0);
    tls_0.symbols = oldTable;
    tagSBVNEXTPOS pos;
    for (unsigned long key = SbvNextEx(unused, &pos); key != NO_BIT; key = SbvNextEx(0, &pos)) {
        tagSYM *sym = SymKeyToSym(key);
        if (moved && sym->symbol && !(sym->symbol->field_36 & 0x20))
            SbvSetBit(moved, sym->symbol->hash);
        ItfRemoveSym(sym);
        SymFree(sym);
    }
    SbvFree(unused);
    return newTable;
}

// The assumptions keep every read of the leaf a read of its own.
static __forceinline unsigned short SizeOf(Tuple *leaf) { __assume(leaf != 0); return leaf->type.Size(); }

static __forceinline unsigned char KindOf(Tuple *leaf)
{
    unsigned char kind = leaf->kind;
    __assume(leaf != 0);
    return kind;
}

// The index of the memory set (PAS) for a read through the by-address parameter.
static __forceinline unsigned PointeePas(Tuple *leaf, TupleType type)
{
    if (tls_0.hasPas)
        return 4;
    if (leaf->isGcPtrRef || type.BaseType() == 3 || type.BaseType() == 4)
        return 1;
    if (type.BaseType() == 5)
        return 2;
    return 0;
}
