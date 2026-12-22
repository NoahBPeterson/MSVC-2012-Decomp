// build: ltcg
// @ 0x101a94c0 exact
#include "ssa.h"
#include <list>
#include "pool.h"

struct tagBLOCK {
    tagBLOCK *next;             // 0x00
    char field_4[0x18];         // 0x04
    Tuple *first;               // 0x1c
    Tuple *last;                // 0x20
};

struct tagFUNC {
    char field_0[8];
    tagBLOCK **blocks;          // 0x08
};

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
    for (tagBLOCK *block = *func->blocks; block; block = block->next) {
        for (Tuple *t = block->first->next; t != block->last; t = t->next) {
            t->field_24 = 0;
            if (t->opcode == 0x529 && t->kind == 0x1a && SsaIsUselessAliasedPhi(t))
                work.push_back(t);
        }
    }

    // Drain the worklist, rewiring the source of each removed phi.
    while (!work.empty()) {
        Tuple *phi = work.front();
        work.pop_front();
        if (phi->field_24)
            continue;
        phi->field_24 = 1;

        Tuple *src = phi->src;
        unsigned id = phi->field_34->field_14 >> 2;
        Tuple *newSrc = 0;
        if (src) {
            unsigned sid = src->prev->field_14 >> 2;
            if (sid != id) {
                newSrc = src->prev;
                SsaRemoveAllUses(src);
                src->prev->next = newSrc;
            }
            src = src->next;
        }
        while (src) {
            unsigned sid = src->prev->field_14 >> 2;
            if (sid != id) {
                if (!newSrc)
                    newSrc = src->prev;
                else if (newSrc->prev->field_14 >> 2 != sid) {
                    Tuple *phiDef = newSrc->prev;
                    if (phiDef->opcode == 0x529 && !phiDef->field_24 &&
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

// A pair recorded while walking a copy chain: the tuple to fix and the use that led to it.
struct SymList {
    SymList *next;              // 0x00
    Tuple *first;               // 0x04
    Tuple *second;              // 0x08
};

extern "C" SymList *__fastcall MscListNew(unsigned pool, SymList **head);
extern "C" void __fastcall freemem(unsigned pool);
extern "C" void __fastcall Remove(Tuple *t);
extern int RegAttrib[];
extern __declspec(thread) struct PruneState {
    char field_0[8];
    int flag_114c0;
} *tls_pruneState;

void __fastcall SsaClearPhiVisited(tagFUNC *func);

void __fastcall SsaPrunePhis(tagFUNC *func);
