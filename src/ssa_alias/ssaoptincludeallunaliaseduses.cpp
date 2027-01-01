// Notes the variables that are used although no definition reaches them.
#include "symbol.h"
#include "block.h"
#include "func.h"
#include "tuple.h"
#include "context.h"
static __forceinline bool IsKind(unsigned char kind, int wanted)
{
    unsigned char copy = kind;
    __assume(copy <= 0x7f);
    return copy == wanted;
}
struct tagPROBEINFO;
struct tagBV;
struct FLOWARC { FLOWARC *next; int field_4[2]; tagBLOCK *block; };
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;
// Whether the leaf is a temporary or a variable nothing else can reach.
static __forceinline bool IsTemp(Tuple *leaf)
{
    unsigned char kind = leaf->kind;
    if (NoCodeGenPass.value) {
        if (kind == 1)
            return true;
        return kind == 2 && leaf->sym->flags_44 & 4;
    }
    if (kind == 1)
        return true;
    if (kind == 2) {
        tagSYM *sym = leaf->sym;
        if (!sym->owner_sym->next && (sym->kind == 3 || sym->kind == 4 || sym->kind == 5 || sym->kind == 6)) {
            if (!(sym->flags & 2))
                return true;
            if (sym->flags_a & 0x80)
                return false;
            return true;
        }
    }
    return false;
}

void SbvSetBit(tagBV *, unsigned long);
// @ 0x101e5e20 forced frame align pad; reg _t$1 edi
void SsaOptIncludeAllUnaliasedUses(tagFUNC *func)
{
    for (tagBLOCK *block = func->blocks->head; block; block = block->next)
        for (Tuple *t = block->first->next; t != block->last; t = t->next) {
            if (!(t->flags & 1))
                continue;
            unsigned char kind = t->kind;
            if (kind == 0x15 && t->opcode == 0x555)
                continue;
            int opcode = t->opcode;
            if (opcode == 0x54e || opcode == 0x54c || opcode == 0x547 || opcode == 0x54d)
                continue;
            if (opcode != 0x577 && opcode != 0x574 && opcode != 0x58f && opcode != 0x583 && kind == 0x14
                && opcode != 0x571 && opcode != 0x56f && opcode != 0x573)
                continue;
            if (tlsContext.haveDead && IsKind(t->cseState, 0x12))
                continue;
            for (Tuple *leaf = t->src; leaf; leaf = leaf->next)
                if (IsTemp(leaf) && !leaf->prev)
                    SbvSetBit(tlsContext.undefined, leaf->sym->owner_sym->number);
        }
}
