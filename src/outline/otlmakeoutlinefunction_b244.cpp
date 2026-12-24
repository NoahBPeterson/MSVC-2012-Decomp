// build: ltcg /EHs-c-
// Makes the function that takes over a range of another one's instructions.
#include "pool.h"
#include <list>

class Tuple;
struct tagSYMBOL;
struct tagSYMTAB;
struct tagBESYMTAB;
struct DebugScope;
struct tagBV { int words; unsigned char pool; };
enum tagMEMPOOL { SYM_LIST_POOL = 0x21 };

struct tagSYM;
typedef std::list<tagSYM *, UTCPoolAllocator<33, tagSYM *> > SymPtrList;

struct tagFUNC {
    tagSYMBOL *symbol;                  // +0
    char field_4[0x14];
    tagSYMTAB *symbols;                 // +0x18
    char field_1c[4];
    int field_20;                       // +0x20
    int field_24;
    DebugScope *scopes;                 // +0x28
    char field_2c[0x1c];
    int field_48;                       // +0x48
    char field_4c[0xe4 - 0x4c];
    // +0xe4: the attributes of the function
    unsigned e4_0 : 1, e4_1 : 1, e4_2 : 1, e4_3 : 1, e4_4 : 1, e4_5 : 1, e4_6 : 2;
    unsigned e4_8 : 1, e4_9 : 5, e4_14 : 1, e4_15 : 17;
    // +0xe8
    unsigned e8_0 : 2, e8_2 : 1, e8_3 : 11, e8_14 : 1, e8_15 : 10, e8_25 : 1, e8_26 : 5, e8_31 : 1;
    char field_ec[0x20];
};

// What is kept of an outlined function until it is compiled.
struct OutlinedProc {
    tagFUNC *func;
    tagBESYMTAB *symbolTable;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0xb2];
    OutlinedProc *outlined;             // +0xb2
};
#pragma pack(pop)

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind, flags, field_e, condition;
    int type;
    int field_14;
    Tuple *prev;
    int field_1c;
    unsigned short line;                // +0x20
    unsigned short field_22;
    int field_24;
    int field_28;                       // +0x28

    static Tuple *MakeBlock();
    static Tuple *MakeEntry(tagFUNC *);
    static Tuple *MakeExit(tagFUNC *);
    static Tuple *MakePragma(unsigned long);
    static void InsertListAfter(Tuple *where, Tuple *list, Tuple *tail);
    static void InsertAfter(Tuple *where, Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
    static void MoveRangeBefore(Tuple *where, Tuple *first, Tuple *last);
};

// The nest of blocks that moves out: its first and last tuple.
struct tagBLKNEST {
    char field_0[0x10];
    Tuple *first;                       // +0x10
    Tuple *last;                        // +0x14
    char field_18[0xc];
    unsigned char isVolatile;           // +0x24
};

struct ThreadState {
    char field_0[0xdcbc];
    int line;                           // +0xdcbc
    char field_dcc0[0x11578 - 0xdcc0];
    int regionPragma;                   // +0x11578
    int field_1157c;
    char field_11580[0x123f4 - 0x11580];
    int managed;                        // +0x123f4
};
extern __declspec(thread) ThreadState tls_130;

tagBV *BvAllocPbv(tagMEMPOOL);
void FgBuildNullFlowGraph(tagFUNC *, Tuple *, Tuple *, int);
void Vectorize_PAR_OutlineBeforeSplitSym(tagFUNC *, tagSYM **, tagSYM **, SymPtrList &);
void Vectorize_PAR_OutlineAfterSplitSym(tagFUNC *, tagFUNC *, tagSYM *, tagSYM *, SymPtrList &, tagBV *);
void OtlSplitDebugInfo(tagFUNC *, tagFUNC *, tagBLKNEST *);
tagBESYMTAB *OtlSplitSymbolTable(tagFUNC *, tagFUNC *, tagBLKNEST *, Tuple *, int, tagBV *);
void OtlFinalizeFuncSplit(tagFUNC *, tagFUNC *);
void OtlMakeVolatile(Tuple *, Tuple *);
void OtlInsertProperArgumentCasts(tagFUNC *);
void OtlCreateMetadataForOutlinee(tagFUNC *, tagFUNC *);
tagSYMBOL *symadd(tagSYMBOL *, int);

// Its own body (tuple/callsym.cpp, 0x101789e0): the caller below relies on edx, which it leaves alone.
__declspec(noinline) void Tuple::MoveRangeBefore(Tuple *where, Tuple *first, Tuple *last)
{
    if (first->prev)
        first->prev->next = last->next;
    if (last->next)
        last->next->prev = first->prev;
    first->prev = where->prev;
    where->prev = last;
    last->next = where;
    first->prev->next = first;
}

