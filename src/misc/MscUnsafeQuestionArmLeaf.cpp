// Is this leaf unsafe to speculate as an arm of a question?
#include "tuple.h"

extern __declspec(thread) int tls_123f4;
extern __declspec(thread) int tls_dce0;

// The words of a symbol and its link that this function reads.
struct ArmSymLink { int field_0; int field_4; };
struct ArmSym {
    int field_0, field_4;
    unsigned char field_8;
    unsigned char pad[3];
    ArmSymLink *link;
};

// @ 0x10113340 open 87% schedule: block order follows the profile and the original keeps the tls base in edx (ours loads it into ecx after mov esi,ecx)
unsigned char __fastcall MscUnsafeQuestionArmLeaf(Tuple *t)
{
    if (tls_123f4 && ((t->flags & 0x80) || t->type.BaseType() == 6 || t->type.BaseType() == 7))
        return 1;
    unsigned char kind = t->kind;
    if (kind <= 4) {
        if (tls_dce0) {
            if (kind == 1 || kind == 2) {
                ArmSym *s = (ArmSym *)t->sym;
                if (s->link->field_4 && s->field_8 == 4)
                    return 1;
            }
        }
        return (t->operandFlags >> 8) & 1;
    }
    if (kind <= 6) {
        // the original tests the second byte of field_3c
        return Tuple::QuerySideEffectHelper(t, 1) || !(((unsigned char *)&t->field_3c)[1] & 1);
    }
    return 0;
}
