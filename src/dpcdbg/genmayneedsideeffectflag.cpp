// Marks the symbols of the lexical blocks of a function that may need the side-effect flag in the debug information.
#include <map>
#include "pool.h"
struct tagSYMBOL { char field_0[4]; unsigned char *name; };
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;                              // +4
    unsigned char kind;                             // +8
    char field_9[3];
    tagSYM *primary;                                // +0xc
    char field_10[0x40];
    unsigned char flags;                            // +0x50
};
struct SymLink { SymLink *next; tagSYMBOL *sym; };
struct ScopeInfo { int field_0; tagSYMBOL *function; };
struct tagLOCBLK {
    int field_0;
    SymLink *syms;                                  // +4
    char field_8[4];
    tagLOCBLK *next;                                // +0xc
    ScopeInfo *inlinee;                             // +0x10
};
struct tagFUNC { char field_0[0x28]; tagLOCBLK *blocks; };
int IsDPDebugCodegen();
bool sub_10240400(tagSYMBOL *symbol);
tagSYM *__fastcall SSGetBESym(tagSYMBOL *);
typedef std::map<unsigned, long, std::less<unsigned>,
                 UTCPoolAllocator<8, std::pair<unsigned, long> > > SymMap;
typedef SymMap::const_iterator SymIterator;
template <> bool SymIterator::operator!=(const SymIterator &) const;
extern __declspec(thread) SymMap *tls_11590;

// @ 0x1023e8a0 open 92% regalloc: the original spills the symbol to a slot of its own and lets the end iterator share the slot of the key; here the symbol is reloaded from the key
void GenMayNeedSideEffectFlag(tagFUNC *func)
{
    if (!IsDPDebugCodegen())
        return;
    for (tagLOCBLK *blk = func->blocks; blk; blk = blk->next) {
        if (!blk->syms)
            continue;
        int userCode = 1;
        if (blk->inlinee && sub_10240400(blk->inlinee->function))
            userCode = 0;
        for (SymLink *l = blk->syms; l; l = l->next) {
            tagSYMBOL *sym = l->sym;
            unsigned key = (unsigned)sym;
            tagSYM *bs = SSGetBESym(sym);
            if (!bs) {
                if (SymMap *map = tls_11590) {
                    SymMap::iterator it = map->find(key);
                    if (it != map->end() && ((tagSYM *)it->second)->kind != 0x10)
                        bs = (tagSYM *)it->second;
                }
            }
            if (!bs)
                continue;
            int isPrimary = bs == bs->primary && (bs->flags & 8);
            if ((sym->name || isPrimary) && (userCode || isPrimary))
                bs->primary->flags |= 0x20;
        }
    }
}
