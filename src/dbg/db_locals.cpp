// build: /GS /Zc:wchar_t-
// The local variables of the lexical blocks (dbg.obj).
#define _HAS_EXCEPTIONS 0
#include "pool.h"
#include <set>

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

// The thread's data from offset 8 on.
struct ThreadState {
    char field_0[0xdbd4 - 8];
    tagLOCBLK *block;                            // 0xdbd4: the block being written
    char field_dbd8[0xf4];
    tagFUNC *function;                           // 0xdccc: the function being compiled
    char field_dcd0[0x24];
    int globalOpt;                               // 0xdcf4
};
extern __declspec(thread) ThreadState tls_8;
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
extern int FWvmSafe;
int LexicalBlockFindBinaryLocationByFunction(tagLOCBLK *block, tagSYMBOL *function, unsigned long *start, unsigned long *end);

// Read this way the block is loaded again at each of these places, as in the original.
static __forceinline tagLOCBLK *CurrentBlock() { __assume(&tls_8 != 0); return tls_8.block; }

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
// @ 0x100feab0 open 84% regalloc: the original has the thread block in edi and count in esi all through, and computes the address of the current block again with lea ebx in each part that writes it; ours keeps that address in one register (with the thread block and count forced first in order it is computed again too, in edx). Also: 8 more bytes of frame, locals and opened in slots of their own, end() inlined although a guessed profile makes ours call it. Tried: guessed counts by random search (4,000 builds), speed off, priorities, fit
int DebugSSymbols::db_locals(tagSYMBOL *function, int count)
{
    if (!CurrentBlock())
        return count;
    int whole = tls_8.globalOpt && !FWvmSafe;
    _ReadWriteBarrier();                         // the original reads the block again here and at the loop's start
    int outer = CurrentBlock()->level;
    while (tls_8.block) {
        _ReadWriteBarrier();
        if (CurrentBlock()->level < outer)
            break;
        unsigned long start, end;
        int opened;
        if (whole || LexicalBlockFindBinaryLocationByFunction(CurrentBlock(), function, &start, &end)) {
            if (tls_8.block->locals && tls_8.block->level > 2 && !whole) {
                opened = 1;
                db_blockstart(function, start, end - start);
            } else if (!tls_8.block->code) {
                opened = 0;
            } else {
                tls_8.block = tls_8.block->next;
                continue;
            }
        } else if (CurrentBlock()->locals && (tls_8.function->flags_e4 & 0x80000)) {
            LocBlkSet *parents = tls_8.function->regions->parentBlocks;
            LocBlkSet::const_iterator found = parents->find(tls_8.block);
            if (found != parents->end()) {
                opened = 0;
            } else {
                tls_8.block = tls_8.block->next;
                continue;
            }
        } else {
            tls_8.block = tls_8.block->next;
            continue;
        }
        int level = tls_8.block->level;
        for (LocalSymbol *local = tls_8.block->locals; local; local = local->next) {
            if (count >= 500 && (tls_8.function->flags_e4 & 0x80000))
                break;
            ++count;
            db_symbol(local->symbol, level == 1);
        }
        tls_8.block = tls_8.block->next;
        if (tls_8.block && level < tls_8.block->level)
            count = db_locals(function, count);
        if (opened)
            db_blockend();
    }
    return count;
}
}
