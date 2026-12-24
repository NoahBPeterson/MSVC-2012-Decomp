// Three functions of the metadata/flow side of the compiler, from oograph.obj, warn.obj and sym.obj.
// build: ltcg /GS
#include "tuple.h"
#include "flowblocks.h"

// ---- oograph.obj -----------------------------------------------------------------------------------------

struct tagOONODE;
struct tagGRAPH;
struct tagOOHASH;
class NoValidation;
template <class T, class Policy> class AccessControlled { public: T value; };

// A loaded assembly: the list is threaded through `next` and `token` is reset before the type graph is built.
struct tagASSEMBLYLIST {
    char field_0[0xc];
    unsigned token;                 // +0x0c
    char field_10[0x38];
    tagASSEMBLYLIST *next;          // +0x48
};
extern AccessControlled<tagASSEMBLYLIST *, NoValidation> AssemblyList;

// The metadata interface of the scope at tagMOD+0x2f4. Its methods are __stdcall and take the
// interface as their first argument.
struct MetaIntf;
struct MetaIntfVtbl {
    char field_0[0xc];
    int (__stdcall *method_c)(MetaIntf *self, unsigned x);                                        // +0x0c
    char field_10[8];
    int (__stdcall *method_18)(MetaIntf *self, unsigned *x, void *buf, unsigned size, unsigned *count);  // +0x18
    int (__stdcall *method_1c)(MetaIntf *self);                                                   // +0x1c
    int (__stdcall *method_20)(MetaIntf *self, unsigned *x, void *buf, unsigned size, unsigned *count);  // +0x20
    char field_24[0xa4];
    int (__stdcall *method_c8)(MetaIntf *self, unsigned *x, void *buf, unsigned size, unsigned *count);  // +0xc8
};
struct MetaIntf {
    MetaIntfVtbl *vtbl;             // +0x00
};
struct tagCILMETASCOPE {
    char field_0[0x18];
    MetaIntf *intf;                 // +0x18
};
struct tagMOD {
    char field_0[0x2f4];
    tagCILMETASCOPE scope;          // +0x2f4
    char field_310[0x18];
    tagOOHASH *typeHash;            // +0x328
};

struct tagGRAPH {
    char field_0[0x34];
    void *root;                     // +0x34
};
struct tagOOHASH {
    tagOONODE *buckets[1000];
    tagGRAPH *graph;                // +0xfa0
};

tagOOHASH *__fastcall sub_1013dae0();
// The linked ooCreateGraph (0x1013dae0) reads nothing of its argument: defining it here keeps the call
// and lets the link drop the argument, as it did in the original.
__declspec(noinline) tagOOHASH *__fastcall ooCreateGraph(int)
{
    return sub_1013dae0();
}
void __fastcall sub_1013c750(tagOOHASH *graph, tagCILMETASCOPE *scope, unsigned token);
void __fastcall sub_1013d940(tagGRAPH *graph);
void __fastcall sub_1013d8d0(void *node, int a, int b);
void __fastcall assert(const unsigned short *text, int line);
extern const unsigned short g_1003abb0[];

