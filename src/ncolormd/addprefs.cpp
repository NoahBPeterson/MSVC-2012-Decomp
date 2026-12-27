// Avoid base registers that would require extra address encoding bytes.
#include "tuple.h"
#include "context.h"

struct tagSYM {
    char field_0[0x44];
    tagBV *antiPreference;
};

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

// Whether the operand is memory (kinds 5 and 6).
static __forceinline bool isMemory(Tuple *t)
{
    return ((1 << t->kind) & 0x60) != 0;
}

// Whether the address has an index register. The barrier keeps c2 from turning the branch into a `sete`.
static __forceinline bool hasIndexRegister(Tuple *address)
{
    bool has = true;
    if (!address->dst) {
        _ReadWriteBarrier();
        has = false;
    }
    return has;
}

// @ 0x10069010 forced 0,1,11,12,13,15,16,18,38,39,17,21,22,23,24,26,27,29,31,32,33,35,36,37,19,14~,25,28,2,3,4,8,9,10,34,5,6,7,30/20; reg _addr$1#1 esi; spill t345; corder _sym < @1
void __fastcall NColMdAddToPreferences(Tuple *t, Tuple *other, tagBV *)
{
    tagSYM *sym = t->sym;
    bool hasIndex, hasDisplacement = false;
    if (!sym)
        return;

    if (other->opcode == 0x114) {
        if (other->dst == t)
            return;
        Tuple *addr = other->src;
        if (addr->kind != 5)
            return;
        if (addr->src != t && (addr->src || addr->dst != t || (addr->operandFlags & 15) != 1))
            return;
        hasIndex = hasIndexRegister(addr);
        if (addr->field_38)
            hasDisplacement = true;
    } else if (other->opcode == 0x13b) {
        Tuple *addr = other->dst;
        if (!addr || !isMemory(addr) || addr->src != t) {
            addr = other->src;
            if (!addr)
                return;
            if (!isMemory(addr) || addr->src != t) {
                addr = addr->next;
                if (!addr || !isMemory(addr) || addr->src != t)
                    return;
            }
        }
        hasIndex = hasIndexRegister(addr);
        if (addr->field_38)
            hasDisplacement = true;
    } else {
        return;
    }

    tagBV *pref = sym->antiPreference;
    if (!hasIndex) {
        if (!pref)
            pref = tlsContext.tls_119c8;
        else if (pref == tlsContext.tls_119cc)
            pref = tlsContext.tls_119d0;
    }
    if (!hasDisplacement) {
        if (!pref)
            pref = tlsContext.tls_119cc;
        else if (pref == tlsContext.tls_119c8)
            pref = tlsContext.tls_119d0;
    }
    sym->antiPreference = pref;
}
