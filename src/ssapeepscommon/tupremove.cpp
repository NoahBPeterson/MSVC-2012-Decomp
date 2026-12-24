#include "tuple.h"

struct SsaUse {
    Tuple **link;
    Tuple *instruction;
};
struct SsaDefUses {
    unsigned count;
    unsigned capacity;
    SsaUse *list;
};
extern __declspec(thread) SsaDefUses *tls_114cc;
void SsaRemoveAllUses(Tuple *);

extern __declspec(thread) int tls_11cc4;
extern const unsigned long RegAttrib[];

struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[0x20 - 9];
    unsigned number;
};

void SsaRemoveUse(unsigned, Tuple **);
int PpSsaMdCanDelete(Tuple *);
Tuple *PpSsaFindDef(Tuple *, Tuple **);

#define USES(leaf) tls_114cc[(unsigned)(leaf)->field_14 >> 2]

// The operand class tests. The mask in an int whose value is asserted keeps them two separate tests: a plain
// `(1 << kind) & 6 || (1 << kind) & 0x60` becomes one test of 0x66.
static __forceinline int IsRegClass(unsigned char k) { int r = (1u << k) & 6; __assume(r >= 0); return r; }
static __forceinline int IsMemRef(unsigned char k) { int r = (1ul << k) & 0x60; __assume(r >= 0); return r; }

// A definition is removable only when all of its destinations can go away.
// A single use by opcode 0x577 is removed before the defining tuple itself.
static __forceinline bool CanRemoveDefinition(Tuple *def)
{
    if (Tuple::QuerySideEffectHelper(def, 1) || !PpSsaMdCanDelete(def))
        return false;
    for (Tuple *dst = def->dst; dst; dst = dst->next) {
        unsigned char kind = dst->kind;
        if (!IsRegClass(kind) && !IsMemRef(dst->kind))
            return false;
        if (kind == KIND_REG && dst->reg && dst->reg->kind == 1 && (RegAttrib[dst->reg->number] & 4))
            return false;
        if (!dst->ud_link)
            return false;
        if (USES(dst).count && (USES(dst).count > 1 || USES(dst).list->instruction->opcode != 0x577))
            return false;
    }
    return true;
}

// @ 0x100814e0 forced 0,9,10,32,33,34,35,11,12,13,14,15,16,18,19,20,21,22,23,26,27,29,30,31,24,25/1,2,3,4,5,6,7,8,17,28; speed off; frame align on; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; prio _def$1 first; reg _def$1 ebx; reg t477 ecx; reg t493 ecx; reg t491 ecx; reg _d$1 ecx; cse L22#7 off; cse L19#28 off; swap 116; swap 123
void PpSsaTupRemove(Tuple *t)
{
    if (!tls_11cc4) {
        Tuple *dst = t->dst;
        if (dst && dst->kind == KIND_REG && dst->reg && dst->reg->kind == 1) {
            // This cold path traverses the destinations without unlinking the instruction.
            for (Tuple *d = t->dst; d; d = d->next)
                ;
            return;
        }
    }
    Tuple **link = &t->src;
    Tuple *src = *link;
    if (src) do {
        Tuple *operand;
        Tuple *def = PpSsaFindDef(src, &operand);
        if (def) {
            unsigned id = (unsigned)operand->field_14 >> 2;
            SsaRemoveUse(id, link);
            if (!tls_114cc[id].count && CanRemoveDefinition(def)) {
                for (Tuple *dst = def->dst; dst; dst = dst->next) {
                    if (USES(dst).count) {
                        Tuple *user = USES(dst).list->instruction;
                        SsaRemoveAllUses(user);
                        Tuple::Remove(user, 0);
                    }
                }
                PpSsaTupRemove(def);
            }
        }
        link = &src->next;
        src = *link;
    } while (src);
    Tuple::Remove(t, 0);
}
