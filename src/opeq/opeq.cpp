// The simplification of a read-modify-write operation that was just made.
// build: ltcg
#include "accessors.h"
#include "real_constant.h"

class Tuple;

struct tagSYM {
    unsigned char field_0[8];
    unsigned char symKind;                      // 0x08  3: a temporary
    unsigned char field_9[0xf];
    Tuple *def;                                 // 0x18  the instruction that defines a temporary
};

class TupleType {
public:
    unsigned bits;                              // bits 12..16: the base type
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    int __thiscall IsCompatibleWith(TupleType other) const;
};

#pragma pack(push, 4)
class Tuple {
public:
    void *vtable;                               // 0x00
    Tuple *next;                                // 0x04
    unsigned opcode;                            // 0x08
    unsigned char kind;                         // 0x0c
    unsigned char flags;                        // 0x0d  1: instruction
    unsigned short field_e;
    TupleType type;                             // 0x10
    int field_14;
    Tuple *prev;                                // 0x18
    unsigned operandFlags;                      // 0x1c  0x100: volatile
    int field_20;
    union {
        struct {
            tagSYM *sym;                        // 0x24
            tagSYM *reg;                        // 0x28
            int field_2c;
        };
        struct {
            int field_24;
            __int64 integer;                    // 0x28  of an integer constant
        };
        s_realt real;                           // 0x24  of a floating-point constant
    };
    Tuple *src;                                 // 0x30
    Tuple *dst;                                 // 0x34

    static Tuple *__fastcall ReplaceSrcMemOpt(Tuple *t, Tuple *old, Tuple *nw);
    static void __fastcall Remove(Tuple *t, int how);
};
#pragma pack(pop)

Tuple *__fastcall OptExpr(Tuple *t);
unsigned long __fastcall MapOpcode(unsigned long opcode);
extern s_realt Flzero;

// fmath.obj's comparison (0x1014e140), here so that the link sees which registers it takes and leaves alone.
// mask: 1 equal, 2 greater, 4 less.
extern "C" __declspec(noinline) int __cdecl _FMcompare(unsigned short mask, const s_realt *a, const s_realt *b)
{
    volatile double x = a->value, y = b->value;
    double left = x, right = y;
    unsigned short relation = left == right ? 1 : left > right ? 2 : 4;
    if (mask & relation)
        return 1;
    return 0;
}

// A caller with other arguments, as the other objects have, so that the link does not fold the constants.
int RealLess(const s_realt *a, const s_realt *b)
{
    return _FMcompare(4, a, b);
}

CHECKED_READ(kind)
CHECKED_READ(def)
CHECKED_READ(sym)

static __forceinline int IsReg(const Tuple *t)
{
    int mask = (1 << Read_kind(t)) & 6;
    if (!mask)
        return 0;
    return mask;
}

// `x += y` with y a copy takes the copy's source, and with y a negation (or a difference from zero) becomes `x -= z`.
// @ 0x1004cfb0 forced 0,1,2,3,4,17,5,6,7,9,10,12,13,14,15,8,16,11~; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; frame align pad; reg _def$1 edi; reg _t$1 ebx; reg t326 ecx; reg t323 ecx
Tuple *__fastcall opeq_optimize(Tuple *t)
{
    Tuple *value = t->src->next;
    if (IsReg(value) && Read_def(value->sym)) {
        Tuple *def = OptExpr(Read_def(value->sym));
        if (def->opcode == 0x510 && value->type.IsCompatibleWith(def->type)) {
            Tuple::ReplaceSrcMemOpt(t, value, def->src);
            Tuple::Remove(def, 0);
            return t;
        }
        if (t->opcode == 0x52c && value->type.IsCompatibleWith(def->type)) {
            if (def->opcode == 0x516) {
                Tuple::ReplaceSrcMemOpt(t, value, def->src);
                Tuple::Remove(def, 0);
                t->opcode = MapOpcode(0x52d);
            } else if (def->opcode == 0x52d) {
                // the two kinds of zero, each with its own copy of the rewrite: the build shares all but the first load
                if (def->src->kind == 7 && def->src->integer == 0) {
                    Tuple::ReplaceSrcMemOpt(t, value, def->src->next);
                    Tuple::Remove(def, 0);
                    t->opcode = MapOpcode(0x52d);
                } else if (def->src->kind == 8 && _FMcompare(1, &def->src->real, &Flzero)) {
                    Tuple::ReplaceSrcMemOpt(t, value, def->src->next);
                    Tuple::Remove(def, 0);
                    t->opcode = MapOpcode(0x52d);
                }
            }
        }
    }
    return t;
}
