// Functions of sizeopt.obj and ssa_alias.obj: SzoInstrHiZero, SsaCmpOpLeafs, SsaDetermineRewrittenDef.
#include "tuple.h"
#include <intrin.h>

// The register attribute table: one entry per register number.
extern const unsigned long RegAttrib[];

// Symbols, as these functions see them.
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;             // 0x08
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    void *field_c;                  // 0x0c
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    unsigned field_20;              // 0x20
};

// Tables of the SSA rename state in the thread block; the symbol table is the third slot at 0x11480.
extern __declspec(thread) int *tls_11480[];

int __fastcall SzoLeafHiZero(Tuple *t);
Tuple *__fastcall SsaDeriveLvalDef(Tuple *t);

// A tuple's constant operand: field_28 and field_2c read as one 64-bit value.
struct TupleConst {
    char pad[0x28];
    __int64 value;
};

// The original reads these fields again at every use; the accessors keep the reads apart.
static __forceinline Tuple *NextOf(Tuple *t) { return *(Tuple *volatile *)&t->next; }
static __forceinline unsigned short SizeOf(Tuple *t) { return (unsigned short)t->type.bits & 0xfff; }
static __forceinline unsigned short SizeOfAgain(Tuple *t) { return *(volatile unsigned short *)&t->type.bits & 0xfff; }
static __forceinline int LowOf(Tuple *t) { return *(volatile int *)&t->field_28; }
static __forceinline unsigned char KindOf(Tuple *t) { unsigned char kind = t->kind; __assume(t != 0); return kind; }
static __forceinline __int64 ValueOf(Tuple *t)
{
    __int64 value = *(volatile __int64 *)&t->field_28;
    _ReadWriteBarrier();
    return value;
}

// How many high bits of the instruction's result are known to be zero.
// @ 0x10143670 forced 0,1,2,3,22,26,20,23,24,25,16,17,18,19,4,5,6,7,8,9,10,11,12,13,14,15/21; reg s419 eax; reg _kind$1 al
int __fastcall SzoInstrHiZero(Tuple *t)
{
    int n;
    switch (t->opcode) {
    case 0x514: {
        Tuple *s = t->src;
        int hi = SzoLeafHiZero(s);
        int size = (unsigned short)t->type.bits;
        __assume(size < 0x10000);
        if ((unsigned short)(size & 0xfff) <= SizeOfAgain(s)) {
            n = hi + ((size & 0xfff) - SizeOf(s)) * 8;
            if (n <= 0)
                n = 0;
        } else if ((s->type.bits & 0x1f000) == 0x2000 || hi > 0) {
            int added = ((size & 0xfff) - SizeOf(s)) * 8;
            __assume(added > 0);        // keeps the shift apart from the addition
            n = added + hi;
        } else {
            n = 0;
        }
        break;
    }
    case 0x531: {
        Tuple *s = t->src;
        int second = SzoLeafHiZero(s->next);
        int first = SzoLeafHiZero(s);
        if (first > second)
            n = SzoLeafHiZero(s);
        else
            n = SzoLeafHiZero(s->next);
        break;
    }
    case 0x532: {
        Tuple *s = t->src;
        int second = SzoLeafHiZero(s->next);
        int first = SzoLeafHiZero(s);
        if (first < second)
            n = SzoLeafHiZero(s);
        else
            n = SzoLeafHiZero(s->next);
        break;
    }
    case 0x537: {
        Tuple *s = t->src;
        n = SzoLeafHiZero(s);
        _ReadWriteBarrier();
        if (KindOf(NextOf(s)) == 7) {
            Tuple *count = NextOf(s);
            if (((TupleConst *)count)->value >= 0 && ValueOf(count) == LowOf(NextOf(s))) {
                if (n > 0 || (t->type.bits & 0x1f000) == 0x2000) {
                    n += LowOf(NextOf(s));
                    if (n > SizeOf(t) * 8)
                        n = SizeOf(t) * 8;
                }
            }
        }
        break;
    }
    default:
        n = 0;
    }
    return n;
}

int __fastcall SsaDetermineRewrittenDef(Tuple *t, Tuple *use, Tuple **defs, Tuple **out);

