// Prefetching through a pointer that a loop loads (lur.obj).
//
// For a load of [p] whose address p moves from one iteration to the next, the distance p moved is measured at run
// time: a variable outside the loop remembers the last p, and the prefetch goes to p + (p - last) * 4.
#include "tuple.h"
#include "context.h"

struct tagSYM;
struct tagBLOCK;


struct tagSYM {
    char field_0[0xb];
    unsigned char flags_b;                           // 0xb
    tagSYM *root;                                    // 0xc
    tagSYM *nextEquiv;                               // 0x10
    int field_14;
    Tuple *def;                                      // 0x18
};


enum { OP_ASSIGN = 0x510, OP_ADD = 0x52c, OP_SUB = 0x52d, OP_MUL = 0x52e };

struct tagBLOCK {
    char field_0[8];
    tagBLOCK *field_8;                               // 0x8
};

struct tagLOOP {
    char field_0[8];
    tagLOOP *outer;                                  // 0x8
    char field_c[4];
    tagBLOCK *preheader;                             // 0x10
    char field_14[0x38];
    unsigned char flags_4c;                          // 0x4c
};

void SymSetSyDef(tagSYM *sym, Tuple *def);
void SymPromoteTmpvar(tagSYM *sym, int);
Tuple *LurFindIvWidenInsertionPoint(tagBLOCK *block);
Tuple *LurInsertPrefetch(Tuple *address, Tuple *where, unsigned pas, int, int);

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// A symbol that overlaps no other keeps its definition in one place. (The barriers: the original reads leaf->sym again.)
static __forceinline void setDefinition(Tuple *leaf, Tuple *def)
{
    if (!leaf->sym->root->nextEquiv) {
        _ReadWriteBarrier();
        leaf->sym->def = def;
    } else {
        _ReadWriteBarrier();
        SymSetSyDef(leaf->sym, def);
    }
}

static __forceinline void setSourceLine(Tuple *t, unsigned line)
{
    __assume(line <= 0xffff);
    t->line = (unsigned short)line;
}

static __forceinline void setLink(Tuple *t, Tuple *def)
{
    __assume(t != 0);
    t->ud_link = def;
}

static __forceinline int isSymbol(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// The link knows that LurInsertPrefetch reads neither of its last two arguments.
// @ 0x101d28c0 forced conv ?LurInsertPrefetch@@YIPAVTuple@@PAV1@0IHH@Z dead=3,4
Tuple *LurInsertIndirPrefetch(tagLOOP *loop, Tuple *load, int, int)
{
    Tuple *indir = load->src;
    Tuple *pointer = indir->src;
    TupleType type = pointer->type;
    Tuple *pointerDef = pointer->ud_link;

    if (isSymbol(pointer)) {
        tagSYM *sym = pointer->sym;
        if (sym->def) {
            if (!sym->root->nextEquiv)
                sym->def = 0;
            else
                SymSetSyDef(sym, 0);
        }
    }

    // last = 0, in front of the outermost loop
    Tuple *last = Tuple::MakeTmpVar(type);
    SymPromoteTmpvar(last->sym, 1);
    tagLOOP *outermost = loop;
    while (outermost->outer)
        outermost = outermost->outer;
    tagBLOCK *block = outermost->preheader;
    if (outermost->flags_4c & 2)
        block = block->field_8->field_8;
    Tuple *init = Tuple::MakeUnary(OP_ASSIGN, type, last, Tuple::MakeIntConst(type, 0), Tuple::InsertAfter,
                                   LurFindIvWidenInsertionPoint(block));
    setSourceLine(init, 0);
    init->blk = loop->preheader;

    // moved = pointer - last
    Tuple *moved = Tuple::MakeTmpBinary(OP_SUB, type, pointer, last, Tuple::InsertAfter, load);
    setDefinition(moved->dst, 0);
    moved->dst->sym->flags_b |= 4;
    setSourceLine(moved, 0);
    moved->blk = load->blk;
    setLink(moved->src, pointerDef);
    moved->src->defFlags = 0;
    moved->src->set_ssa_DefNo(0);
    moved->dst->set_ssa_DefNo(++((int &)tlsContext.lastDefinition));
    moved->dst->defFlags = 2;
    setLink(moved->dst, moved);

    // ahead = moved * 4
    Tuple *ahead = Tuple::MakeTmpBinary(OP_MUL, type, moved->dst, Tuple::MakeIntConst(type, 4), Tuple::InsertAfter,
                                        moved);
    setSourceLine(ahead, 0);
    ahead->blk = load->blk;
    setLink(ahead->src, moved->dst);
    ahead->src->defFlags = 0;
    ahead->src->set_ssa_DefNo(0);
    ahead->dst->set_ssa_DefNo(++((int &)tlsContext.lastDefinition));
    ahead->dst->defFlags = 2;
    setLink(ahead->dst, ahead);

    // address = pointer + ahead
    Tuple *address = Tuple::MakeTmpBinary(OP_ADD, type, pointer, ahead->dst, Tuple::InsertAfter, ahead);
    setSourceLine(address, 0);
    address->blk = load->blk;
    setLink(address->src, pointerDef);
    address->src->defFlags = 0;
    address->src->set_ssa_DefNo(0);
    setLink(address->src->next, ahead->dst);
    address->src->next->defFlags = 0;
    address->src->next->set_ssa_DefNo(0);
    address->dst->set_ssa_DefNo(++((int &)tlsContext.lastDefinition));
    address->dst->defFlags = 2;
    setLink(address->dst, address);

    // prefetch [address]; last = pointer
    Tuple *prefetch = LurInsertPrefetch(address->dst, address, indir->pas, 0, 0);
    setSourceLine(prefetch, load->line);
    Tuple *save = Tuple::MakeUnary(OP_ASSIGN, type, last, pointer, Tuple::InsertAfter, prefetch);
    setSourceLine(save, 0);
    save->blk = load->blk;
    setLink(save->src, pointerDef);
    save->src->defFlags = 0;
    save->src->set_ssa_DefNo(0);
    return address;
}