// Builds the inheritance graph of a module: for every type the metadata interface enumerates, the
// type and its base types become nodes of the graph.
// @ 0x1013c550 forced 0,1,2,3,4,5,9,10,11,12,7,8,13,15,16,19,20,21,22,17,18,23,25,32,33,35,27,28,29,30,31,34,14,24/26,6; frame align pad
void __fastcall ooBuildInheritanceGraph(tagMOD *mod)
{
    unsigned x = 0;
    unsigned count;
    unsigned buf[20];
    tagCILMETASCOPE *scope = &mod->scope;
    MetaIntf *intf = scope->intf;
    for (tagASSEMBLYLIST *entry = AssemblyList.value; entry; entry = entry->next)
        entry->token = 0;
    tagOOHASH *graph = ooCreateGraph(0);
    mod->typeHash = graph;
    sub_1013c750(graph, scope, 0x2000000);
    sub_1013c750(graph, scope, 0x2000001);
    x = 0;
    if (intf->vtbl->method_20(intf, &x, buf, sizeof(buf) / sizeof(buf[0]), &count) < 0) {
        assert(g_1003abb0, 0x69);
        __assume(0);
        }
    while (count) {
        for (int i = 0; i < count; i++)
            sub_1013c750(graph, scope, buf[i]);
        if (intf->vtbl->method_20(intf, &x, buf, sizeof(buf) / sizeof(buf[0]), &count) < 0) {
            assert(g_1003abb0, 0x6f);
            __assume(0);
            }
    }
    intf->vtbl->method_c(intf, x);
    x = 0;
    if (intf->vtbl->method_18(intf, &x, buf, sizeof(buf) / sizeof(buf[0]), &count) < 0) {
        assert(g_1003abb0, 0x76);
        __assume(0);
        }
    while (count) {
        for (int i = 0; i < count; i++)
            sub_1013c750(graph, scope, buf[i]);
        if (intf->vtbl->method_18(intf, &x, buf, sizeof(buf) / sizeof(buf[0]), &count) < 0) {
            assert(g_1003abb0, 0x7c);
            __assume(0);
            }
    }
    intf->vtbl->method_c(intf, x);
    x = 0;
    if (intf->vtbl->method_c8(intf, &x, buf, sizeof(buf) / sizeof(buf[0]), &count) < 0) {
        assert(g_1003abb0, 0x83);
        __assume(0);
        }
    while (count) {
        for (int i = 0; i < count; i++)
            sub_1013c750(graph, scope, buf[i]);
        if (intf->vtbl->method_c8(intf, &x, buf, sizeof(buf) / sizeof(buf[0]), &count) < 0) {
            assert(g_1003abb0, 0x89);
            __assume(0);
            }
    }
    intf->vtbl->method_c(intf, x);
    sub_1013d940(graph->graph);
    sub_1013d8d0(graph->graph->root, 0, 0);
}

// ---- sym.obj ---------------------------------------------------------------------------------------------

// The symbol of the table, as the comparison in sym.obj reads it: the offset counts from `root`, and the
// symbol's segment descriptor is root->symbol.
struct tagSYMBOL {
    char field_0[0x18];
    long offset;                    // +0x18
    char field_1c[0xc];
    long field_28;                  // +0x28
    long field_2c;                  // +0x2c
};

struct tagSYM {
    TupleType type;                 // +0x00
    tagSYMBOL *symbol;              // +0x04
    unsigned char storage;          // +0x08: the storage class
    unsigned char flags_9;          // +0x09
    char field_a[2];
    tagSYM *root;                   // +0x0c: what the offset counts from
    char field_10[0x10];
    unsigned long field_20;         // +0x20
    long size;                      // +0x24
    long offset;                    // +0x28
    union { long field_2c; Tuple *leaf; };   // +0x2c: an offset, or a leaf for the 0xd storage class
};

// tagFUNC's bytes 0x54 and 0x55: a base offset of the code and of the data.
struct tagSYMFUNC {
    char field_0[0x54];
    signed char field_54;           // +0x54
    signed char field_55;           // +0x55
    char field_56[2];
};
// The thread's state. The link of this file gives the variable the offset 0xa0, so the struct starts there and the
// padding puts the member where the original has it.
struct ThreadState {
    char field_a0[0xdccc - 0xa0];
    tagSYMFUNC *field_dccc;         // +0xdccc
};
extern __declspec(thread) ThreadState tls_a0;

// Small accessors that check their pointer (an __assume in the release build).
static __forceinline long OffsetOf(tagSYMBOL *s) { __assume(s != 0); return s->offset; }
static __forceinline unsigned long OffsetFromRoot(tagSYM *s)
{
    if (s->storage == 4 || s->storage == 5)
        return s->offset + OffsetOf(s->root->symbol);
    return s->offset + s->root->field_2c;
}
static __forceinline int HasStorage6(tagSYM *s) { int is = s->storage == 6; __assume(s != 0); return is; }

