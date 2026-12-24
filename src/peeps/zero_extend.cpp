// Widening a zero-extended value when the defining instruction can be changed in place.
#include "accessors.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

enum TyBaseType { TY_BASE_0 = 0 };
enum TyFEAlign { TY_ALIGN_DEFAULT = 0 };
enum tagMEMPOOL { POOL_0 = 0 };

class TupleType {
public:
    TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned short Size() const { return (unsigned short)(bits & 0xfff); }
    TyBaseType Base() const { return (TyBaseType)((bits >> 12) & 0x1f); }
    unsigned bits;                                  // bits 0..11: the size; 12..16: the base type

private:
    void Init(TyBaseType, unsigned short, TyFEAlign);
};

struct tagLIVEINFO {
    char pad_0[0x44];
    int uses;                                       // 0x44
};
struct tagSYM {
    TupleType type;                                 // 0x00
    int field_4;
    unsigned char storage;                          // 0x08
    char pad_9[3];
    tagLIVEINFO *live;                              // 0x0c
    int field_10;
    int field_14;
    int field_18;                                   // 0x18
    int field_1c;
    int field_20;
    int size;                                       // 0x24
    char pad_28[0x20];
    int field_48;                                   // 0x48
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                                    // 0x04
    unsigned long opcode;                           // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d
    unsigned char field_e;
    unsigned char field_f;
    TupleType type;                                 // 0x10
    int field_14;
    Tuple *prev;                                    // 0x18
    char pad_1c[8];
    tagSYM *sym;                                    // 0x24
    char pad_28[8];
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34

    static Tuple *__fastcall FindDstSym(Tuple *, tagSYM *);
    static Tuple *__fastcall ReplaceDstMemOpt(Tuple *, Tuple *, Tuple *);
    static Tuple *__fastcall ReplaceSrcMemOpt(Tuple *, Tuple *, Tuple *);
    static Tuple *__fastcall Copy(Tuple *, tagMEMPOOL);
    static void __fastcall Remove(Tuple *, int);
};

int __fastcall ItfKilledInRange(Tuple *, Tuple *, Tuple *);
void __fastcall PpRetypeTmpVar(Tuple *, TupleType);
unsigned long __fastcall PpZeroExtendPeepGetOpCode(int size);
unsigned long __fastcall MapOpcode(unsigned long);

CHECKED_READ(kind)
CHECKED_READ(src)
CHECKED_READ(dst)

// Whether the kind is one of the kinds in the mask. The barriers here and below only make c2 read the fields again.
static __forceinline int IsKind(Tuple *t, int kinds)
{
    int found = 1 << Read_kind(t) & kinds;
    _ReadWriteBarrier();
    return found;
}
static __forceinline bool IsReg(Tuple *t)
{
    unsigned char kind = Read_kind(t);
    _ReadWriteBarrier();
    return kind == 1;
}
static __forceinline bool IsLocal(tagSYM *sym) { return sym->storage == 3 && sym->field_18 == 0; }
// A register or memory operand that stands for a local variable.
static __forceinline bool IsDstLocal(Tuple *t) { return IsKind(Read_dst(t), 6) && IsLocal(Read_dst(t)->sym); }

// @ 0x1019bd80 forced 0,1,2,3,5,6,7,8,9,10,11,31,12,13,14,15,16,20,21,22,23,24,25,26,27,28,29,30,17,18,19,4; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; reg t ebx; reg def edi; reg result esi; prio result first; prio def first; prio t first; reg sym ecx; reg dst eax; reg t638 eax; prio dst first; order 18 14 < 13; order 17 8 < 3
Tuple *__fastcall PpZeroExtendPeep(Tuple *t)
{
    Tuple *result = t->next;
    int dstKind = 1 << Read_kind(Read_dst(t)) & 6;
    Tuple *found = 0;
    _ReadWriteBarrier();
    Tuple *dst = Read_dst(t);
    if (dstKind && IsLocal(dst->sym) && dst->sym->live->uses == 0) {
        Tuple::Remove(t, 0);
        return result;
    }
    if (!IsReg(dst) || !IsReg(Read_src(t)) || !IsDstLocal(t))
        return result;
    int kinds = 1 << Read_kind(Read_src(t)) & 6;
    __assume(t != 0);
    if (!kinds || !IsLocal(Read_src(t)->sym))
        return result;

    // The instruction of this block that defines the source.
    tagSYM *sym = Read_src(t)->sym;
    Tuple *def = t->prev;
    while (def) {
        if (def->kind == 0x19)
            break;
        if (def->flags & 1) {
            found = Tuple::FindDstSym(def, sym);
            if (found)
                break;
        }
        def = def->prev;
    }
    if (found && (def->opcode == 0x13b || (def->opcode > 0x15f && def->opcode <= 0x162))
        && (def->opcode == t->opcode || found->type.Size() == sym->size)
        && Read_kind(Read_src(def)) != 7 && !ItfKilledInRange(def, t->prev, Read_src(def))) {
        TyBaseType base = sym->type.Base();
        __assume(base != 0x20);
        TupleType made(base, t->dst->type.Size(), TY_ALIGN_DEFAULT);
        if (sym->size >= sym->field_48) {
            found = Tuple::Copy(found, POOL_0);
            TupleType type(made);
            PpRetypeTmpVar(found, type);
            if (def->type.Size() < type.Size()) {
                Tuple *old = Read_dst(def);
                Tuple::ReplaceDstMemOpt(def, old, Tuple::Copy(found, POOL_0));
                def->opcode = MapOpcode(PpZeroExtendPeepGetOpCode((unsigned short &)def->src->type.bits & 0xfff));
                def->type = t->type;
            }
            t->opcode = MapOpcode(0x13b);
            Tuple::ReplaceSrcMemOpt(t, t->src, found);
            result = def;
        }
    }
    return result;
}
