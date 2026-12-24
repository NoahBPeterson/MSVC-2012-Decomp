// build: ltcg /Ob1
// MscCxxIntrin (misc.obj): lowers the intrinsics 0x737..0x73b, the pointer conversions of C++ class hierarchies.
enum tagMEMPOOL { };
// tuple.h declares Tuple::Copy with an int; the public name has tagMEMPOOL there.
#define Copy(tuple, pool) Copy(Tuple *t, tagMEMPOOL memoryPool)
#include "tuple.h"
#undef Copy
#include "accessors.h"

struct tagSYM {
    TupleType type;
    tagSYMBOL *symbol;
    unsigned char storage;
    char field_9[3];
    tagSYM *base;                       // 0x0c: the first of the symbols that share storage
    tagSYM *nextEquiv;                  // 0x10
    int field_14;
    Tuple *definition;                  // 0x18
    char field_1c[8];
    int size;                           // 0x24
    int offset;                         // 0x28
};

struct ThreadState {
    char field_8[0x10734];
    int pogoInstrument;                 // 0x10734
};
// The thread's block, defined here so that this file's own link gives the state its real place, 8 bytes in.
struct ThreadBlock { char field_0[8]; ThreadState state; };
__declspec(thread) ThreadBlock tls_0;

enum {
    CXX_CAST_CHECKED = 0x737,           // a null pointer stays null
    CXX_CAST_CHECKED_SUB = 0x738,       // the same, and the adjustment is subtracted
    CXX_CAST_VBASE = 0x739,             // through the table of virtual bases
    CXX_CAST_MEMBER = 0x73a,            // with a second adjustment
    CXX_CAST_VBASE_MEMBER = 0x73b,
};
enum { OP_ASSIGN = 0x510, OP_ADD = 0x52c, OP_SUB = 0x52d };

Tuple *MscCxxGenAdjustHelper(Tuple *object, Tuple *dst, unsigned long op, int adjust, Tuple *where);
Tuple *MscCxxGenChkHelper(tagFUNC *func, Tuple *object, Tuple *dst, int, Tuple *where);
Tuple *MscCxxReplicateSrc(Tuple *t, Tuple *where);
Tuple *MscCxxGetSDMUSrc(Tuple *t, Tuple *where);
Tuple *MscCxxGenVirtBaseHelper(Tuple *object, Tuple *table, int entry, int tableOffset, unsigned char pas, Tuple *where);
void PogoTupRemove(Tuple *t);

CHECKED_READ(next)
CHECKED_READ(src)
CHECKED_READ(prev)

// Tuple::Remove, in line where the original has it so.
static __forceinline void RemoveInline(Tuple *t)
{
    Read_prev(t)->next = Read_next(t);
    Read_next(t)->prev = Read_prev(t);
    Tuple::Free(t);
}

