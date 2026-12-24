// build: ltcg
// Count aliases propagated through an operand tree. A disallowed
// address counts as two so the caller cannot treat it as unique.
#include "tuple.h"
#include "accessors.h"

struct tagBV {
    tagBV *nextFree;
    signed char pool;
};

struct tagSYM {
    unsigned field_0;
    tagSYMBOL *fe;
    unsigned char kind;
    unsigned char flags;
    char pad_a[2];
    tagSYM *base;
    char pad_10[8];
    Tuple *def;
};

struct tagINTR_INFO {
    unsigned __int64 flags;
    char pad_8[16];
};
extern const tagINTR_INFO Intrin_attrs[];

struct ThreadState {
    char field_0[0x123ec];
    int field_123ec;                                // 0x123f4 of the thread's block
};
// The first name this file's own link places is at offset 0 of the thread's block.
struct ThreadBlock {
    char pad_0[8];
    ThreadState state;
};
extern __declspec(thread) ThreadBlock AllThreadData;

// Stands here because the caller relies on ecx and edx, which it leaves alone.
__declspec(noinline) int MscCorManagedMemAccessIntrin(unsigned short op)
{
    return (op >= 0x21a && op <= 0x21e) || op == 0x608 || (op >= 0xba5 && op <= 0xba7) || op == 0xbad;
}
tagSYM *ItfCheckForMBarg(Tuple *);
void ItfMarkParamDeref(tagSYM *);

CHECKED_READ(kind)
CHECKED_READ(src)
CHECKED_READ(next)
CHECKED_READ(sym)
CHECKED_READ(def)
CHECKED_READ(intrinNum)

static __forceinline int ManagedMode()
{
    ThreadState *state = &AllThreadData.state;
    __assume(state != 0);
    return state->field_123ec;
}

static __forceinline int IntrinHas(unsigned num, unsigned __int64 mask)
{
    unsigned __int64 flags = Intrin_attrs[num].flags & mask;
    __assume(num < 0x10000);
    return flags != 0;
}

// @ 0x100d1bc0 forced 0,1,2,5,9,10,29,11,12,13,14,15,19,32,42,45,18,16,4,43,44,36,46,30,31,50,47,20,21,17,6,7,26,22,27,37,3,48,49~,40,41,23,28,24/25,8,38,39,33,34,35; reg _def$1 edx; reg __tls_index$1 esi; reg _sym$1 ecx; reg _src$1 esi; reg _count$1 edi; reg _allow$1 ebx; frame align pad; speed off; counts entry=1000 bi@1.0=0:0:0 bi@117.0=0:0:0 fill
int GetSymsAliased(tagSYM *sym, tagSYM **out, int allow)
{
    int count = 0;
    Tuple *def;
    for (;;) {
        def = sym->def;
        if (def->kind == 0xe || def->opcode == 0x53d)
            return 0;
        if (def->kind != 0x12)
            break;
        if (ManagedMode() && MscCorManagedMemAccessIntrin(Read_intrinNum(def))) {
            def = def->src->sym->def;
            break;
        }
        if (IntrinHas(Read_intrinNum(def), 0x10000)) {
            sym = def->src->sym;
        } else if (IntrinHas(Read_intrinNum(def), 0x20000)) {
            sym = def->src->next->sym;
        } else {
            if (Read_intrinNum(def) == 0xdf) {
                tagSYM *arg = ItfCheckForMBarg(def);
                if (arg) {
                    *out = arg;
                    return 1;
                }
            }
            return 0;
        }
    }
    // The tests of a switch over 0x50d, 0x514, 0x52c and 0x52d, written out.
    int op = def->opcode;
    if ((op -= 0x50d) != 0 && (op -= 7) != 0 && (op -= 0x18) != 0) {
        if (--op != 0 || Read_kind(Read_next(Read_src(def))) != 7 ||
                *(__int64 *)&Read_next(Read_src(def))->field_28 != 0)
            allow = 0;
    }
    for (Tuple *src = def->src; src; src = src->next) {
        if (src->operandFlags & 0x80)
            continue;
        unsigned char kind = src->kind;
        if (kind == 3) {
            if (!allow && (src->sym->flags & 2)) {
                count += 2;
            } else {
                *out = src->sym->base;
                ++count;
            }
        } else if (kind == 5) {
            Tuple *inner = src->src;
            if (((1u << inner->kind) & 6) && inner->sym->def) {
                Tuple *leaf = src->src;
                __assume(leaf != 0);
                count += GetSymsAliased(leaf->sym, out, allow);
            }
        } else if (((1 << kind) & 6) && src->sym->def) {
            count += GetSymsAliased(src->sym, out, allow);
        } else if (kind == 2) {
            ItfMarkParamDeref(src->sym);
        }
    }
    return count;
}
