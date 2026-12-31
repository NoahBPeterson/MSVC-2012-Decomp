// Batch 150: mulshift.obj, ptinl.obj and dbg.obj.
// The Tuple layout is the one in tuple.h; tagSYM is sym.h's, tagBLOCK/tagARC/tagGRAPH are the flow graph's.
#include "tuple.h"


struct tagSYM;
struct tagARC;
struct tagBLOCK;
struct tagGRAPH;
struct tagFUNC;


struct tagSYM {
    char field_0[8];                                // 0x00
    unsigned char field_8;                          // 0x08: 3 for a temporary symbol
    char field_9[3];                                // 0x09
    char field_c[0xc];                              // 0x0c
    Tuple *definition;                              // 0x18
};

tagSYM *__fastcall SymMakeTmpVar(TupleType type);

// Whether a tuple is a register or symbol operand; the mask in a local keeps the original's `and`.
static __forceinline int IsLeaf(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x10195df0 forced 0,1,2,3,4,5,6,7,8,10,11/9; frame align pad; cse L7#5 off
void __fastcall MsCreateRealCopy(Tuple **pp, Tuple **out, int unused)
{
    Tuple *t = *pp;
    Tuple *def = t->sym->definition;
    if (def->opcode_u32 == 0x510) {
        Tuple *src = def->src;
        if (IsLeaf(src) && src->sym->field_8 == 3 && src->sym->definition == 0 &&
            TupleType::EquivType((*pp)->type, src->type)) {
            *out = Tuple::MakeTmpUnary(0x510, t->type, src, Tuple::InsertAfter, def)->dst;
            return;
        }
    }
    Tuple *reg;
    if (t->type.CanEnreg())
        reg = Tuple::MakeReg(0x4fb, (*pp)->type, SymMakeTmpVar((*pp)->type), 0);
    else
        reg = Tuple::MakeTmpVar((*pp)->type);
    Tuple *u = Tuple::MakeUnary(0x510, (*pp)->type, reg, *pp, Tuple::InsertAfter, def);
    Tuple *tu = Tuple::MakeTmpUnary(0x510, reg->type, reg, Tuple::InsertAfter, u);
    // Without the promise that nothing else reads through it, c2 keeps this store ahead of the read of reg->type.
    Tuple **__restrict place = pp;
    *place = tu->dst;
    *out = Tuple::MakeTmpUnary(0x510, reg->type, reg, Tuple::InsertAfter, tu)->dst;
}

// The flow graph as partial inlining sees it.
struct tagGRAPH {
    tagBLOCK *first;                                // 0x00
    tagBLOCK *last;                                 // 0x04
};

struct tagFUNC {
    char field_0[8];                                // 0x00
    tagGRAPH *graph;                                // 0x08
};

struct tagARC {
    tagARC *nextOut;                                // 0x00
    tagARC *nextIn;                                 // 0x04
    tagBLOCK *source;                               // 0x08
    tagBLOCK *sink;                                 // 0x0c
};

struct tagBLOCK {
    tagBLOCK *next;                                // 0x00
    tagBLOCK *prev;                                // 0x04
    tagARC *incoming;                              // 0x08
    tagARC *outgoing;                              // 0x0c
    char field_10[8];                              // 0x10
    unsigned flags;                                // 0x18
    Tuple *first;                                  // 0x1c
    Tuple *last;                                   // 0x20
    char field_24[0x9c];                           // 0x24
    short field_c0;                                // 0xc0
};

int __fastcall PtInlThwartedTup(tagFUNC *fn, Tuple *t, int *out);
unsigned __fastcall PtInlEstInstrCount(Tuple *t);

// The setter list of a branch, a value of its own as in IsLeaf. Compared with 0 in place, the field shares the function's
// zero register, and c2 then loads that register one block too late on the ways out of the tuple loop.
static __forceinline int CondSetters(Tuple *t)
{
    int setters = t->field_3c;
    if (!setters)
        return 0;
    return setters;
}

// Walks the blocks this inlinee's tail can reach, counting instructions, and marks the
// blocks on the way; the answer is whether the walk ended at the graph's last block.
// @ 0x1017f600 forced 0,1,2,3,4,5,6,7,16,17,18,20,21,22,23,24,25,26,27,34,28,35,29,31,32,33,8,9,10,19,30/11,12,13,14,15; frame align pad
int __fastcall PtInlFindOneInlineeTail(tagFUNC *fn, tagBLOCK *blk, int *out)
{
    unsigned count = 0;
    int found = 0;
    tagBLOCK *b = blk;

    while (b) {
        if (b->field_c0 > 0 || (b->flags & 2))
            break;
        Tuple *t = b->first->next;
        while (t != b->last) {
            if (t->flags & 1) {
                if (PtInlThwartedTup(fn, t, out)) {
                    found = 1;
                    break;
                }
                int skip = 0;
                if (t->kind == 0xf) {
                    skip = 1;
                } else if (t->kind == 0x11) {
                    if (!CondSetters(t) && t->opcode_u32 != 0x54d) {
                        if (t->opcode_u32 <= 0x5bb || t->opcode_u32 >= 0x71d || t->opcode_u32 == 0x627 || t->opcode_u32 == 0x63f ||
                            t->opcode_u32 == 0x6ae || t->opcode_u32 == 0x6af)
                            skip = 1;
                    }
                }
                if (!skip) {
                    count += PtInlEstInstrCount(t);
                    if (count > 5) {
                        found = 1;
                        break;
                    }
                }
            }
            t = t->next;
        }
        if (!b->outgoing || b->outgoing->nextOut || found)
            break;
        b->flags |= 2;
        b = b->outgoing->sink;
    }

    tagGRAPH *graph = fn->graph;
    int isLast = b == graph->last;
    int wasFlagged = b->flags & 1;
    for (tagBLOCK *p = blk; p && (p->flags & 2); ) {
        if (isLast || wasFlagged)
            p->flags |= 1;
        p->flags &= ~2;
        if (!p->outgoing)
            break;
        p = p->outgoing->sink;
    }
    return isLast;
}

// dbg.obj: a numeric value as a CodeView numeric leaf, the shortest form it fits in.
class DebugInfoClasses {
public:
    class DebugSSymbols {
    private:
        int db_numeric(char *buf, __int64 value);
    };
};
