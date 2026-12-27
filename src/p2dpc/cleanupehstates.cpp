// build: /Zc:wchar_t-
// Removes the EH state tuples of a function once states are no longer needed, keeping the value a state copy carried.
#include "tuple.h"
// Whether the leaf's kind is one of the kinds in the mask.
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}

struct tagSYM {
    TupleType type;
    unsigned field_4;
    unsigned char kind;
    tagSYM *base;
    unsigned field_10, field_14;
    Tuple *def;
    char field_1c[8];
    unsigned field_24;
    char field_28[0x28];
    unsigned char flags;
};
void SymSetSyDef(tagSYM *, Tuple *);
typedef void (__fastcall *Insert)(Tuple *, Tuple *);
Tuple *sub_10235210(Tuple *, Tuple *, Tuple *, Insert, Tuple *);

static __forceinline bool HasSymbol(Tuple *t)
{
    return ((1u << t->kind) & 6) != 0;
}

static __forceinline unsigned SymbolMask(Tuple *t)
{
    unsigned mask = (1u << t->kind) & 6;
    __assume(mask <= 6);
    return mask;
}

static __forceinline void UpdateDef(Tuple *dst, Tuple *def)
{
    if (SymbolMask(dst) && dst->sym->def) {
        if (!dst->sym->base->field_10)
            dst->sym->def = def;
        else
            SymSetSyDef(dst->sym, def);
    }
}

class PointsToAnalysis {
public:
    union AddrOf {
        struct { unsigned key; long offset; };
        AddrOf();
    };
};

struct tagBLOCK { char pad[0x1c]; Tuple *first, *last; };
struct BlockRange { tagBLOCK *first, *last; };
struct tagFUNC {
    char pad[8];
    BlockRange *blocks;
    char field_c[0x3c];
    unsigned lineBase;
    char field_4c[0x98];
    unsigned flags;
};
struct ThreadState {
    char field_0[0xdcb0 - 0x0];
    unsigned field_dcb0;
    char field_dcb4[0xdcbc - 0xdcb4];
    unsigned field_dcbc;
};
extern __declspec(thread) ThreadState tls_0;

static __forceinline int InKind(unsigned char kind, int kinds)
{
    unsigned char copy = kind;
    __assume(copy <= 0x7f);
    return In(copy, kinds);
}


#include "accessors.h"

static __forceinline tagSYM *SymOf(Tuple *t)
{
    tagSYM *sym = t->sym;
    __assume(sym != 0);
    return sym;
}
static __forceinline void UnlinkDef(Tuple *src)
{
    if (In(src->kind, 6) && InKind(src->kind, 6) && SymOf(src)->def) {
        Tuple *def = src->sym->def;
        Tuple::RemoveDst(def, def->dst);
    }
}
CHECKED_READ(line)
// @ 0x1022c260 forced 0,1,2,3,4,5,6,7,8~,10,11,12,13,14,15,16,17,18,19,20,21,22,23,9,24,25; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; conv ?sub_10235210@@YIPAVTuple@@PAV1@00P6IX00@Z0@Z dead=0
void CleanupEHStates(tagFUNC *func)
{
    Tuple *end = func->blocks->last->last;
    for (Tuple *t = func->blocks->first->first->next; t != end; ) {
        Tuple *next = t->next;
        if (t->flags & TUPLE_IS_INSTR) {
            tls_0.field_dcbc = Read_line(t);
            if (Read_line(t))
                tls_0.field_dcb0 = Read_line(t) + func->lineBase;
            switch ((unsigned)t->opcode) {
            case 0x57a:
                if (t->dst) {
                    Tuple *operand;
                    Tuple *use = Tuple::FindUse(t, &operand);
                    Tuple::RemoveSrc(use, operand);
                }
                // Fall through to remove the state instruction.
            case 0x57b: case 0x57c: case 0x581:
                Tuple::Remove(t, 0);
                break;
            case 0x579: {
                Tuple *dst = t->dst, *src = t->src;
                if (dst) {
                    Tuple *def = sub_10235210(t, dst, src, Tuple::InsertBefore, t);
                    UpdateDef(dst, def);
                } else
                    UnlinkDef(src);
                Tuple::Remove(t, 0);
                break;
            }
            }
        }
        t = next;
    }
    func->flags &= ~0x200000;
}