// @ 0x100a28c0 forced 0,54,1,61,2,4,6,9,10,11,12,13,14,18,20,23,29,32,55,56,53,60,57,59,5,58,3,15,16,17,30,31,33,37,38,41,42,45,46,48,49,51,52,34,35,36,43,44,50,39,40,47,19,21/7,8,28,22,24,25,26,27
int __fastcall SymCmpSym(tagSYM *a, tagSYM *b)
{
    if (a == b)
        return 0;
    if (!a)
        return -1;
    if (!b)
        return 1;
    if (a->storage == 0xd) {
        if (b->storage != 0xd)
            return -1;
        return Tuple::CmpLeafs(a->leaf, b->leaf);
    }
    if (b->storage == 0xd)
        return 1;
    if (a->storage == 3 || a->storage == 1) {
        if (b->storage != 3 && b->storage != 1)
            return -1;
        return a->field_20 >= b->field_20 ? 1 : -1;
    }
    if (b->storage == 3 || b->storage == 1)
        return 1;
    if (a->size != b->size)
        return a->size >= b->size ? 1 : -1;
    if (!a->type.IsCompatibleWith(b->type))
        return a->type.bits >= b->type.bits ? 1 : -1;
    int regA = HasStorage6(a);
    if (regA != (b->storage == 6))
        return a->storage == 6 ? -1 : 1;
    if (a->storage == 6) {
        if (!a->offset || !b->offset)
            return a->offset ? 1 : -1;
        if (a->offset == b->offset)
            return 0;
        return a->offset >= b->offset ? 1 : -1;
    }
    if ((a->storage == 4 || a->storage == 5 || a->storage == 3) && (a->root->flags_9 & 0x20) &&
        (b->storage == 4 || b->storage == 5 || b->storage == 3 || b->storage == 6) && (b->root->flags_9 & 0x20)) {
        unsigned long ao, bo;
        ao = OffsetFromRoot(a);
        bo = OffsetFromRoot(b);
        tagSYMFUNC *func = tls_a0.field_dccc;
        ao += a->storage == 5 ? func->field_55 : func->field_54;
        bo += b->storage == 5 ? func->field_55 : func->field_54;
        if (ao == bo)
            return 0;
        return ao >= bo ? 1 : -1;
    }
    if (a->offset != b->offset)
        return a->offset >= b->offset ? 1 : -1;
    if (a->root->symbol->field_28 != b->root->symbol->field_28)
        return (unsigned long)a->root->symbol->field_28 >= (unsigned long)b->root->symbol->field_28 ? 1 : -1;
    return 0;
}

void Tuple::InsertBefore(Tuple *where, Tuple *t)
{
    t->prev = where->prev;
    where->prev = t;
    t->next = where;
    t->prev->next = t;
}

void Tuple::InsertAfter(Tuple *where, Tuple *t)
{
    t->next = where->next;
    where->next = t;
    t->prev = where;
    t->next->prev = t;
}

// Put the matching pragma pair around a warning-related tuple: a 0x5a4 before a 0x5a3 after while one
// 0x5a3 is open, a 0x5a8/0x5a7 pair while one 0x5a7 is open, and a 0x5ae pair while one 0x5ae with a
// non-zero field_28 is open.
// @ 0x100977a0 open 51% inline: the original inlines MakePragma and InsertBefore/InsertAfter at the first pragma pair (and the counters then live in memory), it lowers the switch to a jump table, and the profile moves the 0x5ae case to a cold piece
void __fastcall WrnInsertWarnPragmas(tagFUNC *func)
{
    Tuple *end = func->graph->last->last;
    int warnDepth = 0, otherDepth = 0, last = 0;
    Tuple *next;
    for (Tuple *t = func->graph->first->marker->next; t != end; t = next) {
        next = t->next;
        switch (t->opcode) {
        case 0x5a3:
            ++warnDepth;
            break;
        case 0x5a4:
            warnDepth = 0;
            break;
        case 0x5a7:
            ++otherDepth;
            break;
        case 0x5a8:
            otherDepth = 0;
            break;
        case 0x5ae:
            if (t->field_28)
                ++last;
            else
                last = 0;
            break;
        default:
            if (!((1u << t->kind) & 0xa0000) && t->kind != 0x1a)
                break;
            if (warnDepth == 1) {
                Tuple::InsertBefore(t, Tuple::MakePragma(0x5a4));
                Tuple::InsertAfter(t, Tuple::MakePragma(0x5a3));
            } else if (otherDepth == 1) {
                Tuple::InsertBefore(t, Tuple::MakePragma(0x5a8));
                Tuple::InsertAfter(t, Tuple::MakePragma(0x5a7));
            } else if (last == 1) {
                Tuple *p = Tuple::MakePragma(0x5ae);
                p->field_28 = 0;
                Tuple::InsertBefore(t, p);
                p = Tuple::MakePragma(0x5ae);
                p->field_28 = 1;
                Tuple::InsertAfter(t, p);
            }
        }
    }
}
