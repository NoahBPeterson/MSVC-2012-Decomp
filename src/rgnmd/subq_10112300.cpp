// @ 0x10112300 forced 0,1,3,16,5,6,7,10,11,12,20,29,21,28,19,13,17,4,22,8,9,18/14,15,23,30,31,34,32,33,24,25,26,2,27; counts entry=1000000 fill; speed off; reg region ebx; reg f edi; frame align pad
#define TUPLETYPE_COPY __forceinline    // the copy is in line in rarely run code too
#include "func.h"
#include "block.h"
#include "context.h"
#include "tuple.h"
#include "symbol.h"

struct tagSYMBOL;
struct tagREGION;
struct tagREGIONLIST { tagREGION *region; tagREGIONLIST *next; };
struct tagREGION {
    int id;                        // 0x00
    int kind;                      // 0x04
    char field_8[4];
    tagREGIONLIST *children;       // 0x0c
    char field_10[0x14];
    int field_24;                  // 0x24
    int filterLabel;               // 0x28
    char field_2c[8];
    int field_34;                  // 0x34
    int field_38;                  // 0x38
    char field_3c[0xc];
    tagFUNC *funclet;              // 0x48
};
void __fastcall MdmSetFramePointerRegs(tagFUNC *);
void __fastcall MdmCalculateFrameInfo(tagFUNC *);
void __fastcall MdmInsertEntryExit(tagFUNC *);
void __fastcall RgnMdCleanFunclets(tagFUNC *);
void __fastcall LoFinalRunAtEnd(tagFUNC *);
tagSYMBOL *__fastcall newlabel();

extern TupleType g_103fa848;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;

// Tuple 0x13b after `where`: a physical register gets the address at an offset from register 5 (ebp).
static __forceinline void RgnMdRestoreRegister(unsigned long reg, long offset, Tuple *where)
{
    Tuple *t = Tuple::MakeUnary(0x13b, g_103fa848,
        Tuple::MakeIndir(0x4fe, g_103fa848, 0, offset, Tuple::MakePhysReg(5, g_103fa848), 0, 1, 0xff),
        Tuple::MakePhysReg(reg, g_103fa848), Tuple::InsertAfter, where);
    t->dst->operandFlags |= 0x100;
    Tuple::Volatilize(t, 0);
}

// The 0x54a tuple that ends a filter gives the region its label; it goes, and a branch to the end takes its place
// when instructions follow it.
static __forceinline void RgnMdEndFilter(tagREGION *region, tagFUNC *funclet)
{
    Tuple *last = 0;
    region->filterLabel = 0;
    Tuple *start = funclet->graph->first->first;
    Tuple *prev;
    for (Tuple *t = funclet->graph->last->end->prev; t != start; t = prev) {
        prev = t->prev;
        if (t->opcode == 0x54a) {
            region->filterLabel = t->src->sym->label_int;
            if (last) {
                Tuple *label = Tuple::MakeLabel(newlabel());
                Tuple::InsertAfter(last, label);
                Tuple::MakeBranch(0x103, 0, label, 0, 0, Tuple::InsertAfter, t);
            }
            Tuple::Unlink(t);
            break;
        }
        if (!last && (t->flags & 1))
            last = t;
    }
}

static __forceinline bool HasStates(tagREGION *region, tagFUNC *funclet, unsigned flags)
{
    if (flags & 0x800000)
        return region->field_34 != region->field_38;
    for (Tuple *t = funclet->graph->first->first; t; t = t->next) {
        if ((t->flags & 1) && t->field_2c)
            return true;
    }
    return false;
}

// Finishes a new funclet: its pragmas, entry and exit, the registers it restores, and the flags it takes from its
// region.
void __fastcall RgnMdPrepFunclet(tagREGION *region, tagFUNC *)
{
    tagFUNC *f = region->funclet;
    tlsContext.line = 0;
    Tuple *pragma = Tuple::MakePragma(0x595);
    Tuple::InsertAfter(f->graph->first->first, pragma);
    pragma = Tuple::MakePragma(0x597);
    Tuple::InsertBefore(f->graph->last->end, pragma);
    Tuple *entry = Tuple::MakeEntry(f);
    Tuple::InsertAfter(f->graph->first->first, entry);
    Tuple *exit = Tuple::MakeExit(f);
    Tuple::InsertBefore(f->graph->last->end, exit);
    f->blocks_28 = tlsContext.func->blocks_28;
    f->localsOffset = tlsContext.func->localsOffset;
    f->flags_5c ^= (tlsContext.func->flags_5c ^ f->flags_5c) & 1;
    MdmSetFramePointerRegs(f);
    MdmCalculateFrameInfo(f);
    if (region->kind == 5)
        RgnMdEndFilter(region, f);
    if (tlsContext.tls_116b8 || region->kind == 8) {
        RgnMdRestoreRegister(3, 0x10, entry);
        if (tlsContext.tls_116b8)
            RgnMdRestoreRegister(2, 8, entry);
    }
    MdmInsertEntryExit(f);
    RgnMdCleanFunclets(f);
    if (!NoCodeGenPass.value)
        LoFinalRunAtEnd(f);
    if (region->children) {
        if (region->children->region->field_24 == 2)
            f->flags |= 0x800000;
        else
            f->flags |= 0x4000000;
    }
    if (HasStates(region, f, f->flags))
        f->flags |= 0x1200000;
}
