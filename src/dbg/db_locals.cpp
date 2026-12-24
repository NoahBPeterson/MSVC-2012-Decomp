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

extern __declspec(thread) tagLOCBLK *tls_dbd4;   // the block being written
extern __declspec(thread) tagFUNC *tls_dccc;     // the function being compiled
extern __declspec(thread) int tls_dcf4;
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
extern int FWvmSafe;
int LexicalBlockFindBinaryLocationByFunction(tagLOCBLK *block, tagSYMBOL *function, unsigned long *start, unsigned long *end);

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
// @ 0x100feab0 open 82% regalloc: with the thread block forced into edi, count esi, whole ecx and outer edx most of the code agrees; left: the original has the address of tls_dbd4 in ebx only from the found path on (earlier reads go through edi), spills the outermost flag, loads tls_dccc into eax, has 8 more bytes of frame and another block order; tried guessed counts, priorities, speed on, spills and accessors
int DebugSSymbols::db_locals(tagSYMBOL *function, int count)
{
    if (!tls_dbd4)
        return count;
    int whole = tls_dcf4 && !FWvmSafe;
    _ReadWriteBarrier();                         // the original reads the block again here and at the loop's start
    int outer = tls_dbd4->level;
    while (tls_dbd4) {
        _ReadWriteBarrier();
        if (tls_dbd4->level < outer)
            break;
        unsigned long start, end;
        int opened;
        if (whole || LexicalBlockFindBinaryLocationByFunction(tls_dbd4, function, &start, &end)) {
            if (tls_dbd4->locals && tls_dbd4->level > 2 && !whole) {
                opened = 1;
                db_blockstart(function, start, end - start);
            } else if (!tls_dbd4->code) {
                opened = 0;
            } else {
                tls_dbd4 = tls_dbd4->next;
                continue;
            }
        } else if (tls_dbd4->locals && (tls_dccc->flags_e4 & 0x80000)) {
            LocBlkSet *parents = tls_dccc->regions->parentBlocks;
            LocBlkSet::const_iterator found = parents->find(tls_dbd4);
            if (found != parents->end()) {
                opened = 0;
            } else {
                tls_dbd4 = tls_dbd4->next;
                continue;
            }
        } else {
            tls_dbd4 = tls_dbd4->next;
            continue;
        }
        int level = tls_dbd4->level;
        for (LocalSymbol *local = tls_dbd4->locals; local; local = local->next) {
            if (count >= 500 && (tls_dccc->flags_e4 & 0x80000))
                break;
            ++count;
            db_symbol(local->symbol, level == 1);
        }
        tls_dbd4 = tls_dbd4->next;
        if (tls_dbd4 && level < tls_dbd4->level)
            count = db_locals(function, count);
        if (opened)
            db_blockend();
    }
    return count;
}
}
