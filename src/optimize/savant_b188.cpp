// build: /Zc:wchar_t-
// Functions of misc.obj, optimize.obj and p2symtab.obj.
#include <string.h>
#include "tuple.h"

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
struct ImportPrefix { char text[6]; };      // copied as one value: the original reads the text from memory

// @ 0x10126580 forced 0,1,2,5,6,11,23,27,26,28,34,35,36,37,24,25~,12,16,17,7,8,9,29,30,31,33,13,15,14,32/10,18,19,20,21,22,3,4
char *__fastcall symnames(tagSYMBOL *sym, char *name, int pool)
{
    char *p = State()->name + 1;
    if (p - State()->name + strlen(name) + 1 > sizeof(State()->name))
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2symtab.c", 0xd21);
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
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2symtab.c", 0xd79);
            memmove(p + 6, p, length + 1);
            *(ImportPrefix *)p = *(const ImportPrefix *)"__imp_";
        }
    }
    unsigned size = strlen(p) + 1;
    char *copy = getmem(pool, size);
    memcpy(copy, p, size);
    return copy;
}
