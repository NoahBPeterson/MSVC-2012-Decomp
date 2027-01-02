// build: ltcg
// @ 0x101a94c0 exact
#include "func.h"
#include "block.h"
#include "ssa.h"
#include <list>
#include "pool.h"

void __fastcall SsaRemoveAllUses(Tuple *t);
void __fastcall SsaAddAllUses(Tuple *t);

// A phi whose sources all carry the same value is useless: it can be replaced by that value.
extern bool __fastcall SsaIsUselessAliasedPhi(Tuple *t);

typedef std::list<Tuple *, UTCPoolAllocator<33, Tuple *> > TupleList;

// cold block; the original also uses one eagerly built list with EH_prolog, while this build needs two guarded lists.
void __fastcall SsaPruneAliasedPhis(tagFUNC *func)
{
    TupleList work;
    TupleList pending;

    // Seed: reset the visited bit on every phi and collect the useless aliased ones.
    for (tagBLOCK *block = *func->blocks_block; block; block = block->next) {
        for (Tuple *t = block->first->next; t != block->last; t = t->next) {
            t->field_24b = 0;
            if (t->opcode_u32 == 0x529 && t->kind == 0x1a && SsaIsUselessAliasedPhi(t))
                work.push_back(t);
        }
    }

    // Drain the worklist, rewiring the source of each removed phi.
    while (!work.empty()) {
        Tuple *phi = work.front();
        work.pop_front();
        if (phi->field_24b)
            continue;
        phi->field_24b = 1;

        Tuple *src = phi->src;
        unsigned id = phi->dst->ssaBits >> 2;
        Tuple *newSrc = 0;
        if (src) {
            unsigned sid = src->prev->ssaBits >> 2;
            if (sid != id) {
                newSrc = src->prev;
                SsaRemoveAllUses(src);
                src->prev->next = newSrc;
            }
            src = src->next;
        }
        while (src) {
            unsigned sid = src->prev->ssaBits >> 2;
            if (sid != id) {
                if (!newSrc)
                    newSrc = src->prev;
                else if (newSrc->prev->ssaBits >> 2 != sid) {
                    Tuple *phiDef = newSrc->prev;
                    if (phiDef->opcode_u32 == 0x529 && !phiDef->field_24b &&
                        SsaIsUselessAliasedPhi(phiDef)) {
                        pending.push_back(phiDef);
                        SsaAddAllUses(phiDef);
                    }
                }
            }
            src = src->next;
        }
        Tuple::RemoveEx(phi);
        while (!pending.empty()) {
            work.push_back(pending.front());
            pending.pop_front();
        }
    }
    work.clear();
}

