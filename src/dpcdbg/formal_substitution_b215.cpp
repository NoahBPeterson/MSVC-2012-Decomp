// build: ltcg /EHs-c-
// dpcdbg.obj: which symbol stands for a formal parameter once the function it belongs to is inlined.
#include "containers_b215.h"

struct tagSYMBOL;
struct tagSYM;
tagSYM *__fastcall SSGetBESym(tagSYMBOL *);

// The formals and their substitutes, and the other way round.
typedef std::map<tagSYMBOL *, tagSYM *, std::less<tagSYMBOL *>,
                 UTCPoolAllocator<0, std::pair<tagSYMBOL *, tagSYM *> > > SubstituteMap;
typedef std::multimap<tagSYM *, tagSYMBOL *, std::less<tagSYM *>,
                      UTCPoolAllocator<0, std::pair<tagSYM *, tagSYMBOL *> > > FormalMap;
typedef std::vector<tagSYMBOL *, std::allocator<tagSYMBOL *> > FormalList;

struct ThreadState {
    char field_0[0x11590];
    SubstituteMap *substitutes;                     // +0x11590
    FormalMap *formals;                             // +0x11594
};
__declspec(thread) ThreadState tls_0;

// @ 0x10240160 forced counts entry=0 bi@65.0=0:0:0 bi@97.0=0:0:0 fill; speed off; frame align pad
void RecordFormalSubstitution(tagSYMBOL *formal, tagSYM *sym)
{
    if (!formal || !sym)
        return;
    if (!tls_0.substitutes)
        tls_0.substitutes = Allocate<0, SubstituteMap>();
    if (!tls_0.formals)
        tls_0.formals = Allocate<0, FormalMap>();
    SubstituteMap *substitutes = tls_0.substitutes;
    FormalMap *formals = tls_0.formals;
    if (substitutes->find(formal) != substitutes->end())
        return;

    // what stood for the formal's own symbol is now replaced by the new one
    tagSYM *old = SSGetBESym(formal);
    std::pair<FormalMap::iterator, FormalMap::iterator> range = formals->equal_range(old);
    FormalList moved;
    for (FormalMap::iterator it = range.first; it != range.second; ++it)
        moved.push_back(it->second);
    formals->erase(old);
    for (FormalList::iterator it = moved.begin(); it != moved.end(); ++it) {
        tagSYMBOL *other = *it;
        SubstituteMap::iterator found = substitutes->find(other);
        found->second = sym;
        formals->insert(std::make_pair(sym, other));
    }
    substitutes->insert(std::make_pair(formal, sym));
    formals->insert(std::make_pair(sym, formal));
}
