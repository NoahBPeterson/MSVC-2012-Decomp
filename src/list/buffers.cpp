// Lister buffers: printing to the current symbol's buffer, and registering a symbol's buffer with its module.
#include "fleet/list_s050.h"
#include <set>
#include <map>

// tls_8 (TLS offset 8) is the thread's state block; the lister keeps the symbol being printed at +0xdd1c.
// That member is tls_dd24 in other views of the same block (pogocg.h).
struct ListerTls {
    char pad[0xdd1c];
    tagSYMBOL *sym;                     // +0xdd1c: current symbol; its lister buffer is at +0xb6
};
extern __declspec(thread) ListerTls tls_8;

// The pool allocation of a lister buffer is instantiated out of line in the original (0x101cd9f0).
template <int Pool, class T, class Arg>
T *__fastcall Allocate(Arg &&arg);

// Append s to the lister buffer of the symbol being printed, giving it one first if it has none.
// @ 0x101d0a70 open other: the original takes the thread block's address for tls_8 (add eax, 8) and reads the symbol at +0xdd1c through it, keeping the symbol in esi and s in edi; the build folds both into one load and keeps the symbol in ecx
int __fastcall PrintToBuffer(char *s)
{
    ListerTls *tl = &tls_8;
    tagSYMBOL *sym = tl->sym;
    if (sym->buffer == 0)
        sym->buffer = Allocate<4, LISTER_BUFFER, tagSYMBOL *&>(sym);
    return sym->buffer->Append(s);
}

// The set of a module's lister buffers, and the map from module to set, as the original instantiates them.
typedef std::set<LISTER_BUFFER *, LISTER_BUFFER::ListBufferSorter,
                 UTCPoolAllocator<8, LISTER_BUFFER *> > ListBufferSet;
typedef std::map<tagMOD *, ListBufferSet, std::less<tagMOD *>,
                 UTCPoolAllocator<8, std::pair<tagMOD *, ListBufferSet> > > ListBufferMap;

// Put a symbol's lister buffer into its module's set (the map is keyed by the symbol's segment), when the
// symbol is of kind 4, has flag 15 and owns a buffer.
// @ 0x101cebc0 open frame: the original aligns esp to 8 and keeps its two temporaries at [esp+4] and [esp+0xc], where the build has ebp-relative locals; it also tests the flag with test [sym+0x3b], 0x8000 where the original reads it with shr 15 and and 1
void __fastcall LiInsertListerBuffer(void *buffers, tagSYMBOL *sym)
{
    if (sym->kind == 4 && ((sym->flags >> 15) & 1) && sym->buffer != 0)
        (*(ListBufferMap *)buffers)[(tagMOD *)sym->segment].insert(sym->buffer);
}
