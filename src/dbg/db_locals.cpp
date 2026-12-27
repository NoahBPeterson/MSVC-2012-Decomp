// build: /GS /Zc:wchar_t-
// The local variables of the lexical blocks (dbg.obj).
#define _HAS_EXCEPTIONS 0
#include "pool.h"
#include <set>
#include "context.h"

struct tagSYMBOL;

struct LocalSymbol {
    LocalSymbol *next;                           // 0x0
    tagSYMBOL *symbol;                           // 0x4
};
struct tagLOCBLK {
    short level;                                 // 0x0
    LocalSymbol *locals;                         // 0x4
    int field_8;
    tagLOCBLK *next;                             // 0xc
    void *code;                                  // 0x10
};
typedef std::set<tagLOCBLK *, std::less<tagLOCBLK *>, UTCPoolAllocator<0, tagLOCBLK *> > LocBlkSet;
namespace std {
// Both are functions of their own in the original.
template<> LocBlkSet::const_iterator
_Tree<_Tset_traits<tagLOCBLK *, less<tagLOCBLK *>, UTCPoolAllocator<0, tagLOCBLK *>, false> >::find(tagLOCBLK *const &);
template<> bool _Tree_const_iterator<_Tree_val<_Tree_simple_types<tagLOCBLK *> > >::operator!=(
    const _Tree_const_iterator<_Tree_val<_Tree_simple_types<tagLOCBLK *> > > &) const;
}

struct RegionInfo {
    char pad_0[0x54];
    LocBlkSet *parentBlocks;                     // 0x54
};
struct tagFUNC {
    char pad_0[0x2c];
    RegionInfo *regions;                         // 0x2c
    char pad_30[0xe4 - 0x30];
    unsigned flags_e4;                           // 0xe4
};

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
// The iterator is a local, so that end() is read after the search.
static __forceinline bool Contains(LocBlkSet *set, tagLOCBLK *const &block)
{
    LocBlkSet::const_iterator found = set->find(block);
    return found != set->end();
}

int LexicalBlockFindBinaryLocationByFunction(tagLOCBLK *block, tagSYMBOL *function, unsigned long *start, unsigned long *end);

// Read this way the block is loaded again at each of these places, as in the original (docs/codegen.md, *Reading fields*).
static __forceinline tagLOCBLK *CurrentBlock()
{
    CContext &state = tlsContext;
    __assume(&state != 0);
    return state.lineBase;
}

namespace DebugInfoClasses {
class DebugSSymbols {
public:
    void db_symbol(tagSYMBOL *symbol, bool outermost);
private:
    int db_locals(tagSYMBOL *function, int count);
    void db_blockstart(tagSYMBOL *function, long start, long length);
    void db_blockend();
};

// Writes the locals of the current block and of the blocks inside it; returns how many are written so far.
// @ 0x100feab0 forced 0,2,5,6,7,8,9,16,17,18,20,33,34,35,36,11,12,13,21,22,23,24,26,27,28,29,30,31,32,10,15,3,4,19,14,1/25; frame align pad
int DebugSSymbols::db_locals(tagSYMBOL *function, int count)
{
    if (!CurrentBlock())
        return count;
    int whole = tlsContext.optimizing && !FWvmSafe.value;
    int outer = CurrentBlock()->level;
    // A guarded do-while, because the two tests differ in the original: the first shares the read of `outer`, the last one
    // reads the variable itself. A plain while gave the same kind of read for both.
    if (CurrentBlock()) do {
        if (CurrentBlock()->level < outer)
            break;
        unsigned long start, end;
        int opened;
        if (whole || LexicalBlockFindBinaryLocationByFunction(CurrentBlock(), function, &start, &end)) {
            if (tlsContext.lineBase->locals && tlsContext.lineBase->level > 2 && !whole) {
                opened = 1;
                db_blockstart(function, start, end - start);
            } else if (!tlsContext.lineBase->code) {
                opened = 0;
            } else {
                tlsContext.lineBase = tlsContext.lineBase->next;
                continue;
            }
        } else if (CurrentBlock()->locals && (tlsContext.func->flags_e4 & 0x80000)
                   && Contains(tlsContext.func->regions->parentBlocks, tlsContext.lineBase)) {
            opened = 0;
        } else {
            tlsContext.lineBase = tlsContext.lineBase->next;
            continue;
        }
        int level = tlsContext.lineBase->level;
        for (LocalSymbol *local = tlsContext.lineBase->locals; local; local = local->next) {
            if (count >= 500 && (tlsContext.func->flags_e4 & 0x80000))
                break;
            ++count;
            bool outermost = level == 1;
            __assume(outermost <= 1);            // a guess: it keeps the flag a byte in a slot, where c2 else widens it in eax
            db_symbol(local->symbol, outermost);
        }
        tlsContext.lineBase = tlsContext.lineBase->next;
        if (tlsContext.lineBase && level < tlsContext.lineBase->level)
            count = db_locals(function, count);
        if (opened)
            db_blockend();
    } while (tlsContext.lineBase);
    return count;
}
}
