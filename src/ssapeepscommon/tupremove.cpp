// build: ltcg /Ob1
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

// As in tuple/list_edits.cpp, the link drops the unused second argument.
__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

// A definition is removable only when all of its destinations can go away.
// A single use by opcode 0x577 is removed before the defining tuple itself.
static __forceinline bool CanRemoveDefinition(Tuple *def)
{
    if (Tuple::QuerySideEffectHelper(def, 1) || !PpSsaMdCanDelete(def))
        return false;
    for (Tuple *dst = def->dst; dst; dst = dst->next) {
        unsigned char kind = dst->kind;
        if (!((1u << (kind & 31)) & 6)) {
            // Keep the two operand class tests separate, as with an asserted accessor.
            __assume(dst != 0);
            if (!((1u << (kind & 31)) & 0x60))
                return false;
        }
        if (kind == KIND_REG && dst->reg && dst->reg->kind == 1 && (RegAttrib[dst->reg->number] & 4))
            return false;
        if (!dst->ud_link)
            return false;
        SsaDefUses &uses = tls_114cc[(unsigned)dst->field_14 >> 2];
        if (uses.count && (uses.count > 1 || uses.list->instruction->opcode != 0x577))
            return false;
    }
    return true;
}

// @ 0x100814e0 open 77% frame: missing the aligned stack frame and the out-of-line register check and single-use removal paths
void PpSsaTupRemove(Tuple *t)
{
    if (!tls_11cc4) {
        Tuple *dst = t->dst;
        if (dst && dst->kind == KIND_REG && dst->reg && dst->reg->kind == 1) {
            // This cold path traverses the destinations without unlinking the instruction.
            while (dst)
                dst = dst->next;
            return;
        }
    }
    Tuple *src;
    for (Tuple **link = &t->src; (src = *link) != 0; link = &src->next) {
        Tuple *operand;
        Tuple *def = PpSsaFindDef(src, &operand);
        if (!def)
            continue;
        unsigned id = (unsigned)operand->field_14 >> 2;
        SsaRemoveUse(id, link);
        if (tls_114cc[id].count || !CanRemoveDefinition(def))
            continue;
        for (Tuple *dst = def->dst; dst; dst = dst->next) {
            SsaDefUses &uses = tls_114cc[(unsigned)dst->field_14 >> 2];
            if (uses.count) {
                Tuple *user = uses.list->instruction;
                SsaRemoveAllUses(user);
                Tuple::Remove(user, 0);
            }
        }
        PpSsaTupRemove(def);
    }
    Tuple::Remove(t, 0);
}