// The mask in a local, returned by value, keeps the full-width `and eax, 6` of the original (docs/codegen.md).
static __forceinline int IsRegOrSym(Tuple *leaf)
{
    int mask = (1 << leaf->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline bool Overlap(tagSYM *a, tagSYM *b)
{
    return a == b || (a->offset < b->size + b->offset && b->offset < a->size + a->offset);
}

// The whole-program link knows that Unlink leaves ecx alone.
__declspec(noinline) void Tuple::Unlink(Tuple *t)
{
    if (t->prev)
        t->prev->next = t->next;
    if (t->next)
        t->next->prev = t->prev;
    t->prev = 0;
    t->next = 0;
}


// Takes the constant after the first operand away; its value.
#define TAKE_CONSTANT(value, remove)                    \
    {                        \
        Tuple *def = Read_next(t->src)->sym->definition;     \
        value = def->src->field_28;                     \
        Tuple::UnlinkSrc(t, Read_next(t->src));              \
        remove;                                         \
    }

// @ 0x100b81a0 forced 0,1,3,4,6,7,12,13,16,17,25,33,34,37,38,39,40,41,47,48,50,42,45,46,5,8,10,11,14,15,2,26,28,29,30,31,32,9,18,19,20,22,23,24,35,27/21,36,43,44,49; frame align on; slot _op$1 -36; slot _entrySize$1 -32; slot _tableOffset$1 -28; slot _entry$1 -24; slot _adjust$1 -20; slot _adjust2$1 -16; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1
Tuple *MscCxxIntrin(tagFUNC *func, Tuple *t)
{
    unsigned short intrin = t->intrinNum;
    bool throughTable = false;
    bool check = false;
    bool replicate = false;
    bool copied = false;
    int tableOffset = 0;
    int entry = 0;
    int adjust2 = 0;
    unsigned entrySize = 0;
    Tuple *objectDef = t->src->sym->definition;
    unsigned long op = OP_ADD;
    int adjust;
    TAKE_CONSTANT(adjust, RemoveInline(def));

    if (intrin == CXX_CAST_VBASE || intrin == CXX_CAST_VBASE_MEMBER) {
        TAKE_CONSTANT(tableOffset, Tuple::Remove(def, 0));
        TAKE_CONSTANT(entrySize, Tuple::Remove(def, 0));
        TAKE_CONSTANT(entry, Tuple::Remove(def, 0));
        throughTable = true;
    }
    if (intrin == CXX_CAST_MEMBER || intrin == CXX_CAST_VBASE_MEMBER)
        TAKE_CONSTANT(adjust2, Tuple::Remove(def, 0));
    {
        Tuple *def = Read_next(t->src)->sym->definition;
        Tuple::UnlinkSrc(t, Read_next(t->src));
        RemoveInline(def);
    }
    if (intrin == CXX_CAST_CHECKED || intrin == CXX_CAST_CHECKED_SUB) {
        if (adjust)
            check = true;
        if (intrin == CXX_CAST_CHECKED_SUB)
            op = OP_SUB;
    }

    Tuple *object = objectDef->src;
    Tuple *dst = t->dst;
    Tuple *source = 0;
    if (check || throughTable) {
        source = MscCxxGetSDMUSrc(object, t);
        if (!source) {
            source = object;
            replicate = true;
        }
    }

    Tuple *label = 0;
    Tuple *result;
    if (check) {
        if ((IsRegOrSym(dst) && dst->sym->definition) || dst->kind == 6) {
            result = Tuple::MakeTmpVar(dst->type);
        } else {
            result = Tuple::Copy(dst, (tagMEMPOOL)0);
            copied = true;
        }
        label = MscCxxGenChkHelper(func, source, result, 1, t);
        if (replicate)
            source = MscCxxReplicateSrc(source, label);
    } else if (throughTable) {
        Tuple *table;
        if (replicate)
            table = MscCxxReplicateSrc(source, t);
        else
            table = source;
        int log = 0;                    // base 2 of the size
        while (entrySize >>= 1)
            log++;
        source = Tuple::Copy(MscCxxGenVirtBaseHelper(table, source, entry, tableOffset, (unsigned char)log + 1, t)->dst, (tagMEMPOOL)0);
    } else {
        source = object;
    }

    Tuple::UnlinkDst(t, dst);
    Tuple *instr;
    if (check) {
        instr = MscCxxGenAdjustHelper(source, result, op, adjust + adjust2, label);
        if (!copied)
            instr = Tuple::MakeUnary(OP_ASSIGN, dst->type, dst, result, Tuple::InsertBefore, t);
    } else {
        instr = MscCxxGenAdjustHelper(source, dst, op, adjust + adjust2, t);
    }

    if (IsRegOrSym(dst)) {
        tagSYM *sym = dst->sym;
        if (sym->definition)
            for (tagSYM *s = sym->base; s; s = s->nextEquiv)
                if (Overlap(s, sym))
                    s->definition = instr;
    }
    RemoveInline(objectDef);
    ThreadState *state = &tls_0.state;
    __assume(state != 0);
    Tuple *prev = t->prev;
    __assume(state != 0);
    if (state->pogoInstrument)
        PogoTupRemove(t);
    Tuple::Unlink(t);
    Tuple::Free(t);
    return prev;
}
