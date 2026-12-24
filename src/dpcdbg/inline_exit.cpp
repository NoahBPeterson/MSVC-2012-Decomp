// build: ltcg
// dpcdbg.obj: the debug marker at the exit of an inlined function.
struct tagBLOCK;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;                                     // +8
    unsigned char kind;                             // +0xc
    unsigned char flags;                            // +0xd
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;                                    // +0x18
    tagBLOCK *block;
    unsigned short line;                            // +0x20
    unsigned short field_22;
    int field_24, field_28, field_2c;
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    static Tuple *FindPrevInstr(Tuple *);
    static void Unlink(Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeIntrinsic(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, Tuple *, unsigned short, void (*)(Tuple *, Tuple *), Tuple *);
};
struct ThreadState {
    char field_0[0xdcbc];
    unsigned field_dcbc;                            // the line of the tuples being made
    unsigned field_dcc0;                            // a saved copy of it
};
__declspec(thread) ThreadState tls_0;
extern TupleType g_103fa5a8;
#include "accessors.h"
CHECKED_READ(line)

// The whole-program link knows that this leaves edx and memory alone: the caller keeps the line in dx over the call.
__declspec(noinline) Tuple *Tuple::FindPrevInstr(Tuple *t)
{
    for (t = t->prev; t; t = t->prev)
        if (t->flags & 1)
            return t;
    return 0;
}

// @ 0x1023e3e0 forced conv ?MakeIntrinsic@Tuple@@SIPAV1@KVTupleType@@PAV1@1111GP6IX11@Z1@Z dead=0; speed off; counts entry=0 bi@29.0=0:0:0 bi@101.0=0:0:0 fill; reg t363 ecx; reg k0 edx
void DebugProcessInlineFunctionExit(Tuple *exit)
{
    if (!Read_line(exit))
        return;
    Tuple *prev = Tuple::FindPrevInstr(exit);
    if (prev && Read_line(prev) == Read_line(exit))
        return;
    Tuple *where = exit;
    for (Tuple *t = exit->prev; t; ) {
        Tuple *next = t->prev;
        if (t->flags & 1) {
            if (t->kind != 0x11 || t->field_3c != 0)
                break;
            unsigned op = t->opcode;
            // a conditional branch (the opcode is read again for the upper bound, as in the branch heuristics)
            if (op == 0x54d || (op > 0x5bb && (unsigned)t->opcode < 0x71d && op != 0x627 && op != 0x63f && op != 0x6ae && op != 0x6af))
                break;
        }
        if (t->kind == 0x16 && t->opcode == 0x599 && Read_line(t) == Read_line(exit)) {
            Tuple::Unlink(t);
            Tuple::InsertBefore(where, t);
            where = t;
            break;
        }
        t = next;
    }
    while (where->prev && where->prev->kind == 0x16 && where->prev->opcode == 0x599)
        where = where->prev;
    tls_0.field_dcc0 = tls_0.field_dcbc;
    tls_0.field_dcbc = Read_line(exit);
    Tuple::MakeIntrinsic(0, g_103fa5a8, 0, 0, 0, 0, 0, 0x992, Tuple::InsertBefore, where);
    tls_0.field_dcbc = tls_0.field_dcc0;
}
