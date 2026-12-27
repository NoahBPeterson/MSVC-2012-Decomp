// Removing a chain of conditional then unconditional branches.
#include "context.h"
class Tuple;
#pragma pack(1)
struct S4 { char pad[4]; Tuple *field_4; };
struct S37 { char pad[0x37]; S4 *field_37; };
struct S24 { char pad[0x24]; S37 *field_24; };
#pragma pack()
class Tuple {
public:
    char pad0[4];
    Tuple *next;                // +4
    int opcode;                 // +8
    unsigned char kind;         // +0xc
    unsigned char flags;        // +0xd
    char pad_e[0x22];
    S24 *field_30;              // +0x30
    char pad34[8];
    int field_3c;               // +0x3c
    static int __fastcall HasBranchLabel(Tuple *);
};
void __fastcall FgRemoveBranch(Tuple *);
void __fastcall PogoTupCondToUncondBranch(Tuple *, int);

static __forceinline S4 *Owner(Tuple *t)
{
    S24 *block = t->field_30;
    __assume(block != 0);
    S37 *func = block->field_24;
    __assume(func != 0);
    return func->field_37;
}
// @ 0x100b34b0 forced 0,16,17,1,2,14,15,21,22,3,4,5,11,12,13,18,20,19/6,7,8,9,10
int __fastcall FgRemoveChainCondUncondBranches(Tuple *t)
{
    Tuple *s = t->next;
    while (s) {
        unsigned char k = s->kind;
        if (k == 0x1a)
            return 0;
        if (k == 0x11 && s->field_3c == 0) {
            unsigned long op = (unsigned long)s->opcode;
            if (op != 0x54d) {
                bool valid = true;
                if (op > 0x5bb)
                    valid = op >= 0x71d || op == 0x627 || op == 0x63f ||
                            op == 0x6ae || op == 0x6af;
                if (valid && Tuple::HasBranchLabel(s) && !(s->flags & 8) &&
                    Owner(t) == Owner(s)) {
                    if (tlsContext.profileMode)
                        PogoTupCondToUncondBranch(t, 0);
                    FgRemoveBranch(t);
                    return 1;
                }
            }
        }
        if (s->flags & 1)
            return 0;
        s = s->next;
    }
    return 0;
}
