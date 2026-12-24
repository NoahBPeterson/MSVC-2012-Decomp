// pogomd.obj: fix the LEA/label tuples of a function (and of the functions its
// handler chain reaches) before PGO instrumentation code is generated.
#include "tuple.h"
#include "sym.h"

struct Handler;
struct HandlerList {
    Handler *handler;               // +0
    HandlerList *next;              // +4
};
struct Handler {
    char pad_0[4];
    int kind;                       // +4
    char pad_8[0x40];
    tagFUNC *func;                  // +0x48
};
struct tagFUNCBody {
    char pad_0[0x1c];
    Tuple *first;                   // +0x1c
};
struct tagFUNC {
    char pad_0[8];
    struct { tagFUNCBody *body; } *field_8;   // +8
    char pad_c[0x24];
    HandlerList *handlers;          // +0x30
};

extern __declspec(thread) unsigned char tls_0[0x13000];
#define tls_dccc  (*(tagFUNC **)(tls_0 + 0xdccc))
#define tls_123f4 (*(int *)(tls_0 + 0x123f4))

unsigned long __fastcall MapOpcode(unsigned long);

// One walk of the handler chain: the next function to look at, or 0.
static __forceinline tagFUNC *PogoNextFunc(tagFUNC *f, tagFUNC *func, HandlerList **entry)
{
    HandlerList *e = *entry;
    do {
        if (func == f)
            func = 0;
        else
            e = e->next;
        if (tls_123f4 || !e)
            break;
        int kind = e->handler->kind;
        if (kind == 7 || kind == 8 || kind == 6 || kind == 5)
            break;
    } while (1);
    *entry = e;
    return e && !tls_123f4 ? e->handler->func : 0;
}

// @ 0x10103750 open 94% regalloc: in the first pass the original keeps count in edi and reads tls_123f4 from memory for each test, ours loads it once; block order
void __fastcall PogoMdLEAFixup(tagFUNC *f)
{
    tagFUNC *saved = tls_dccc;
    HandlerList *entry = f->handlers;
    tagFUNC *func = f;
    int count = 0;

    do {
        tls_dccc = func;
        ++count;
        for (Tuple *t = func->field_8->body->first; t; t = t->next) {
            if (t->kind == 0x16) {
                if (t->opcode == 0x59f)
                    ++count;
            } else if (t->kind == 0x1a) {
                t->rangeNumber = (unsigned short)count;
                break;
            }
        }
        func = PogoNextFunc(f, func, &entry);
    } while (func);

    tls_dccc = saved;
    entry = f->handlers;
    func = f;
    count = 0;
    do {
        tls_dccc = func;
        ++count;
        for (Tuple *t = func->field_8->body->first; t; t = t->next) {
            if (t->kind == 0x16) {
                if (t->opcode == 0x59f)
                    ++count;
            } else if (t->opcode == 0x114) {
                Tuple *src = t->src;
                if (src->kind == 4) {
                    tagSYM *sym = src->sym;
                    if (sym->kind == 3) {
                        Tuple *label = sym->label.target;
                        if (label->block && (unsigned short)label->field_24 != count)
                            src->opcode = MapOpcode(0x506);
                    }
                }
            }
        }
        func = PogoNextFunc(f, func, &entry);
    } while (func);
    tls_dccc = saved;
}
