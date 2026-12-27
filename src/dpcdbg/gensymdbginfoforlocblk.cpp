// Writes the debug records of the symbols of a lexical block.
#include <map>
#include "pool.h"
#include "context.h"
struct tagSYMBOL { char field_0[4]; unsigned char *name; char field_8[0x2c]; unsigned char storage; };
struct tagSYM { int field_0; tagSYMBOL *symbol; unsigned char kind; };
struct SymLink { SymLink *next; tagSYMBOL *sym; };
struct tagLOCBLK { int field_0; SymLink *syms; };
class GroupSharedSymMap {
public:
    tagSYM *FindGroupSharedSym(unsigned char *);
};
struct callStubInfo { char field_0[0x78]; GroupSharedSymMap *groupShared; };
callStubInfo *__fastcall sub_102342d0();
tagSYM *__fastcall SSGetBESym(tagSYMBOL *);
typedef std::map<unsigned, long, std::less<unsigned>,
                 UTCPoolAllocator<8, std::pair<unsigned, long> > > SymMap;
typedef SymMap::const_iterator SymIterator;
template <> bool SymIterator::operator!=(const SymIterator &) const;
namespace DebugInfoClasses {
struct DPCDebugSSymbols { void db_typedef(tagSYMBOL *, unsigned long); };
class CDPCDbgInfoGenerator {
    char field_4[0x3c];
    DPCDebugSSymbols *dpcSymbols;
    unsigned long GetCrossScopeTI(tagSYMBOL *, tagLOCBLK *);
    void GenerateSymbolRecord(tagSYMBOL *, tagSYM *, tagLOCBLK *, bool, bool);
protected:
    virtual void GenSymDbgInfoForLocBlk(tagLOCBLK *);
};
// @ 0x1023e9b0 forced 0,1,2,3,4,5,6,7,9,10,11,12,8,13,14,15,16,17; frame align on
void CDPCDbgInfoGenerator::GenSymDbgInfoForLocBlk(tagLOCBLK *blk)
{
    for (SymLink *l = blk->syms; l; l = l->next) {
        tagSYMBOL *sym = l->sym;
        unsigned key = (unsigned)sym;
        if (sym->storage == 0xb) {
            if (sym->name)
                dpcSymbols->db_typedef(sym, GetCrossScopeTI(sym, blk));
            continue;
        }
        tagSYM *bs = SSGetBESym(sym);
        bool unnamed = sym->name == 0;
        if (!bs && !unnamed)
            bs = sub_102342d0()->groupShared->FindGroupSharedSym(sym->name);
        bool mapped = false;
        if (bs)
            sym = bs->symbol;
        else if (SymMap *map = ((SymMap *&)tlsContext.substitutes)) {
            SymMap::iterator it = map->find(key);
            if (it != map->end() && ((tagSYM *)it->second)->kind != 0x10) {
                bs = (tagSYM *)it->second;
                mapped = true;
            }
        }
        GenerateSymbolRecord(sym, bs, blk, mapped, unnamed);
    }
}
}
