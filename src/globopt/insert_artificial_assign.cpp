// build: ltcg
// globdf.obj: GdfInsertArtificialAssign. The layouts are the field offsets read off the disassembly of c2.dll 17.00.61030.

#define TUPLETYPE_COPY __forceinline    // the copy is in line in rarely run code too
#include "block.h"
#include "fesymbol.h"
#include "func.h"
#include "accessors.h"
#include "context.h"
#include "symbol.h"
#include <stddef.h>
CHECKED_READ(field_28)
CHECKED_READ(definition)
CHECKED_READ(dst)
CHECKED_READ(field_0)
CHECKED_READ(kind)
CHECKED_READ(label)
CHECKED_READ(line)
CHECKED_READ(next)
CHECKED_READ(opcode)
CHECKED_READ(outgoing_bv)
CHECKED_READ(prev)
CHECKED_READ(src)
CHECKED_READ(sym)
CHECKED_READ(type)
CHECKED_READ(value)

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct tagBV {
    void *field_0;                 // 0x00
    int field_4;                   // 0x04
};

// Tuple kinds (KIND_BLOCK and KIND_LABEL come from tuple.h).
enum { KIND_CONST = 7, KIND_BRANCH = 0x11 };
enum { OP_ASSIGN = 0x510, OP_ADD = 0x52c, OP_SUB = 0x52d, OP_COMPARE = 0x53d, OP_SWITCH = 0x550, OP_CONDSET = 0x552 };
enum { MASK_SYMBOLS = 6, MASK_REFERENCES = 0x18, MASK_CONSTANTS = 0x180 };    // sets of kinds, as 1 << kind

enum tagMEMPOOL { MEMPOOL_ZERO = 0 };

// The label's or the block's record; +8 is its bit vector.
struct SymAux {
    char pad_0[8];
    tagBV *field_8;                // 0x08
};

tagSYM *__fastcall HshEnterAssign(Tuple *t, unsigned char kind);

// An operand of kind 1 or 2 has a symbol.
static __forceinline int IsSymRef(Tuple *t)
{
    int mask = 1 << t->kind;
    mask &= MASK_SYMBOLS;
    return mask;
}

static __forceinline int KindMask(Tuple *t, int bits)
{
    int mask = 1 << t->kind;
    mask &= bits;
    return mask;
}

// The same tests with the kind read through the checked accessor.
static __forceinline int IsSymRefAgain(Tuple *t)
{
    int mask = 1 << Read_kind(t);
    mask &= MASK_SYMBOLS;
    return mask;
}

static __forceinline int LoadedKindMask(Tuple *t, int bits)
{
    int mask = 1 << Read_kind(t);
    mask &= bits;
    return mask;
}

// The original loads the kind into a register before it compares it.
static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    _ReadWriteBarrier();
    return kind;
}

