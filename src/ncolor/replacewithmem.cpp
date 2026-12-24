// build: ltcg
// Replace region definitions and uses with their lifetime's memory operand.
#include "accessors.h"
CHECKED_READ(defs)
CHECKED_READ(dst)
CHECKED_READ(kind)
CHECKED_READ(memLeaf)
CHECKED_READ(next)
CHECKED_READ(offset)
CHECKED_READ(size)
CHECKED_READ(src)
CHECKED_READ(sym)
CHECKED_READ(type)
CHECKED_READ(uses)

enum tagMEMPOOL { MP_0 = 0 };

class TupleType {
public:
    unsigned bits;
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    static bool EquivType(const TupleType &, const TupleType &);
    __forceinline TupleType(const TupleType &o) : bits(o.bits) {}
};

struct tagSYM {
    TupleType type;                 // 0x0
    char pad_4[0x20];
    unsigned long size;             // 0x24
    long offset;                    // 0x28
};

class Tuple {
public:
    char pad_0[0x4];
    Tuple *next;                    // 0x4
    unsigned opcode;                // 0x8
    unsigned char kind;             // 0xc
    char pad_d[0x3];
    TupleType type;                 // 0x10
    char pad_14[0x10];
    tagSYM *sym;                    // 0x24
    char pad_28[0x8];
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    long memDisp;                   // 0x38

    unsigned char get_kind();
    static Tuple *__fastcall ChangeToSym(Tuple *);
    static Tuple *__fastcall Copy(Tuple *, tagMEMPOOL);
    static Tuple *__fastcall ReplaceSrcMemOpt(Tuple *, Tuple *, Tuple *);
    static Tuple *__fastcall ReplaceDstMemOpt(Tuple *, Tuple *, Tuple *);
    static int __fastcall CmpLeafs(Tuple *, Tuple *);
};

struct NCOLUSE {
    NCOLUSE *next;                  // 0x0
    unsigned position;              // 0x4
};

struct tagNCOLREGION {
    char pad_0[0x14];
    NCOLUSE *defs;                  // 0x14
    NCOLUSE *uses;                  // 0x18
    char pad_1c[0x1c];
    unsigned flags;                 // 0x38
};

struct tagNCOLLIFETIME {
    int field_0;
    tagSYM *sym;                    // 0x4
    char pad_8[0x28];
    Tuple *memLeaf;                 // 0x30
    char pad_34[0x18];
    unsigned flags;                 // 0x4c
};

struct TlsState {
    char pad[0xf64c];
    Tuple **tups;                   // 0xf64c (8 + 0xf64c = 0xf654)
};

struct ThreadBlock {
    int pad0[2];
    TlsState state;
};

__declspec(thread) ThreadBlock tls_0;

Tuple *__fastcall NColFindAppearOnList(Tuple *, tagSYM *);
void __fastcall NColTupRemove(Tuple *, unsigned, int);
tagSYM *__fastcall SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);

// As in definition_memory.cpp, the link can see that the copy test ignores its second argument.
extern const TupleType g_103e7370, g_103e736c, g_103e7368;
static bool CopyOperandType(const TupleType &type)
{
    if (TupleType::EquivType(type, g_103e7370) || TupleType::EquivType(type, g_103e736c) ||
        TupleType::EquivType(type, g_103e7368))
        return true;
    unsigned kind = type.BaseType();
    return kind >= 12 && kind <= 14 && (type.bits & 0xfff) <= 16;
}

__declspec(noinline) int MscIsTupCopy(Tuple *t, int)
{
    switch (t->opcode) {
    case 0x13b: case 0x13c: case 0x13d: case 0x142: case 0x143:
    case 0x15e: case 0x15f: case 0x326: case 0x327: case 0x32a:
    case 0x32b: case 0x344: case 0x345:
        return 1;
    case 0x151: case 0x33c:
        if (!CopyOperandType(t->src->type) || !CopyOperandType(t->dst->type))
            return 0;
        // fall through
    case 0x154: case 0x159: case 0x33e: case 0x342:
        return (t->type.bits & 0xfff) < 16;
    default:
        return 0;
    }
}

// The accessor at 0x100dfd80 leaves the old symbol in edx intact.
__declspec(noinline) unsigned char Tuple::get_kind()
{
    return kind;
}

// The original reads the thread state again where one plain access would be read once. Reached through a checked pointer
// (State) a field is a value of its own beside the direct read; which read uses which form was found by comparing the code.
static __forceinline TlsState *State()
{
    TlsState *state = &tls_0.state;
    __assume(state != 0);
    return state;
}
static __forceinline unsigned char KindOf(Tuple *tuple) { return tuple->kind; }

// @ 0x101a5750 forced 0,1,5,6,7,8,18,19,2,3,4,9,10,11,12,13,14,15,16,17~,20,21,22,23,24,25,26,27,28/29,30,31; speed off; counts entry=10000000 fill @71=2750000 @72=2250000 @143=7648 @144=4992352 L31#2=1603136/11376978 L33#2=11357700/19278 L33#1=22715/11334985 L42#1=19913947/28164 @141=4992352 @142=14977054 L19#1=4500000/0 @41=4950000 @42=14850000 @13=2750000 @14=5497250000
void __fastcall NColDoReplaceWithMem(tagNCOLREGION *region, tagSYM *sym, tagNCOLLIFETIME *life)
{
    Tuple *mem = Read_memLeaf(life);
    if (!mem) {
        for (NCOLUSE *d = Read_defs(region); d; d = d->next) {
            Tuple *t = State()->tups[d->position];
            Tuple::ChangeToSym(NColFindAppearOnList(Read_dst(t), sym));
            life->flags |= 8;
        }
        for (NCOLUSE *u = Read_uses(region); u; u = Read_next(u)) {
            Tuple *t = State()->tups[u->position];
            Tuple::ChangeToSym(NColFindAppearOnList(Read_src(t), sym));
        }
    } else {
        for (NCOLUSE *d = Read_defs(region); d; d = Read_next(d)) {
            Tuple *t = State()->tups[d->position];
            Tuple *appear = NColFindAppearOnList(Read_dst(t), sym);
            tagSYM *old = Read_sym(appear);
            Tuple *repl = Tuple::ReplaceDstMemOpt(t, appear, Tuple::Copy(mem, MP_0));
            if (old != sym) {
                repl->type = Read_type(old);
                if (KindOf(mem) == 2)
                    repl->sym = SymMakeEquiv(Read_sym(mem), old->type, Read_size(old), old->offset);
                else
                    repl->memDisp += Read_offset(old);
            }
            life->flags |= 8;
        }
        for (NCOLUSE *u = Read_uses(region); u; u = Read_next(u)) {
            unsigned point = u->position;
            Tuple *t = State()->tups[point];
            if (MscIsTupCopy(t, 0) && Read_kind(Read_src(t)) == 1) {
                unsigned char kind = KindOf(t->dst);
                if ((kind == 2 || kind == 6) && !Tuple::CmpLeafs(t->dst, mem)) {
                    NColTupRemove(t, point, 0);
                    continue;
                }
            }

            Tuple *appear = NColFindAppearOnList(Read_src(t), sym);
            tagSYM *old = appear->sym;
            Tuple *repl = Tuple::ReplaceSrcMemOpt(t, appear, Tuple::Copy(mem, MP_0));
            if (old != sym) {
                repl->type = old->type;
                if (mem->get_kind() == 2)
                    repl->sym = SymMakeEquiv(mem->sym, old->type, old->size, Read_offset(old));
                else
                    repl->memDisp += old->offset;
            }
        }
    }
    region->flags |= 8;
}
