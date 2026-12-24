// build: ltcg
// Takes the scope markers out of a function. A local whose storage other locals share is marked as changed where its
// scope begins (interf.obj).
#include "accessors.h"

struct tagBV;
class Tuple;

class TupleType {
public:
    unsigned bits;
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

struct tagSYMBOL {
    unsigned char field_0[0x28];
    unsigned long key;              // 0x28
};

struct tagSYM {
    TupleType type;                 // 0x00
    unsigned char field_4[4];
    unsigned char kind;             // 0x08
};

struct ScopeLocal {
    ScopeLocal *next;               // 0x00
    tagSYMBOL *symbol;              // 0x04
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned long opcode;           // 0x08: 0x598 a scope begins, 0x599 it ends
    unsigned char kind;             // 0x0c: 0x11 a conditional branch, 0x16 a marker
    unsigned char flags;            // 0x0d: 1 an instruction
    unsigned char field_e[2];
    TupleType type;                 // 0x10
    unsigned char field_14[4];
    Tuple *prev;                    // 0x18
    unsigned char field_1c[4];
    unsigned short line;            // 0x20
    unsigned char field_22[6];
    ScopeLocal *locals;             // 0x28: a marker's
    unsigned char field_2c[0x3c - 0x2c];
    unsigned char exceptFlags;      // 0x3c

    static Tuple *MakeExcept(unsigned long opcode, TupleType type);
    static Tuple *MakeSym(unsigned long opcode, TupleType type, tagSYM *sym);
    static Tuple *AppendDst(Tuple *t, Tuple *dst);
    static Tuple *FindPrevInstr(Tuple *t);
    static Tuple *FindNextInstr(Tuple *t);
    static void InsertAfter(Tuple *at, Tuple *t);
    static void InsertBefore(Tuple *at, Tuple *t);
    static void Remove(Tuple *t, int);
};

struct tagBLOCK {
    unsigned char field_0[0x1c];
    Tuple *first;                   // 0x1c
    Tuple *last;                    // 0x20
};
struct FuncCode {
    tagBLOCK *first;                // 0x00
    tagBLOCK *last;                 // 0x04
};
struct tagFUNC {
    unsigned char field_0[8];
    FuncCode *code;                 // 0x08
    unsigned char field_c[0x48 - 0xc];
    unsigned line;                  // 0x48: the function's first line
    unsigned char field_4c[0xe4 - 0x4c];
    unsigned flags_e4;              // 0xe4
};

// The map from the front end's symbols to ours.
struct SymMapEntry {
    SymMapEntry *next;              // 0x00
    tagSYMBOL *symbol;              // 0x04
    tagSYM *sym;                    // 0x08
};

tagSYM *SSGetBESym(tagSYMBOL *symbol);
unsigned SSGetPASIndex(tagSYMBOL *symbol);
int StkIsScopeSensitiveLocal(tagSYM *sym);
unsigned char SbvTestBit(tagBV *bv, unsigned long bit);

extern const unsigned long SymExtractOpcode[];
// The thread's block of the compiler's state. This LTCG link places its first member at 0xb0.
struct ThreadState {
    unsigned char field_b0[0x858 - 0xb0];
    SymMapEntry *symbols[0x400];    // 0x858
    unsigned char field_1858[0xdcb0 - 0x1858];
    unsigned line;                  // 0xdcb0: the line of the instruction at work
    unsigned char field_dcb4[0xdcbc - 0xdcb4];
    unsigned lineInFunction;        // 0xdcbc
    unsigned char field_dcc0[0xebfc - 0xdcc0];
    tagBV *field_ebfc;
    unsigned char field_ec00[0x123f4 - 0xec00];
    int wvm;                        // 0x123f4: set for a WVM function
};
extern __declspec(thread) ThreadState tls_b0;

static __forceinline tagSYM *Lookup(tagSYMBOL *symbol)
{
    SymMapEntry **map = tls_b0.symbols;
    __assume(map != 0);
    SymMapEntry *entry = map[symbol->key & 0x3ff];
    while (entry && entry->symbol != symbol)
        entry = entry->next;
    return entry ? entry->sym : 0;
}

// The bodies of src/tuple/search.cpp: the caller relies on Prev keeping ecx and Next keeping edx.
__declspec(noinline) Tuple *Tuple::FindPrevInstr(Tuple *t)
{
    for (t = t->prev; t; t = t->prev)
        if (t->flags & 1)
            return t;
    return 0;
}

__declspec(noinline) Tuple *Tuple::FindNextInstr(Tuple *t)
{
    for (t = t->next; t; t = t->next)
        if (t->flags & 1)
            return t;
    return 0;
}

// @ 0x100cc6d0 forced 0,1,41,42,2,4,39,40,5,6,7,8,9,10,12,13,15,16,17,19,20,22,35,36,37,38,3,11,18,23,24,25,33,34,26,27,28,29,30,31,32,14,21; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; cse L15#4 off; cse L15#6 off; cse L15#7 off; reg symbol ebx; spill end#2; reg __tls_index#2 ecx; reg __tls_array#1 ecx; reg __tls_array#2 edx; reg t536 edx
void ItfRemoveScopes(tagFUNC *func)
{
    Tuple *end = func->code->last->last;
    for (Tuple *t = func->code->first->first->next, *next; t != end; t = next) {
        next = t->next;
        if (t->kind != 0x16)
            continue;
        tls_b0.lineInFunction = t->line;
        if (t->line)
            tls_b0.line = t->line + func->line;
        if (t->opcode == 0x598) {
            if (t->prev->opcode != 0x592 && !tls_b0.wvm) {
                for (ScopeLocal *local = t->locals; local; local = local->next) {
                    tagSYMBOL *symbol = local->symbol;
                    if (Lookup(symbol) && StkIsScopeSensitiveLocal(Lookup(symbol))
                        && SbvTestBit(tls_b0.field_ebfc, SSGetPASIndex(symbol))) {
                        tagSYM *sym = SSGetBESym(local->symbol);
                        Tuple *except = Tuple::MakeExcept(0x577, sym->type);
                        except->exceptFlags |= 1;
                        Tuple *before = Tuple::FindPrevInstr(t);
                        Tuple *after = Tuple::FindNextInstr(t);
                        if (after && after->kind == 0x11 && before && before->opcode == 0x53d) {
                            // Not between a comparison and the branch on it.
                            Tuple *at = after->next;
                            while (at && !(at->flags & 1))
                                at = at->next;
                            if (at)
                                Tuple::InsertBefore(at, except);
                        } else {
                            Tuple::InsertAfter(t, except);
                        }
                        Tuple::AppendDst(except, Tuple::MakeSym(SymExtractOpcode[sym->kind], sym->type, sym));
                        func->flags_e4 |= 0x80000000;
                    }
                }
            }
            Tuple::Remove(t, 0);
        } else if (t->opcode == 0x599) {
            Tuple::Remove(t, 0);
        }
    }
    tls_b0.lineInFunction = 0;
}
