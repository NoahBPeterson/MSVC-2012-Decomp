// Lister buffers: printing to the current symbol's buffer, and registering a symbol's buffer with its module.
#include "fleet/list_s050.h"
#include <set>
#include <map>
#include "context.h"

// tlsContext (TLS offset 8) is the thread's state block; the lister keeps the symbol being printed at +0xdd1c.
// That member is tlsContext.funcSymbol in other views of the same block (pogocg.h).

// The pool allocation of a lister buffer is instantiated out of line in the original (0x101cd9f0).
// Its body here lets c2 see the reference is read only, so the caller keeps sym in esi across the call.
template <int Pool, class T, class Arg>
__declspec(noinline) T *__fastcall Allocate(Arg &&arg)
{
    T *p = (T *)getmem(Pool, sizeof(T));
    return p ? new (p) T(arg) : 0;
}

// Append s to the lister buffer of the symbol being printed, giving it one first if it has none.
// @ 0x101d0a70 exact
int __fastcall PrintToBuffer(char *s)
{
    CContext *tl = &tlsContext;
    __assume(tl != 0);                      // keeps the original's `add eax, 8` (docs/codegen.md, Thread-local state)
    tagSYMBOL *sym = tl->funcSymbol;
    if (sym->closedBuffer == 0)
        sym->closedBuffer = Allocate<4, LISTER_BUFFER, tagSYMBOL *&>(sym);
    return sym->closedBuffer->Append(s);
}

// The set of a module's lister buffers, and the map from module to set, as the original instantiates them.
typedef std::set<LISTER_BUFFER *, LISTER_BUFFER::ListBufferSorter,
                 UTCPoolAllocator<8, LISTER_BUFFER *> > ListBufferSet;
typedef std::map<tagMOD *, ListBufferSet, std::less<tagMOD *>,
                 UTCPoolAllocator<8, std::pair<tagMOD *, ListBufferSet> > > ListBufferMap;

static __forceinline LISTER_BUFFER *ListerBuffer(tagSYMBOL *sym)
{
    return sym->closedBuffer;
}

// Put a symbol's lister buffer into its module's set (the map is keyed by the symbol's segment), when the
// symbol is of kind 4, has flag 15 and owns a buffer.
// @ 0x101cebc0 forced frame align on; inline ?insert@?$set@PAVLISTER_BUFFER@@UListBufferSorter@1@V?$UTCPoolAllocator@$07PAVLISTER_BUFFER@@@@@std@@QAE?AU?$pair@V?$_Tree_const_iterator@V?$_Tree_val@U?$_Tree_simple_types@PAVLISTER_BUFFER@@@std@@@std@@@std@@_N@2@$$QAPAVLISTER_BUFFER@@@Z no
void __fastcall LiInsertListerBuffer(void *buffers, tagSYMBOL *sym)
{
    if (sym->kind != 4)
        return;
    unsigned enabled = (sym->flags_3b >> 15) & 1;
    __assume(enabled <= 1); // Materialize the flag before testing it.
    if (enabled && sym->closedBuffer) {
        // the +: a value, not the member itself, so that map takes its key as an rvalue
        ListBufferSet &set = (*(ListBufferMap *)buffers)[+sym->module];
        set.insert(ListerBuffer(sym));
    }
}
