// Turns the pointer arguments of the SSE load and store intrinsics into indirections.
#include "accessors.h"

struct tagSYM;
class Tuple;
class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};
extern TupleType g_103fa5e8;
typedef void (*Insertion)(Tuple *, Tuple *);

enum { KIND_CONST = 7, KIND_SYMSET = 0xb };        // Tuple::kind

class Tuple {
public:
    void *vtable;
    Tuple *next;                                   // 0x04
    int opcode;
    unsigned char kind;                            // 0x0c
    char field_d[3];
    TupleType type;                                // 0x10
    char field_14[8];
    unsigned scale : 4;                            // 0x1c, of an indirection: the logarithm of the index's factor
    unsigned memFlags : 28;
    int line;
    unsigned pasIndex;                             // 0x24, of a symbol set
    __int64 value;                                 // 0x28
    Tuple *src;                                    // 0x30
    Tuple *dst;                                    // 0x34

    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *MakeIndir(unsigned long, TupleType, tagSYM *base, long offset, Tuple *, Tuple *index,
                            unsigned pasIndex, unsigned char);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *dst, Tuple *, Insertion, Tuple *where);
    static Tuple *PrependDst(Tuple *, Tuple *);
    static void RemoveDst(Tuple *, Tuple *);
    static void RemoveSrc(Tuple *, Tuple *);
    static Tuple *ReplaceSrc(Tuple *, Tuple *old, Tuple *leaf);
    static Tuple *UnlinkSrc(Tuple *, Tuple *);
};

typedef unsigned short wchar16;
#define CGINTRIN_FILE ((const wchar16 *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\cgintrin.c")
void __declspec(noreturn) assert(const wchar16 *file, int line);
Tuple *LoForceOprToType(Tuple *, TupleType, Tuple *where);
Tuple *LoMakeTmpVarReg(TupleType);

static __forceinline Tuple *FindSymSet(Tuple *t)
{
    while (t && t->kind != KIND_SYMSET)
        t = t->next;
    return t;
}

// @ 0x10155900 forced 0,6,16,27,53,1,4,5,2,11,12,14,15,17,20,18,21,22,24,25,26,7,10,8,9,3,13,19,23/28,29,30,31,32,33,34,35,36,37,40,41,42,43,44,45,46,47,48,49,50,51,52,38,39; reg _instr$1 ebx; reg _factor edi; reg t811 edx; reg _pointer ecx; reg _index#1 edx; reg _index#2 ecx; reg t810 ecx; reg t809 eax
void CgiMMIntrinHandleIndirs(int, int flags, Tuple *instr, Tuple *call, int, Tuple **const)
{
    if (flags & 0x80) {
        Tuple *address = instr->src;
        Tuple *pas = FindSymSet(call->src->next);
        Tuple *base = LoMakeTmpVarReg(g_103fa5e8);
        Tuple::MakeUnary(0x13b, g_103fa5e8, base, LoForceOprToType(address, g_103fa5e8, instr), Tuple::InsertBefore,
                         instr);
        Tuple::ReplaceSrc(instr, address,
                          Tuple::MakeIndir(0x4fe, instr->type, 0, 0, base, 0, pas ? pas->pasIndex : 1, 0xff));
    } else if (flags & 0x100) {
        Tuple *address = instr->src->next;
        Tuple *pas = FindSymSet(call->src->next->next);
        Tuple *base = LoMakeTmpVarReg(g_103fa5e8);
        Tuple::MakeUnary(0x13b, g_103fa5e8, base, LoForceOprToType(address, g_103fa5e8, instr), Tuple::InsertBefore,
                         instr);
        Tuple::ReplaceSrc(instr, address,
                          Tuple::MakeIndir(0x4fe, instr->type, 0, 0, base, 0, pas ? pas->pasIndex : 1, 0xff));
    } else if (flags & 4) {
        Tuple *address = instr->src;
        Tuple *pas = FindSymSet(instr->dst);
        Tuple *base = LoMakeTmpVarReg(g_103fa5e8);
        Tuple::MakeUnary(0x13b, g_103fa5e8, base, LoForceOprToType(address, g_103fa5e8, instr), Tuple::InsertBefore,
                         instr);
        Tuple *memory = Tuple::MakeIndir(0x4fe, instr->type, 0, 0, base, 0, pas ? pas->pasIndex : 1, 0xff);
        if (pas)
            Tuple::RemoveDst(instr, pas);
        Tuple::RemoveSrc(instr, address);
        Tuple::PrependDst(instr, memory);
    } else if (flags & 0x400000) {
        Tuple *pointer;
        Tuple *index;
        Tuple *factor;
        if (flags & 0x200000) {
            pointer = instr->src;
            index = pointer->next;
            factor = index->next;
        } else {
            pointer = instr->src->next;
            index = pointer->next;
            factor = index->next->next;
        }
        Tuple *pas = FindSymSet(factor);
        Tuple *base = LoMakeTmpVarReg(g_103fa5e8);
        Tuple::MakeUnary(0x13b, g_103fa5e8, base, LoForceOprToType(pointer, g_103fa5e8, instr), Tuple::InsertBefore,
                         instr);
        Tuple::UnlinkSrc(instr, index);
        Tuple *memory = Tuple::MakeIndir(0x4ff, instr->type, 0, 0, base, index, pas ? pas->pasIndex : 1, 0xff);
        if (factor->kind != KIND_CONST)
            assert(CGINTRIN_FILE, 0x898);
        switch (factor->value) {
        case 1:
            break;
        case 2:
            memory->scale = 1;
            break;
        case 4:
            memory->scale = 2;
            break;
        case 8:
            memory->scale = 3;
            break;
        default:
            assert(CGINTRIN_FILE, 0x8a7);
        }
        Tuple::RemoveSrc(instr, factor);
        Tuple::ReplaceSrc(instr, pointer, memory);
    }
}
