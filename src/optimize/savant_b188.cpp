// Functions of misc.obj, optimize.obj and p2symtab.obj.
#include <string.h>
#include "tuple.h"

extern const unsigned short g_10018870[];
extern char g_10017754[];
extern char g_10017758[];
__declspec(noreturn) void assert(const unsigned short *expr, int line);
char *getmem(unsigned pool, unsigned size);
#pragma intrinsic(strlen)
Tuple *__fastcall SduRemoveNoEffect(Tuple *t, int how);
Tuple *__fastcall OptTreeToTuples(Tuple *t);

extern __declspec(thread) char tls_0[];   // the thread block
extern __declspec(thread) char tls_8[];   // its first struct

// A symbol, only as far as these functions read it.
#pragma pack(push, 1)
struct tagSYM {
    char field_0[0x18];
    Tuple *definition;      // 0x18
};
struct tagSYMBOL {
    tagSYMBOL *next;        // 0x00
    char *name;             // 0x04
    char field_8[0x18];     // 0x08
    unsigned flags;         // 0x20
    char field_24[0x10];    // 0x24
    unsigned char field_34; // 0x34
    unsigned char field_35; // 0x35
    char field_36[5];       // 0x36
    unsigned long flags_3b; // 0x3b
    char field_3f[5];       // 0x3f
};
#pragma pack(pop)

// The compiler state at thread offset 0x850, as far as this reads it.
struct tagGLOBALSTATE {
    char field_0[0x398];
    unsigned char flags_398; // 0x398
};

// ---- misc.obj ----

// Only the fields this function reads: a block's last tuple and the bit set MdmAddToGenSet fills
// (gen is at 0x24 in the block, as sw_liveness.cpp has it).
struct tagBLOCK {
    char field_0[0x20];
    Tuple *last;            // 0x20
    unsigned long gen;      // 0x24
    char field_28[0xbc];    // the rest of the block is not read here
};

void __fastcall MdmAddToGenSet(Tuple *t, tagBLOCK *set);

static __forceinline bool IsBranchOpcode(unsigned op)
{
    return op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}

// @ 0x100b57d0 open 91% regalloc: the original keeps block->last in edx across the FindPrevLabelOrInstrBB call (its unit had a second copy of that helper) and holds 1 in edi; ours spills both
Tuple *__fastcall MscSWRestoreAtEndOfBlock(unsigned long reg, tagBLOCK *block)
{
    Tuple *last = block->last;
    Tuple *t = Tuple::FindPrevLabelOrInstrBB(last);
    if (!t)
        return last->prev;
    unsigned long one = 1;
    for (;;) {
        int skip = 1;
        if (t->kind == 0x11 && !t->field_3c) {
            unsigned op = t->opcode;
            if (op == 0x54d)
                skip = 0;
            else if (op > 0x5bb)
                skip = IsBranchOpcode(op);
        }
        if (!skip) {
            Tuple *next = t->src->next;
            unsigned isReg = (one << next->kind) & 6;
            if (!isReg || !next->sym->definition)
                return 0;
            tagBLOCK set;
            Tuple *p = next->sym->definition;
            set.gen = 0;
            Tuple *saved = p->prev;
            while (p->kind != KIND_BLOCK) {
                if (p->flags & TUPLE_IS_INSTR)
                    MdmAddToGenSet(p, &set);
                p = p->next;
                saved = p->prev;
            }
            unsigned bit = *(int *)(tls_8 + 0x113ec + reg * 0x64 + 0x2c) + (reg > 16 ? 16 : 0);
            if (set.gen & (one << bit))
                return t->prev;
            t = saved;
            continue;
        }
        unsigned keep = (one << t->kind) & 0xa0000;
        if (t->kind == 0xf || keep)
            t = t->prev;
        return t;
    }
}

// ---- p2symtab.obj ----

// The fields of a symbol, each read again at every use. The assertion behind a read keeps c2 from folding it into the
// test that follows.
static __forceinline unsigned KindOf(tagSYMBOL *sym) { unsigned kind = sym->field_34; __assume(kind < 256); return kind; }
static __forceinline unsigned char Mark35(tagSYMBOL *sym) { unsigned char mark = sym->field_35; __assume(sym != 0); return mark; }
static __forceinline unsigned IsImported(tagSYMBOL *sym) { unsigned bit = sym->flags_3b >> 10 & 1; __assume(sym != 0); return bit; }
static __forceinline unsigned ConventionOf(tagSYMBOL *sym) { unsigned kind = sym->flags & 0x1c; __assume(sym != 0); return kind; }

// The thread's state, as far as this reads it.
struct NameState {
    char field_0[0x848];
    tagGLOBALSTATE *global;     // 0x848
    char field_84c[0x2870 - 0x84c];
    char name[0x1020];          // 0x2870: where a decorated name is put together
};
static __forceinline NameState *State() { NameState *state = (NameState *)tls_8; __assume(state != 0); return state; }

// The name a symbol gets in the object file, copied into `pool`: with '@' or '$' in front, or with __imp_ for an import.
// The copy starts at the buffer's second byte, so that one character can go before it.
// @ 0x10126580 forced 0,1,2,5,6,11,23,27,26,28,34,35,36,37,24,25~,12,16,17,7,8,9,29,30,31,33,13,15,14,32/10,18,19,20,21,22,3,4
char *__fastcall symnames(tagSYMBOL *sym, char *name, int pool)
{
    char *p = State()->name + 1;
    if (p - State()->name + strlen(name) + 1 > sizeof(State()->name))
        assert(g_10018870, 0xd21);
    strcpy_s(p, State()->name + sizeof(State()->name) - p, name);
    if (*name != '?') {
        if (!(sym->flags & 0x200000)
            || !((KindOf(sym) == 1 && (sym->flags & 0x1000000)) || (KindOf(sym) == 4 && (sym->flags & 0xc) == 0xc))) {
            if (KindOf(sym) == 1) {
            } else if (KindOf(sym) == 3) {
                if (Mark35(sym))
                    return 0;
                *--p = '$';
            } else if (KindOf(sym) == 4) {
                unsigned convention = ConventionOf(sym);
                if (convention && (convention == 4 || convention != 0x10 && (convention == 0x14 || convention == 0x18)))
                    *--p = '@';
            }
        }
    }
    switch (KindOf(sym)) {
    case 4:
        if (State()->global->flags_398 & 2)
            break;
    case 1:
        if (IsImported(sym)) {
            unsigned length = strlen(p);
            if (p - State()->name + length + 7 > sizeof(State()->name))
                assert(g_10018870, 0xd79);
            memmove(p + 6, p, length + 1);
            *(unsigned *)p = *(unsigned *)g_10017754;                       // "__im"
            *(unsigned short *)(p + 4) = *(unsigned short *)g_10017758;     // "p_"
        }
    }
    unsigned size = strlen(p) + 1;
    char *copy = getmem(pool, size);
    memcpy(copy, p, size);
    return copy;
}
