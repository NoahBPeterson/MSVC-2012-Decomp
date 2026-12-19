// build: ltcg
// When an integer divide may be rewritten as a multiply/shift sequence, and
// the dispatch to the signed or unsigned rewrite.
//
// MsIntDivideOptimization is defined here as a stand-in with the callee's
// meaning, not its code (59 bytes, not matched: the original takes two
// absolute values as branches to cold blocks), because the whole-file link
// must see that it keeps edx alive: MsIntDivide relies on that when it keeps
// the tuple in edx across the call.

class TupleType {
public:
    unsigned bits;
};

class Tuple {
public:
    char pad0[4];                   // vtable
    Tuple *next;                    // +0x04
    char pad[0x10 - 0x08];
    TupleType type;                 // +0x10
    char pad2[0x28 - 0x14];
    int field_28;                   // +0x28
    int field_2c;                   // +0x2c
    Tuple *src;                     // +0x30
};

// The rewrite is possible when the divisor magnitude (src->next->field_28,
// with field_2c its flags) is not zero and not a power of two.
int __fastcall MsIntDivideOptimization(Tuple *t)
{
    Tuple *next = t->src->next;
    if ((next->field_28 | next->field_2c) == 0)
        return 0;
    int mag = next->field_28;
    if (mag < 0)
        mag = -mag;
    if (mag > 0) {
        if ((mag & (mag - 1)) == 0)
            return 0;
        return 1;
    }
    return 1;
}

void __fastcall MsSignedDivide(Tuple *);
void __fastcall MsUnsignedDivide(Tuple *);

// @ 0x10158390 open 94% inline: the original keeps the tuple in edx across the call (whole-program knowledge), so
// the stand-in callee is in the file; that same knowledge lets this build drop the xor eax, eax of the return-0
// block, which the original keeps and places cold
int __fastcall MsIntDivide(Tuple *t)
{
    if (!MsIntDivideOptimization(t))
        return 0;
    if ((t->type.bits & 0x1f000) == 0x1000)
        MsSignedDivide(t);
    else
        MsUnsignedDivide(t);
    return 1;
}
