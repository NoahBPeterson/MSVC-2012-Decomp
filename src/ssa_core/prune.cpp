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

static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

static __forceinline unsigned char IsDone(Tuple *t)
{
    unsigned char done = t->field_24;
    __assume(t != 0);
    return done;
}

// @ 0x1018a690 forced 0,1,7,2,5,8,9,10,29,30,3,6,32,35,37,38,31~,33,36,39,11,12,15,13,17,16,18,19,20,21,22,23,24,25,27,28,26,34,4,14; inline ??0?$_List_alloc@$0A@U?$_List_base_types@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@@std@@QAE@ABV?$UTCPoolAllocator@$07PAVTuple@@@@@Z no; conv ??0?$_List_alloc@$0A@U?$_List_base_types@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@@std@@QAE@ABV?$UTCPoolAllocator@$07PAVTuple@@@@@Z dead=1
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
            } else if (KindOf(t) != 0x1a) {
                break;
            }
            t = next;
        }
    }

    while (!work.empty()) {
        Tuple *phi = work.front();
        work.pop_front();
        if (IsDone(phi))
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
            Tuple **link = tls_114cc[id].list[i].link;
            Tuple *user = tls_114cc[id].list[i].instruction;
            if (user != phi) {
                SsaRemoveAllUses(user);
                (*link)->prev = replacement;
                if (user->opcode == 0x529 && !user->field_24 &&
                    SsaIsUselessAliasedPhi(user))
                    work.push_back(user);
                SsaAddAllUses(user);
            }
            if (tls_114cc[id].list[i].link == link)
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
