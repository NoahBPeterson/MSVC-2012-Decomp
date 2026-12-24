// Float (base type 5) detection over the expression tree.
#include "fleet/tuple_s084.h"
#include "accessors.h"
CHECKED_READ(line)

bool __fastcall SduHasFloat(Tuple *);

// A tuple's field_24 points at a node holding the real tuple at 0x18.  The
// volatile keeps the null check as a compare against memory rather than a
// load into the argument register (the original's code shape).
struct SpecInfo {
    char field_0[0x18];
    Tuple * volatile tuple;             // 0x18
};

// @ 0x101e4620 exact
bool __fastcall SduHasFloat(Tuple *t)
{
    if ((t->type.bits & 0x1f000) == 0x5000)
        return true;
    for (Tuple *s = t->src; s; s = s->next) {
        if ((s->type.bits & 0x1f000) == 0x5000)
            return true;
        if ((1 << s->kind) & 6) {
            SpecInfo *info = (SpecInfo *)s->field_24;
            if (info->tuple && SduHasFloat(info->tuple))
                return true;
        }
    }
    return false;
}

// Only the fields used here.
struct FuncBody { char field_0[0x1c]; Tuple *first; };     // 0x1c: the first tuple
struct FuncEntry { FuncBody *body; };
struct tagFUNC {
    char field_0[8];
    FuncEntry *entry;                   // 0x8
    char field_c[0x3c];
    int lineBase;                       // 0x48: added to a tuple's line for the absolute line
};

Tuple *__fastcall SduMoveExpr(Tuple *instr);
// The thread's state: the line being processed.
struct ThreadState {
    char pad_0[0xdcb0];
    int absLine;                        // 0xdcb0: the absolute line
    char pad_dcb4[8];
    int line;                           // 0xdcbc: the line of the tuple being processed
};
extern __declspec(thread) ThreadState tls_0;

// The mask in a local, returned by value, keeps the full-width `and` of the original.
static __forceinline int KindMask(unsigned char kind)
{
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}
// An operand that is defined by an expression tree (a SpecInfo with a tuple).
#define IS_TREE_LEAF(s) (KindMask((s)->kind) && ((SpecInfo *)(s)->field_24)->tuple)

// @ 0x101e4860 open 96% regalloc: src is in ebx and info in eax in the original; with reg _info$1 eax; reg _src$1 ebx forced only the two stores of inTree differ: the original sets eax to 0 or 1 and shares one mov [ebp-8], eax, this build stores the constants. A volatile inTree stored once from a local gives that store, but then func is reloaded once at the end of the loop, not in three blocks. Forcing, spilling or reordering inTree, a profile and a flag setter do not give it
void __fastcall SduUnnestTrees(tagFUNC *func)
{
    int depth = 0;
    int inTree = 0;
    for (Tuple *t = func->entry->body->first; t; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR) {
            tls_0.line = Read_line(t);
            if (Read_line(t))
                tls_0.absLine = Read_line(t) + func->lineBase;
            for (Tuple *s = t->src; s; s = s->next) {
                if (IS_TREE_LEAF(s))
                    --depth;
            }
            int defines = 0;
            for (Tuple *s = t->dst; s; s = s->next) {
                if (IS_TREE_LEAF(s)) {
                    ++depth;
                    defines = 1;
                }
            }
            if (!defines && t->opcode != 0x4f6) {
                if (inTree) {
                    if (t->kind == 0x11) {
                        // The second source: the value stored.
                        Tuple *src = t->src;
                        // volatile: the original tests the link in memory and then loads it.
                        if (*(Tuple *volatile *)&src->next) {
                            Tuple *value = src->next;
                            if (KindMask(value->kind)) {
                                SpecInfo *info = (SpecInfo *)value->field_24;
                                if (info->tuple)
                                    SduMoveExpr(info->tuple);
                            }
                        }
                    } else {
                        SduMoveExpr(t);
                    }
                    if (depth == 0)
                        inTree = 0;
                } else if (depth > 0) {
                    inTree = 1;
                }
            }
        }
    }
    tls_0.line = 0;
}
