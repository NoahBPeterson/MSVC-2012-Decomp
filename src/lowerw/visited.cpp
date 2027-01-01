// Clearing visited flags on the symbols used by a function, lowerw.obj.
#include "func.h"

struct Sym;
struct Tup;

struct Instr {
    char pad_0[4];
    Instr *next;          // +4
    char pad_8[5];
    unsigned char flags;  // +0xd
    char pad_e[0x26];
    Tup *field_34;        // +0x34, the instruction's tuple list
};
struct InstrHead {
    char pad_0[0x1c];
    Instr *head;          // +0x1c
};
struct Inner { InstrHead *list; };

struct Sym {
    char pad_0[0xa];
    unsigned char flags;  // +0xa
    char pad_b[0xd];
    void *field_18;       // +0x18
};
struct Tup {
    char pad_0[4];
    Tup *next;            // +4
    char pad_8[4];
    unsigned char kind;   // +0xc
    char pad_d[0x17];
    Sym *field_24;        // +0x24
};

// @ 0x100efd50 forced 0,3,6,7,8,9,1,2,4,5,10
void __fastcall WvmClearVisitedSym(tagFUNC *func)
{
    Instr *outer = ((Inner *)func->graph)->list->head;
    while (outer) {
        if (outer->flags & 1) {
            Tup *t = outer->field_34;
            while (t) {
                if (t->kind == 2) {
                    Sym *sym = t->field_24;
                    if (!sym->field_18)
                        sym->flags &= 0xfd;
                }
                t = t->next;
            }
        }
        outer = outer->next;
    }
}