// The same without the barrier: c2 may take a pointer that it has already loaded.
static __forceinline unsigned char LeafKind(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

static __forceinline __int64 ValueOf(Tuple *t)
{
    __assume(t != 0);
    __int64 value = t->value;
    return value;
}

static __forceinline int LabelFlag(tagSYMBOL *label)
{
    int flag = label->field_47;
    flag &= 1;
    return flag;
}

// The kind of the leaf behind this one is loaded for the test alone: the leaf is read again when it is taken.
static __forceinline int ReloadedKindMask(Tuple *t, int bits)
{
    int mask = 1 << KindOf(t);
    mask &= bits;
    return mask;
}

// The callee's body stands here because the link learns from it which registers the call leaves alone.
__declspec(noinline) Tuple *__fastcall Tuple::FindPrev(Tuple *t, unsigned char kind)
{
    t = t->prev;
    while (t && t->kind != kind)
        t = t->prev;
    return t;
}

// A second caller with another kind, so that the link does not put the one constant into the callee.
Tuple *__fastcall FindPrevOfKind(Tuple *t, unsigned char kind)
{
    return Tuple::FindPrev(t->next, kind);
}

// Later messages name the line of the instruction that comes after the new assignment.
static __forceinline void SetCurrentLine(tagFUNC *func, Tuple *next)
{
    if (!next)
        return;
    // Through addresses counted from the structure's start: as plain members c2 orders the loads differently.
    *(int *)((char *)&tlsContext + offsetof(CContext, line)) = Read_line(next);
    if (Read_line(next))
        *(int *)((char *)&tlsContext + offsetof(CContext, sourceLine)) = Read_line(next) + func->firstLine;
}

static __forceinline void EnterAssign(Tuple *assign)
{
    ((unsigned char *)assign)[0x25] = 1;
    HshEnterAssign(assign, 1);
}

// Where a comparison or a switch proves that a symbol has a constant value, enters the assignment `symbol = constant`,
// so that copy propagation can use it. The first arm corrects the constant for what is added to or subtracted from the
// symbol between the comparison and the branch.
// symLeaf and memLeaf are the same two variables in the first and the last arm.
// @ 0x100601e0 forced 0,1,2,3,4,5,6,7,11,12,8,74,35,36,37,38,39,40,41,42,43,10,31,32,33,44,45,46,49,50,51,52,53,54,55,56,57,58,85,9,34,59,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,60,61,62,63,64,65,66,67,68,69,70,71,72,73,77,78,79,80,81,82,83,84,88,89,90,96,86,87,92,93,94,95,97,98,99,48,91,105,106/107,108,75,76,109,110,111,100,101,102,103,104,47; lines docs/forced/100601e0.txt
void __fastcall GdfInsertArtificialAssign(tagFUNC *func, Tuple *t, tagBLOCK *block)
{
    Tuple *symLeaf;
    Tuple *memLeaf;
    Tuple *value = 0;
    if (!block->outgoing_bv)
        return;

    switch (t->opcode) {
    case OP_COMPARE: {
        // if (x == c): x is c in the block that the equal side enters
        Tuple *s = Read_src(t);
        if (IsSymRef(s) && Read_definition(s->sym))
            return;
        s = Read_next(s);
        if (IsSymRef(s) && s->sym->definition)
            return;
        Tuple *use;
        use = Tuple::FindUseSym(t, Read_sym(t->dst), &use);
        if (!use)
            return;
        if (use->kind != KIND_BRANCH)
            return;
        unsigned char cc = use->condition & 0x1f;
        if (cc != 1 && cc != 2)
            return;
        memLeaf = t->src;
        if (!KindMask(memLeaf, MASK_CONSTANTS)) {
            symLeaf = memLeaf;
            memLeaf = memLeaf->next;
        } else {
            if (ReloadedKindMask(Read_next(memLeaf), MASK_CONSTANTS))
                return;
            symLeaf = Read_next(memLeaf);
        }
        if (memLeaf->kind != KIND_CONST)
            return;
        if (!IsSymRefAgain(symLeaf))
            return;
        if (IsSymRef(symLeaf) && Read_definition(symLeaf->sym))
            return;
        Tuple *id;
        SymAux *aux;
        if (cc == 1) {
            id = Read_label(Read_sym(use->src));
            aux = (SymAux *)Read_field_28(id);
            if (!aux)
                aux = (SymAux *)Tuple::FindPrev(id, KIND_BLOCK)->field_28;
        } else {
            aux = (SymAux *)block->next;
            id = block->next->marker;
            if (Read_kind(Read_next(id)) == KIND_LABEL)
                id = id->next;
        }
        tagBV *bv = aux->field_8;
        if (!bv)
            return;
        if (bv->field_4)
            return;
        Tuple *n = id->next;
        if (Read_kind(n) == KIND_LABEL && LabelFlag(Read_label(n)))
            return;
        if (!Read_field_0(Read_outgoing_bv(block)))
            return;
        __int64 off = memLeaf->value;
        for (Tuple *def = use; (def = Read_prev(def)) != t; ) {
            switch (Read_opcode(def)) {
            case OP_ASSIGN:
                if (Tuple::CmpLeafs(symLeaf, def->dst))
                    return;
                value = Read_src(def);
                break;
            case OP_ADD: {
                if (!value)
                    return;
                if (Tuple::CmpLeafs(value, Read_dst(def)))
                    return;
                if (Tuple::CmpLeafs(symLeaf, def->src))
                    return;
                Tuple *o = Read_src(def);
                if (KindOf(o->next) != KIND_CONST)
                    return;
                off += Read_value(o->next);
                break;
            }
            case OP_SUB: {
                if (!value)
                    return;
                if (Tuple::CmpLeafs(value, def->dst))
                    return;
                if (Tuple::CmpLeafs(symLeaf, def->src))
                    return;
                Tuple *o = def->src;
                if (KindOf(Read_next(o)) != KIND_CONST)
                    return;
                off -= Read_next(o)->value;
                break;
            }
            default:
                return;
            }
        }
        if (off != memLeaf->value) {
            memLeaf = Tuple::Copy(memLeaf, MEMPOOL_ZERO);
            memLeaf->value = Tuple::FixIval(off, Read_type(memLeaf));
        }
        SetCurrentLine(func, Tuple::FindNextInstr(id));
        EnterAssign(Tuple::MakeUnary(OP_ASSIGN, Read_type(t), symLeaf, memLeaf, Tuple::InsertAfter, id));
        break;
    }
    case OP_SWITCH: {
        // switch (x): x is the case value where a case of a single value begins
        Tuple *leaf = Read_src(t);
        if (IsSymRefAgain(leaf) && Read_sym(leaf)->storage == 3) {
            Tuple *prev = t->prev;
            if (Read_opcode(prev) == OP_ASSIGN && !Tuple::CmpLeafs(prev->dst, leaf))
                leaf = Read_src(prev);
        }
        if (IsSymRef(leaf) && Read_sym(leaf)->definition)
            return;
        if (leaf->kind == KIND_CONST)
            return;
        if (LoadedKindMask(leaf, MASK_REFERENCES))
            return;
        TupleType type = leaf->type;
        for (Tuple *u = (Tuple *)t->field_40; u; u = Read_next(u)) {
            if (u->type.bits != u->field_14)
                continue;
            Tuple *where = u->prev;
            tagBV *bv = ((SymAux *)where->field_28)->field_8;
            if (!bv)
                continue;
            if (bv->field_4)
                continue;
            if (Read_next(where->src))
                continue;
            SetCurrentLine(func, Tuple::FindNextInstr(where));
            Tuple *c = Tuple::MakeIntConst(type, Tuple::FixIval((int)u->type.bits, type));
            EnterAssign(Tuple::MakeUnary(OP_ASSIGN, type, leaf, c, Tuple::InsertAfter, where));
        }
        break;
    }
    default: {
        // t uses the result of x == c as a value (nonzero or 0): x is c after t
        Tuple *prev = t->prev;
        if (!IsSymRefAgain(t->src))
            return;
        if (!prev)
            return;
        if (prev->opcode != OP_CONDSET)
            return;
        Tuple *cmp = Read_prev(prev);
        if (!cmp)
            return;
        if (Read_opcode(cmp) != OP_COMPARE)
            return;
        if (Tuple::CmpLeafs(Read_src(t), Read_dst(prev)))
            return;
        if (Tuple::CmpLeafs(prev->src, cmp->dst))
            return;
        if (prev->field_3cB != 1)
            return;
        Tuple *s1 = Read_src(prev);
        if (LeafKind(Read_next(s1)) != KIND_CONST)
            return;
        Tuple *m = Read_next(s1);
        if (LeafKind(Read_next(m)) != KIND_CONST)
            return;
        if (ValueOf(Read_next(s1)) == 0)
            return;
        if (ValueOf(Read_next(m)) != 0)
            return;
        symLeaf = cmp->src;
        if (symLeaf->kind == KIND_CONST && KindOf(Read_next(symLeaf)) == KIND_CONST)
            return;
        if (symLeaf->kind == KIND_CONST) {
            memLeaf = symLeaf;
            symLeaf = symLeaf->next;
        } else {
            memLeaf = symLeaf->next;
        }
        if (!IsSymRefAgain(symLeaf))
            return;
        if (IsSymRef(symLeaf) && symLeaf->sym->definition)
            return;
        if (!t->next)
            return;
        SetCurrentLine(func, Tuple::FindNextInstr(t));
        EnterAssign(Tuple::MakeUnary(OP_ASSIGN, cmp->type, symLeaf, memLeaf, Tuple::InsertAfter, t));
        break;
    }
    }
}
