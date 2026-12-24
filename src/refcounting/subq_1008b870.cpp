// build: ltcg /Ob1 /EHs-c-
#include "tuple.h"
#include "pool.h"
#include <map>

struct tagSYM {
    char field_0[8];
    unsigned char kind;     // 8
    char field_9[11];
    int lifetime;           // 0x14
    Tuple *definition;      // 0x18
};
struct RefList {
    RefList *next;
    Tuple *instruction;
};
struct RefLifetimeInfo {
    Tuple *operand;         // 0
    char field_4[4];
    RefList *definitions;   // 8
    char field_c[0xc];
    unsigned char field_18; // 0x18
};
typedef UTCPoolAllocator<8, std::pair<int, RefLifetimeInfo *> > LifetimeAllocator;
typedef std::map<int, RefLifetimeInfo *, std::less<int>, LifetimeAllocator> LifetimeMap;
template<> RefLifetimeInfo *&LifetimeMap::operator[](const int &);

struct tagBLOCK { char field_0[0x1c]; Tuple *marker; };
struct tagGRAPH { tagBLOCK *first; };
struct tagFUNC { char field_0[8]; tagGRAPH *graph; };

class RefCounting {
    LifetimeMap lifetimes;
    bool FixupLifetimes(tagFUNC *func);
    void FixupInlineReturn(Tuple *, Tuple *);
    void CreateRefLifetime(Tuple *, Tuple *);
    Tuple *IsBirthedByCall(Tuple *);
    Tuple *DefinedByRefBirth(Tuple *);
};

// The next two bodies stand in lifetimes.cpp and call_birth.cpp. They are here because the linked caller knows that
// neither reads `this` and that DefinedByRefBirth keeps edx.
__declspec(noinline) Tuple *RefCounting::DefinedByRefBirth(Tuple *operand)
{
    if (!operand->prev)
        return 0;
    Tuple *instr = operand->prev->prev;
    if (instr->opcode == 0x510 && instr->src->prev)
        instr = instr->src->prev->prev;
    return instr->opcode == 0x520 ? instr : 0;
}

unsigned char get_isRefPtr(Tuple *);

__declspec(noinline) Tuple *RefCounting::IsBirthedByCall(Tuple *leaf)
{
    do {
        Tuple *def = leaf->prev;
        if (!def)
            return 0;
        if ((leaf->field_14 & 3) == 1)
            return 0;
        def = def->prev;
        if (def->kind == 0xe) {
            Tuple *dst = def->dst;
            if (((1u << dst->kind) & 6) && dst->sym->definition) {
                Tuple *use = Tuple::FindUse(def, 0);
                if (use->opcode == 0x510)
                    dst = use->dst;
            }
            return get_isRefPtr(dst) ? def : 0;
        }
        if (def->opcode != 0x510)
            break;
        leaf = def->src;
        if (leaf->next)
            break;
    } while (!((1u << leaf->kind) & 0xe) || leaf->sym->kind == 2 || !leaf->sym->lifetime);
    return 0;
}

static __forceinline bool HasLifetime(Tuple *t)
{
    unsigned mask = (1u << t->kind) & 0xe;
    __assume(mask <= 0xe);
    return mask && t->sym->kind != 2 && t->sym->lifetime;
}

static __forceinline int LifetimeOf(Tuple *t)
{
    unsigned mask = (1u << t->kind) & 0xe;
    __assume(mask <= 0xe);
    if (!mask)
        return 0;
    return t->sym->lifetime;
}

static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(kind < 0x80);
    return kind;
}

// @ 0x1008b870 open 77%
bool RefCounting::FixupLifetimes(tagFUNC *func)
{
    for (Tuple *t = func->graph->first->marker; t; t = t->next) {
        if (!(t->flags & 1) || t->opcode != 0x510)
            continue;
        Tuple *dst = t->dst;
        if (!HasLifetime(dst))
            continue;
        RefLifetimeInfo *info = lifetimes[LifetimeOf(dst)];
        Tuple *src = t->src;
        if (info->definitions) {
            info->field_18 = 1;
            return false;
        }
        if (KindOf(src) == 7 || !src->prev) {
            CreateRefLifetime(t, dst);
            continue;
        }
        Tuple *birth = IsBirthedByCall(src);
        if (birth) {
            FixupInlineReturn(birth, dst);
            continue;
        }
        Tuple *def = src->prev->prev;
        if (def->opcode == 0x529) {
            // A phi: every source has to come from the birth of a reference.
            Tuple *p = def->src;
            Tuple *q = p;
            for (; q; q = q->next)
                if (!DefinedByRefBirth(q))
                    break;
            if (q) {
                CreateRefLifetime(def, dst);
            } else {
                for (; p; p = p->next)
                    FixupInlineReturn(DefinedByRefBirth(p), dst);
            }
        } else {
            birth = DefinedByRefBirth(src);
            if (birth)
                FixupInlineReturn(birth, dst);
            else
                CreateRefLifetime(def, dst);
        }
    }
    return true;
}
