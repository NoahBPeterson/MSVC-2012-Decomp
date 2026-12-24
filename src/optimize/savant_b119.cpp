// build: ltcg /Oi
// optimize.obj: the shift peephole (OptShiftRightByOffset).

#include "tuple.h"

struct tagSYM;

struct DpContext {
    char field_0[0x5c];
    unsigned long flags;            // 0x5c
};
// The thread's state; it is one structure at offset 8.
struct ThreadState {
    char field_0[0xdd1c];
    DpContext *dpContext;           // 0xdd1c
    char field_dd20[0x123ec - 0xdd20];
    int field_123ec;                // 0x123ec: a flag that limits which types may share a value
};
struct TLSBLOCK {
    char field_0[8];
    ThreadState state;              // 0x08
};
__declspec(thread) TLSBLOCK tls_0;

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

void __fastcall OptModifyAddr(Tuple *t, int size, long offset);
unsigned long __fastcall MapOpcode(unsigned long op);

struct tagSYM {
    char field_0[8];
    unsigned char storage;          // 0x08
    char field_9[2];
    unsigned char flags_b;
};

// An integer constant tuple: its value at +0x28 (operand_types.cpp reads it the same way).
struct IntLeaf {
    char field_0[0x28];
    __int64 value;
};

// The low 12 bits of a tuple type are its size in bytes.
struct SizeWord {
    unsigned short size : 12;
};

static __forceinline unsigned ByteSize(Tuple *t)
{
    return ((SizeWord *)&t->type)->size;
}

// The thread state, reached through a pointer to it (docs/codegen.md, "Thread-local state").
static __forceinline int &State_123f4()
{
    ThreadState *state = &tls_0.state;
    __assume(state != 0);
    return state->field_123ec;
}

// As in p2dpc/stubprocessing.cpp and optimize/isdataref.cpp. The two stand here because the whole-program link knows
// that they leave edx alone.
__declspec(noinline) int __fastcall InDPStubProcessing()
{
    DpContext *context = tls_0.state.dpContext;
    if (context && (context->flags & 0x8000000))
        return 1;
    return 0;
}
__declspec(noinline) int __fastcall OptIsDataRef(Tuple *t)
{
    if (t->kind == 6)
        return 1;
    if (t->kind == 2 && t->sym->storage != 4 && t->sym->storage != 3 && t->sym->storage != 5 && t->sym->storage != 6)
        return 1;
    return 0;
}

// @ 0x10170130 forced 0,1,6,5,2,3,7,8,9,12,14,15,17,18,19,16,10,11,13/4~; speed off; counts entry=1000 fill; frame align pad
Tuple *__fastcall OptShiftRightByOffset(Tuple *t, int n)
{
    if (State_123f4() && FWvmSafe.value)
        return 0;
    if (InDPStubProcessing())
        return 0;
    Tuple *src = t->src;
    Tuple *off = src->next;
    if (!OptIsDataRef(src))
        return 0;
    if (off->kind != 7)
        return 0;
    __int64 value = ((IntLeaf *)off)->value;
    __int64 q = value / 8;
    if (value % 8)
        return 0;
    if (src->kind == 2 && (src->sym->flags_b & 4))
        return 0;
    int size = ByteSize(t) - (int)q;
    if (n == 0 || size < n)
        n = size;
    int m = (int)value / 8;
    if (n != 1) {
        if (n != 2)
            return 0;
        if (m & 1)
            return 0;
    }
    OptModifyAddr(src, n, m);
    t->opcode = MapOpcode(0x514);
    Tuple::RemoveSrc(t, off);
    return t;
}

// reader.obj: the local blocks of the scope pragmas.

struct tagSYMLIST;
struct PragmaSymbol;

struct tagBLOCK {
    char field_0[0x1c];
    void *marker;                   // +0x1c: the block's first tuple
};

struct tagGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};

struct ScopeBlock {
    char field_0[4];
    tagSYMLIST *toEmit;             // +0x04: symbols waiting to be written out
    ScopeBlock *field_8;           // +0x08: the enclosing block
    ScopeBlock *field_c;           // +0x0c: the next block of the chain
};

struct ScopeState {
    char field_0[0xc];
    ScopeBlock *field_c;
};

struct tagFUNC {
    char field_0[8];
    tagGRAPH *graph;                // +0x08
    char field_c[0x1c];
    ScopeState *field_28;           // +0x28
};

struct tagSYMLIST {
    tagSYMLIST *next;
    PragmaSymbol *sym;
};

struct PragmaSymbol {
    char field_0[0x36];
    unsigned char flags_36;
    char field_37[9];
    unsigned char flags_40;
};

// A 0x598/0x599 scope pragma tuple.
struct PragmaTuple {
    char field_0[4];
    PragmaTuple *next;              // +0x04
    unsigned long opcode;           // +0x08
    char field_c[0x18];
    unsigned char flag_24;          // +0x24
    char field_25[3];
    tagSYMLIST *syms;               // +0x28
    ScopeBlock *block;              // +0x2c
};

void __fastcall db_to_be_emitted(tagSYMLIST **list, PragmaSymbol *sym);
