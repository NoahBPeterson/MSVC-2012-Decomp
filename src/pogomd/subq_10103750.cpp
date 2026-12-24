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
// The first pass reads the flag again at each test.
#define tls_123f4_again (*(volatile int *)(tls_0 + 0x123f4))

unsigned long __fastcall MapOpcode(unsigned long);

// One walk of the handler chain: the next function to look at, or 0.
static __forceinline tagFUNC *PogoNextFunc(tagFUNC *f, tagFUNC *func, HandlerList *&e)
{
    for (;;) {
        if (func == f)
            func = 0;
        else
            e = e->next;
        if (tls_123f4 || !e)
            break;
        int kind = e->handler->kind;
        if (kind == 7 || kind == 8 || kind == 6 || kind == 5)
            break;
    }
    if (e && !tls_123f4)
        return e->handler->func;
    return 0;
}

// The same, as the first pass has it.
static __forceinline tagFUNC *PogoNextFuncReread(tagFUNC *f, tagFUNC *func, HandlerList *&e)
{
    for (;;) {
        if (func == f)
            func = 0;
        else
            e = e->next;
        if (tls_123f4_again || !e)
            break;
        int kind = e->handler->kind;
        if (kind == 7 || kind == 8 || kind == 6 || kind == 5)
            break;
    }
    if (e && !tls_123f4_again)
        return e->handler->func;
    return 0;
}

// Number each function's 0x1a tuple with the count of labels before it.
static __forceinline void PogoNumberFuncs(tagFUNC *f)
{
    int count = 0;
    tagFUNC *saved = tls_dccc;
    HandlerList *entry = f->handlers;
    tagFUNC *func = f;
    do {
        tls_dccc = func;
        ++count;
        for (Tuple *t = func->field_8->body->first; t; t = t->next) {
            if (t->kind == 0x16 && t->opcode == 0x59f)
                ++count;
            if (t->kind == 0x1a)
                t->rangeNumber = (unsigned short)count;
        }
        func = PogoNextFuncReread(f, func, entry);
    } while (func);
    tls_dccc = saved;
}

// Turn the LEA of a label that belongs to another count into opcode 0x506.
static __forceinline void PogoFixLabels(tagFUNC *f)
{
    // volatile: this pass has a stack slot of its own for the value the first one has just put back.
    int count = 0;
    HandlerList *entry = f->handlers;
    tagFUNC *volatile saved = tls_dccc;
    tagFUNC *func = f;
    do {
        tls_dccc = func;
        ++count;
        for (Tuple *t = func->field_8->body->first; t; t = t->next) {
            if (t->kind == 0x16 && t->opcode == 0x59f)
                ++count;
            if (t->opcode == 0x114) {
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
        func = PogoNextFunc(f, func, entry);
    } while (func);
    tls_dccc = saved;
}

// @ 0x10103750 forced 0,1,8,2,5,7,3,4,6,9,10,12,13,14,15,19,20,21,23,24,25,26,29,36,37,38,39,41,42,43,44,48,49,50,52,53,27,28,30,31,32,33,34,35,16,17,18,45,46,47,11,22,40,51; reg s27 ecx; reg _sym$1 ecx; reg _count$1#1 ecx; reg _entry$1#1 edx; reg t489 dl; reg t492 ebx; reg _saved$1 eax; reg _f$1#2 edx
void __fastcall PogoMdLEAFixup(tagFUNC *f)
{
    PogoNumberFuncs(f);
    PogoFixLabels(f);
}
