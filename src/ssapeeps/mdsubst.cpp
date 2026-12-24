#include "accessors.h"

extern const unsigned long RegAttrib[];

struct SsaUse { void *sym; class Tuple *use; };
struct SsaDefUses { unsigned count; unsigned capacity; SsaUse *list; };
extern __declspec(thread) SsaDefUses *tls_114cc;

struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[0x17];
    unsigned number;
};
class Tuple {
public:
    void *vtable;
    Tuple *next;                    // 4
    unsigned opcode;                // 8
    unsigned char kind;    // 0xc
    char pad[7];
    unsigned field_14;              // 0x14
    Tuple *prev;                    // 0x18
    char pad2[0xc];
    tagSYM *reg;                    // 0x28
    char pad3[4];
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
};

Tuple *__fastcall PpSsaFindDef(Tuple *use, Tuple **def);
int __fastcall PpSsaIsTailMergeCand(Tuple *a, Tuple *b);

CHECKED_READ(kind)
static __forceinline int inKindMask(unsigned char kind, int mask)
{
    int bits = (1u << kind) & mask;
    if (!bits)
        return 0;
    return bits;
}

// @ 0x10081ba0 forced 0,2,4,5,6,7,8,9,10,16,17,18,3~,11,14,12,13,15,1; swap 46; cse L10#7 off; reg t299 ecx
int __fastcall PpSsaMdSubstWorthIt(Tuple *t, Tuple *)
{
    Tuple *dst = t->dst;
    if (!dst)
        return 1;
    if ((inKindMask(Read_kind(dst), 6) || inKindMask(Read_kind(dst), 0x60))
        && !(dst->kind == 1 && dst->reg && dst->reg->kind == 1 && (RegAttrib[dst->reg->number] & 4))
        && dst->prev) {
        unsigned id = dst->field_14 >> 2;
        if (tls_114cc[id].count == 1) {
            Tuple *use = tls_114cc[id].list->use;
            if (use->opcode == 0x529) {
                // Suppress substitution only if every phi input is a tail-merge candidate.
                for (Tuple *src = use->src; src; src = src->next) {
                    Tuple *def;
                    if (!PpSsaIsTailMergeCand(t, PpSsaFindDef(src, &def)))
                        return 1;
                }
                return 0;
            }
        }
    }
    return 1;
}
