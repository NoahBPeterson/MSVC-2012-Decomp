// Choosing a physical register to make available.
#include "fleet/ncolor_internal_s003.h"

struct tagNCOLLIFETIME {
    char pad[0x5c];
};

// A symbol; the physical registers are an array of these at tls_113f4.
struct tagSYM {
    unsigned bits;
    int field_4;
    int field_8;
    tagSYM *home;                                   // 0xc: first register of the alias family / home symbol
    tagSYM *nextAlias;                              // 0x10: next register of the family
    int field_14;
    int field_18;
    int field_1c;
    unsigned bit;                                   // 0x20: bit number
    int size;                                       // 0x24
    int offset;                                     // 0x28
    int field_2c;
    int field_30;
    int field_34;
    unsigned candidate;                             // 0x38: candidate index
    char pad[0x64 - 0x3c];
};

extern __declspec(thread) tagNCOLLIFETIME *tls_f640;
extern __declspec(thread) tagBV **tls_f688;
extern __declspec(thread) tagSYM *tls_113f4;

unsigned char SbvTestBit(tagBV *, unsigned long);
void SbvClrBit(tagBV *, unsigned long);
unsigned long SbvNext(tagBV *);
tagSYM *NColGetPhysregAssignedAtAppear(unsigned, tagNCOLLIFETIME *);

// Fields read through a pointer to them that is used twice: prevents CSE so the reload matches the original.
static __forceinline tagSYM *BaseOf(tagSYM *s)
{
    tagSYM **field = &s->home;
    return *field ? *field : 0;
}

// The allocator compares signed offsets after a 32-bit add.
static __forceinline int RangeEnd(const tagSYM *reg)
{
    return int(unsigned(reg->size) + reg->offset);
}

// Both explicit registers and register masks remove aliases from the same candidate set.
static __forceinline bool RemoveCandidate(tagBV *bv, tagSYM *reg)
{
    if (!SbvTestBit(bv, reg->bit))
        return false;
    SbvClrBit(bv, reg->bit);
    return true;
}

// @ 0x10222580 forced spill stop#2; order 0 20 < 22 < 19
tagSYM *NColSelectPhysregToMakeAvail(tagSYM *sym, unsigned start, unsigned end, tagBV *bv, unsigned int *out)
{
    tagSBVNEXTPOS pos;
    Tuple *t;
    Tuple *leaf;
    Tuple *stop = tls_f654[end]->next;
    unsigned remaining = SbvCount(bv);
    unsigned point = start;
    int found = 0;
    t = tls_f654[start];
    *out = start;
    for (; t != stop; t = t->next, point++) {
        if (!(t->flags & TUPLE_IS_INSTR)) {
            if (t->kind == KIND_BLOCK)
                break;
            continue;
        }
        for (int pass = 0; pass < 2; pass++) {
            for (leaf = !pass ? t->src : t->dst; leaf; leaf = leaf->next) {
                if (leaf->kind == KIND_REG) {
                    tagSYM *reg;
                    if (leaf->field_28) {
                        reg = (tagSYM *)leaf->field_28;
                    } else if (BaseOf((tagSYM *)leaf->field_24) != sym) {
                        reg = NColGetPhysregAssignedAtAppear(point, &tls_f640[BaseOf((tagSYM *)leaf->field_24)->candidate]);
                    } else {
                        reg = 0;
                        found = 1;
                    }
                    if (reg) {
                        for (tagSYM *r = reg->home; r; r = r->nextAlias) {
                            if (r == reg || (r->offset < RangeEnd(reg) && reg->offset < RangeEnd(r))) {
                                if (RemoveCandidate(bv, r) && --remaining < 1)
                                    return r;
                            }
                        }
                    }
                } else if (leaf->kind == 0xa) {
                    for (unsigned long bit = SbvNextEx((tagBV *)leaf->field_24, &pos); bit != (unsigned long)-1;
                         bit = SbvNextEx(0, &pos)) {
                        for (tagSYM *r = tls_113f4[bit].home; r; r = r->nextAlias) {
                            if (RemoveCandidate(bv, r) && --remaining < 1)
                                return r;
                        }
                    }
                }
            }
        }
        if (found) {
            found = 0;
            *out = point;
        }
        unsigned mask = (1u << t->kind) & 0xa0000;
        __assume(mask <= 0xa0000); // Keep the mask as a value (AND instead of TEST).
        if (mask)
            break;
    }
    unsigned long bit = SbvNext(bv);
    unsigned at = *out;
    tagBV **prefs = tls_f688;
    if (prefs && prefs[at]) {
        tagBV *pref = prefs[at];
        unsigned long first = bit;
        do {
            if (!SbvTestBit(pref, bit))
                return &tls_113f4[bit];
            bit = SbvNext(0);
        } while (bit != (unsigned long)-1);
        return &tls_113f4[first];
    }
    return &tls_113f4[bit];
}
