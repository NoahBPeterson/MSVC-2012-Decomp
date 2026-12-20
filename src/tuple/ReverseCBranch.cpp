// Reversing the condition of a conditional branch tuple.
extern __declspec(thread) char tls_8[];
extern const unsigned char TupCCReverse[];

class Tuple {
public:
    void *vtable;                                   // 0
    Tuple *next;                                    // 4
    unsigned opcode;                                // 8
    unsigned char kind, flags, field_e, condition;  // 0xc

    static void __fastcall ReverseCBranch(Tuple *t);
};

void __fastcall LoCorrectCBranch(Tuple *t, unsigned char cc);
void __fastcall PogoTupReverseCBranch(Tuple *t);

// @ 0x101863a0 open 64% partial: the original calls LoCorrectCBranch and PogoTupReverseCBranch and then jumps to the shared epilogue, this build tail-jumps (plain, /GS, ltcg with stand-in bodies, int returns all the same); the cc xor sequence also gets al/cl where the original has cl/dl
void __fastcall Tuple::ReverseCBranch(Tuple *t)
{
    // The thread's state block is reached through a pointer kept in a register (docs/codegen.md, "Thread-local state").
    char *state = tls_8;
    __assume(state != 0);
    if (*(int *)(state + 0x10734) == 0) {
        if (t->opcode >= 0x4f5) {
            unsigned char cc = t->condition;
            t->condition = cc ^ ((cc ^ TupCCReverse[cc & 0x1f]) & 0x1f);
        } else if (t->opcode > 0) {
            LoCorrectCBranch(t, TupCCReverse[t->condition & 0x1f]);
        }
    } else {
        PogoTupReverseCBranch(t);
    }
}
