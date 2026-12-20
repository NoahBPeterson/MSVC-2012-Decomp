// Whether the registers that removing an instruction would free (the thread's extra-availability list) are what a
// recalculated value's uses need.
struct tagSYM {
    char pad_0[8];
    unsigned char kind;                             // 0x8
    char pad_9[3];
    unsigned id;                                    // 0xc
    char pad_10[0x14];
    int start;                                      // 0x24
    int length;                                     // 0x28
};
struct ExtraAvail {
    ExtraAvail *next;
    void *instr;                                    // 0x4
    tagSYM *reg;                                    // 0x8
};
// A symbol as one use of the tuple names it (the tuple's chain at 0x30).
struct TupUse {
    char pad_0[4];
    TupUse *next;                                   // 0x4
    char pad_8[4];
    unsigned char kind;                             // 0xc
    char pad_d[0x17];
    struct UseOwner *owner;                         // 0x24
    tagSYM *assigned;                               // 0x28
};
struct UseOwner {
    char pad_0[0x38];
    unsigned candidate;                             // 0x38
};
struct UseTuple {
    char pad_0[0x30];
    TupUse *uses;                                   // 0x30
};
struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;
    unsigned position;                              // 0x4
};
struct tagNCOLLIFETIME {
    char pad_0[0x14];
    tagNCOLTUPNUMLIST *defs;                        // 0x14
};
struct NColCandidate {
    char pad[0x5c];
};

extern __declspec(thread) NColCandidate *tls_f640; // one per candidate
extern __declspec(thread) UseTuple **tls_f654;     // the tuple at a position
extern __declspec(thread) ExtraAvail *tls_f6dc;    // registers that removing an instruction would free

tagSYM *NColGetPhysregAssignedAtAppear(unsigned, tagNCOLLIFETIME *);

static __forceinline int Overlaps(tagSYM *a, tagSYM *b)
{
    return a->length < b->start + b->length && b->length < a->start + a->length;
}

// @ 0x100c78d0 open 85% regalloc: the original keeps the symbol id in ebx across the inner loop and rebuilds it from the symbol when ebx is borrowed for the range test, restoring the thread block only on leaving the loop; ours reloads the block at once and spills the length. The body also stands after the return in the original (profile order)
int __fastcall NColRecalcUsesExtraReg(tagNCOLLIFETIME *life, unsigned position)
{
    ExtraAvail *extra = tls_f6dc;
    if (position == 0)
        position = life->defs->position;
    for (TupUse *use = tls_f654[position]->uses; use; use = use->next) {
        if (use->kind == 1) {
            tagSYM *reg = use->assigned ? use->assigned
                : NColGetPhysregAssignedAtAppear(position, (tagNCOLLIFETIME *)&tls_f640[use->owner->candidate]);
            if (reg && reg->kind == 1) {
                for (ExtraAvail *e = extra; e; e = e->next) {
                    if (reg->id == e->reg->id) {
                        if (reg == e->reg || Overlaps(reg, e->reg))
                            return 1;
                    }
                }
            }
        }
    }
    return 0;
}