// @ 0x101dec60 forced inline ??0?$list@PAUtagSYM@@V?$UTCPoolAllocator@$0CB@PAUtagSYM@@@@@std@@QAE@XZ#1/??0?$_List_buy@PAUtagSYM@@V?$UTCPoolAllocator@$0CB@PAUtagSYM@@@@@std@@QAE@ABV?$UTCPoolAllocator@$0CB@PAUtagSYM@@@@@Z#1/??0?$_List_alloc@$0A@U?$_List_base_types@PAUtagSYM@@V?$UTCPoolAllocator@$0CB@PAUtagSYM@@@@@std@@@std@@QAE@ABV?$UTCPoolAllocator@$0CB@PAUtagSYM@@@@@Z#1 no; conv ??0?$_List_alloc@$0A@U?$_List_base_types@PAUtagSYM@@V?$UTCPoolAllocator@$0CB@PAUtagSYM@@@@@std@@@std@@QAE@ABV?$UTCPoolAllocator@$0CB@PAUtagSYM@@@@@Z dead=1; conv ?OtlSplitSymbolTable@@YIPAUtagBESYMTAB@@PAUtagFUNC@@0PAUtagBLKNEST@@PAVTuple@@HPAUtagBV@@@Z dead=4; frame align on
tagFUNC *OtlMakeOutlineFunction(tagFUNC *from, tagSYMBOL *symbol, tagBLKNEST *nest, Tuple *where, int flag, int parallel)
{
    tagFUNC *func = (tagFUNC *)getmem(0, sizeof(tagFUNC));
    func->symbol = symbol;
    func->symbols = (tagSYMTAB *)getmem(0, 0x1000);
    // This file's own link puts tls_130 at 0x130 of the thread's block; the state itself starts at 0.
    ThreadState *state = (ThreadState *)((char *)&tls_130 - 0x130);
    state->field_1157c = 0;
    func->field_48 = from->field_48;
    func->field_24 = from->field_24;
    func->e4_5 = from->e4_5;
    func->field_20 = from->field_20;
    func->e4_14 = from->e4_14;
    func->e4_8 = from->e4_8;
    func->e8_25 = from->e8_25;
    func->e8_2 = from->e8_2;
    func->e8_14 = from->e8_14;
    func->e4_3 = from->e4_3;
    func->e4_1 = from->e4_1;
    func->e4_2 = from->e4_2;
    func->e4_4 = from->e4_4;
    func->e8_31 = from->e8_31;

    Tuple *first, *last;
    // The two blocks are in the source for the stack slots: head and tail share theirs with lower and upper.
    {
        Tuple *head = Tuple::MakeBlock();
        Tuple *tail = Tuple::MakeBlock();
        Tuple::InsertListAfter(head, tail, 0);
        first = nest->first;
        last = nest->last;
        Tuple::MoveRangeBefore(tail, first, last);
        state->line = first->line;
        Tuple::InsertAfter(head, Tuple::MakeEntry(func));
        state->line = last->line;
        Tuple::InsertBefore(tail, Tuple::MakeExit(func));
        if (state->regionPragma != -1) {
            Tuple *pragma = Tuple::MakePragma(0x59a);
            pragma->field_28 = state->regionPragma;
            Tuple::InsertAfter(head, pragma);
        }
        FgBuildNullFlowGraph(func, head, tail, 0);
    }

    {
        tagBV *moved = 0;
        SymPtrList syms;
        tagSYM *lower, *upper;
        if (parallel) {
            Vectorize_PAR_OutlineBeforeSplitSym(func, &lower, &upper, syms);
            moved = BvAllocPbv(SYM_LIST_POOL);
            moved->pool = SYM_LIST_POOL;
        } else
            OtlSplitDebugInfo(from, func, nest);
        tagBESYMTAB *table = OtlSplitSymbolTable(from, func, nest, where, flag, moved);
        symbol->outlined->func = func;
        symbol->outlined->symbolTable = table;
        OtlFinalizeFuncSplit(from, func);
        if (parallel)
            Vectorize_PAR_OutlineAfterSplitSym(from, func, lower, upper, syms, moved);
        if (nest->isVolatile)
            OtlMakeVolatile(first, last);
        if (state->managed) {
            OtlInsertProperArgumentCasts(func);
            OtlCreateMetadataForOutlinee(from, func);
        }
        symadd(symbol, 0);
    }
    return func;
}
