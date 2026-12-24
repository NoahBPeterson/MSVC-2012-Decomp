// Summarising the operands of an expression.
#include "accessors.h"

CHECKED_READ(def)
CHECKED_READ(kind)

class TupleType {
public:
    unsigned bits;
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple;
struct CallInfo {
    char pad_0[0x49];
    unsigned char flags;         // 0x49
};
struct tagSYM {
    char pad_0[0x18];
    Tuple *def;                  // 0x18
};
class Tuple {
public:
    char pad_0[4];
    Tuple *next;                 // 0x4
    unsigned opcode;             // 0x8
    unsigned char kind;          // 0xc
    char pad_d[3];
    TupleType type;              // 0x10
    char pad_14[8];
    unsigned operandFlags;       // 0x1c
    char pad_20[4];
    tagSYM *sym;                 // 0x24
    CallInfo *call;              // 0x28
    char pad_2c[4];
    Tuple *src;                  // 0x30
    Tuple *dst;                  // 0x34

    static unsigned char __fastcall QuerySideEffectHelper(Tuple *t, unsigned char arg);
    static Tuple *__fastcall MakeExcept(unsigned long opcode, TupleType type);
    static Tuple *__fastcall AppendDst(Tuple *t, Tuple *dst);
    static Tuple *__fastcall AppendSrc(Tuple *t, Tuple *src);
    static void RemoveSrc(Tuple *t, Tuple *src);
    static void Free(Tuple *t);
};
struct GloboptTls {
    char pad_0[0x10734];
    int field_10734;             // 0x10734, the profile mode
};
extern __declspec(thread) GloboptTls tls_8;
extern const TupleType g_103e7930;

// The state is asked for anew at each use, as an accessor would.
static __forceinline GloboptTls *State()
{
    GloboptTls *state = &tls_8;
    __assume(state != 0);
    return state;
}

// The mask in a local, returned by value, keeps the full-width `and eax, 6` of the original (docs/codegen.md);
// the expression in place lets the compiler narrow the test.
static __forceinline int KindMask(unsigned kind, unsigned kinds)
{
    int mask = (1u << kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline bool IsCall(Tuple *t)
{
    return t->kind == 0xe;
}

// Build an instruction (0x577) with the operands that the value of `t` depends on: each symbol with a definition is
// replaced by the operands of that definition, until none is left. Answers 0 when a side effect stands in the way.
// `calleeOnly` looks at a call's callee only and not at the call. `hasCall` says whether there is a call among them.
// @ 0x100bd950 forced 0,1,2,3,4,5,6,9,10,11,7,8,12,13,14,15,16,17,18,19,20,21,24,25,26,27,28,29,30,31,32,33,37,38,35,36,40,22,23,41,39,34,42,43,44,45,46,47,48/49,50,51; speed off; counts entry=10000000 fill L3#1=4992253/5007747 L3#2=4997732/10015 L6#1=4987253/5002732 L7#1=5002732/5002731 L10#1=9989985/15541313 L14#1=4987253/5002732 @63=41615 @64=20765861 L22#2=35831579/21577897 @61=20722705 @62=65065535 L55#1=10817491/9905214 L50#1=5036039/4318314 L25#1=20796944/780953 L35#1=21534741/43156 L40#1=21534741/37590209 L41#1=4313435/33276774 L44#1=21534741/22304570 L45#2=21491672/43069 L27#1=10253/770700 L31#1=10253/0 L31#2=0/0 L31#3=0/0 L60#1=89744873/98185905; reg t513 ecx; reg noDst$1#1 dl
Tuple *__fastcall GoptSummarizeExpression(Tuple *t, unsigned char noDst, unsigned char calleeOnly, unsigned char *hasCall)
{
    *hasCall = IsCall(t);
    if (!noDst && Tuple::QuerySideEffectHelper(t, 1))
        return 0;
    Tuple *sum = Tuple::MakeExcept(0x577, g_103e7930);
    if (!noDst) {
        for (Tuple *dst = t->dst; dst; dst = dst->next)
            Tuple::AppendDst(sum, dst);
    }
    for (Tuple *src = t->src; src; src = src->next) {
        if (!KindMask(src->kind, 0x18))
            Tuple::AppendSrc(sum, src);
    }
    if (!noDst)
        Tuple::AppendSrc(sum, sum->dst);
    unsigned char changed;
    do {
        changed = 0;
        Tuple *next;
        for (Tuple *use = sum->src; use; use = next) {
            next = use->next;
            if (KindMask(Read_kind(use), 6) && Read_def(use->sym)) {
                Tuple *def = Read_def(use->sym);
                unsigned char effect;
                if (def->kind == 0xe) {
                    *hasCall = 1;
                    if (calleeOnly)
                        effect = Tuple::QuerySideEffectHelper(def->src, 1);
                    else {
                        effect = Tuple::QuerySideEffectHelper(def, 1);
                        effect |= State()->field_10734 == 1 && def->call && (def->call->flags & 8);
                    }
                } else
                    effect = Tuple::QuerySideEffectHelper(def, 1);
                if (effect) {
                    Tuple::Free(sum);
                    return 0;
                }
                Tuple::RemoveSrc(sum, use);
                for (Tuple *src = def->src; src; src = src->next) {
                    if (!(src->operandFlags & 0x80))
                        Tuple::AppendSrc(sum, src);
                }
                for (Tuple *dst = def->dst; dst; dst = dst->next) {
                    if (!KindMask(dst->kind, 6) || !dst->sym->def)
                        Tuple::AppendDst(sum, dst);
                }
                changed = 1;
            } else if (KindMask(use->kind, 0x60)) {
                if (use->src)
                    use->src->operandFlags &= ~0x80;
                use->src = 0;
            }
        }
    } while (changed);
    return sum;
}
