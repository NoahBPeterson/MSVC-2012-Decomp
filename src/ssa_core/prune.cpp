// build: /EHs-c-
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

struct SsaUse { Tuple **link; Tuple *instruction; };
struct SsaDefUses { unsigned count, capacity; SsaUse *list; };
extern __declspec(thread) SsaDefUses *tls_114cc;

typedef std::list<Tuple *, UTCPoolAllocator<8, Tuple *> > TupleList;

// @ 0x1018a690 open 88% inline: the list allocator constructor inlines here, with a separate _Buynode0 call and one extra frame slot
void SsaPruneAliasedPhis(tagFUNC *func)
{
    TupleList work;
    for (tagBLOCK *block = *func->blocks; block; block = block->next) {
        Tuple *last = block->last;
        for (Tuple *t = block->first->next; t != last; ) {
            Tuple *next = t->next;
            if (t->opcode == 0x529) {
                t->field_24 = 0;
                if (SsaIsUselessAliasedPhi(t))
                    work.push_back(t);
            } else if (t->kind != 0x1a) {
                break;
            }
            t = next;
        }
    }

    while (!work.empty()) {
        Tuple *phi = work.front();
        work.pop_front();
        if (phi->field_24)
            continue;
        unsigned id = phi->field_34->field_14 >> 2;
        Tuple *replacement = 0;
        for (Tuple *src = phi->src; src; src = src->next) {
            if ((src->prev->field_14 >> 2) != id) {
                replacement = src->prev;
                break;
            }
        }

        // Rebuilding a use list may replace the entry at the current position.
        for (unsigned i = 0; i < tls_114cc[id].count; ) {
            SsaUse u = tls_114cc[id].list[i];
            if (u.instruction != phi) {
                SsaRemoveAllUses(u.instruction);
                (*u.link)->prev = replacement;
                if (u.instruction->opcode == 0x529 && !u.instruction->field_24 &&
                    SsaIsUselessAliasedPhi(u.instruction))
                    work.push_back(u.instruction);
                SsaAddAllUses(u.instruction);
            }
            if (tls_114cc[id].list[i].link == u.link)
                ++i;
        }
        phi->field_24 = 1;
    }

    // Delay unlinking until all dependent phis have been visited.
    for (tagBLOCK *block = *func->blocks; block; block = block->next) {
        Tuple *last = block->last;
        for (Tuple *t = block->first->next; t != last; ) {
            Tuple *next = t->next;
            if (t->opcode == 0x529) {
                if (t->field_24)
                    Tuple::RemoveEx(t);
            } else if (t->kind != 0x1a) {
                break;
            }
            t = next;
        }
    }
}
