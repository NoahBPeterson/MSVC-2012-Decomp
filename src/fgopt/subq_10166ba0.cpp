// @ 0x10166ba0 forced 0,2,3,4,5,7,1,6; conv ??A?$map@PAVTuple@@V?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@UDtorMapSorter@@V?$UTCPoolAllocator@$07U?$pair@PAVTuple@@V?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@@std@@@@@std@@QAEAAV?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@1@ABQAVTuple@@@Z align; shrinkwrap off; reg p eax
// Destructor grouping walk from fgopt.obj.
#include "tuple.h"
#include "pool.h"
#include <map>
#include <vector>

void *__fastcall GetCallFeSym(Tuple *);

struct DtorMapSorter {
    bool operator()(Tuple *a, Tuple *b) const;
};

typedef std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > DtorVec;
typedef std::map<Tuple *, DtorVec, DtorMapSorter, UTCPoolAllocator<8, std::pair<Tuple *, DtorVec> > > DtorMap;

// Its body tells the link that the address it is given is not kept.
__declspec(noinline) Tuple *__fastcall MatchDestructor(Tuple *t, Tuple *&out)
{
    if (t->opcode != 0x545)
        return 0;
    Tuple *p = t->prev;
    out = p;
    if (p->opcode == 0x50d)
        p = p->prev;
    else if (p->opcode != 0x591 || GetCallFeSym(p) == 0)
        return 0;
    Tuple *s = (Tuple *)p->src;
    if (!s || !s->next)
        return 0;
    Tuple *n = s->next;
    if (((1u << n->kind) & 6) == 0 || n->field_24 == 0)
        return 0;
    Tuple *b = (Tuple *)((Tuple **)n->field_24)[0x18 / 4];
    if (!b) return 0;
    Tuple *c = (Tuple *)b->src;
    if (((Tuple *)c)->kind != 3)
        return 0;
    b = (Tuple *)((Tuple **)n->field_24)[0x18 / 4];
    c = (Tuple *)b->src;
    if (c->kind != 7) return 0;
    Tuple *d = n->next;
    if (!d) return 0;
    void *db = ((Tuple **)d->field_24)[0x18 / 4];
    Tuple *dc = (Tuple *)((Tuple **)db)[0x30 / 4];
    if (dc->kind != 7) return 0;
    d = d->next;
    if (!d) return 0;
    db = ((Tuple **)d->field_24)[0x18 / 4];
    dc = (Tuple *)((Tuple **)db)[0x30 / 4];
    return dc->kind == 4 ? t : 0;
}

Tuple *__fastcall AddDestructorGroup(Tuple *t, DtorMap &map)
{
    Tuple *p = t->prev;
    if (p->opcode == 0x57c)
        p = p->prev;
    Tuple *d;
    do
    {
        d = MatchDestructor(p, p);
        if (!d)
            break;
        map[t].push_back(d);
        p = p->prev;
        if (p->opcode == 0x581)
            p = p->prev;
    } while (1);
    if (p->opcode == 0x57b)
        return p->prev;
    return p;
}
