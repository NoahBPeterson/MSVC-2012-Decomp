// Avoid base registers that would require extra address encoding bytes.
#include "tuple.h"

struct tagSYM {
    char field_0[0x44];
    tagBV *antiPreference;
};

extern __declspec(thread) tagBV *tls_119c8, *tls_119cc, *tls_119d0;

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

// @ 0x10069010 open 84% frame: with addr#1 and __tls_array forced to esi, other to ebx, t to edi and hasIndex to bl every instruction is the original's except for a second unused word (push ecx, sym at -8 instead of -4). frame:align=pad is refused (no call), and no spill, recalc or priority line gives the word without other changes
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
            pref = tls_119c8;
        else if (pref == tls_119cc)
            pref = tls_119d0;
    }
    if (!hasDisplacement) {
        if (!pref)
            pref = tls_119cc;
        else if (pref == tls_119c8)
            pref = tls_119d0;
    }
    sym->antiPreference = pref;
}
