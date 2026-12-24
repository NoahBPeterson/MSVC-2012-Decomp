// Ends the module listing: prints what each module buffered while it was listed.
// build: ltcg /EHs-c-
#include "fleet/list_s050.h"
#include <set>
#include <map>

typedef std::set<LISTER_BUFFER *, LISTER_BUFFER::ListBufferSorter, UTCPoolAllocator<8, LISTER_BUFFER *> > ListBufferSet;
typedef std::map<tagMOD *, ListBufferSet, std::less<tagMOD *>, UTCPoolAllocator<8, std::pair<tagMOD *, ListBufferSet> > > ListBufferMap;
typedef std::_Tree_val<std::_Tree_simple_types<LISTER_BUFFER *> > ListBufferSetVal;

// Calls in the original: the containers' constructors and _Tidy, make_pair, insert and the set iterator's operators.
namespace std {
template<> _Tree_alloc<false, _Tree_base_types<LISTER_BUFFER *, UTCPoolAllocator<8, LISTER_BUFFER *> > >::_Tree_alloc(
    const UTCPoolAllocator<8, LISTER_BUFFER *> &);
template<> _Tree_alloc<false, _Tree_base_types<std::pair<tagMOD *const, ListBufferSet>, UTCPoolAllocator<8, std::pair<tagMOD *, ListBufferSet> > > >::_Tree_alloc(
    const UTCPoolAllocator<8, std::pair<tagMOD *, ListBufferSet> > &);
template<> __declspec(noinline) bool _Tree_const_iterator<ListBufferSetVal>::operator!=(
    const _Tree_const_iterator<ListBufferSetVal> &right) const
{
    return this->_Ptr != right._Ptr;    // with its body here c2 knows that it writes nothing
}
template<> _Tree_unchecked_const_iterator<ListBufferSetVal, _Iterator_base0> &
    _Tree_unchecked_const_iterator<ListBufferSetVal, _Iterator_base0>::operator++();
}
template<> void ListBufferSet::_Mybase::_Tidy();
template<> void ListBufferMap::_Mybase::_Tidy();

// A module of the object being compiled (only the fields this function reads).
struct tagMOD {
    tagMOD *next;                // 0x00
    int field_4;                 // 0x04
    char field_8[0x394 - 8];
    unsigned char charflags;     // 0x394
};

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled {
public:
    T value;
};
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;

extern int g_103e7f64;           // non-zero when a listing is being written
extern __declspec(thread) int tls_854;
enum tagMEMPOOL;
void freemem(tagMEMPOOL);
void LiPrintEnd();
void walk_syms_with_context(int, void *, void (*)(void *, tagSYMBOL *));
_iobuf *sub_101ce7e0(tagMOD *);

// Prints what the modules buffered while they were listed, then frees the listing pool.
// @ 0x100f5450 open 81% frame: the original aligns to eight (frame align on), calls the buffer's deleting destructor (inline no) and drops the argument of _Tree_alloc and of that destructor (conv dead 1); with those forced 91%, and what is left is the slot of the second loop's module, which the original shares with the iterator (c2 finds both live here), and the place of one store
void LiModuleEnd()
{
    if (g_103e7f64) {
        ListBufferMap buffers;
        tls_989c = LiPrintSegEnd(tls_989c);
        for (tagMOD *mod = ModListHead.value; mod; mod = mod->next) {
            tls_854 = mod->field_4;
            if (mod->charflags & 1)
                buffers.insert(std::make_pair(mod, ListBufferSet()));
        }
        walk_syms_with_context(0, &buffers, LiInsertListerBuffer);
        for (tagMOD *mod = ModListHead.value; mod; mod = mod->next) {
            tls_854 = mod->field_4;
            if (mod->charflags & 1) {
                tls_850 = (tagSYMBOL *)mod;     // the current module, whatever the shared declaration calls it
                ListBufferSet &set = buffers[mod];
                ListBufferSet::iterator end = set.end();
                for (ListBufferSet::iterator it = set.begin(); it != end; ++it) {
                    LISTER_BUFFER *buffer = *it;
                    __assume(buffer != 0);      // the original does not test it before the delete
                    buffer->Unspill();
                    buffer->Print(sub_101ce7e0((tagMOD *)tls_850));
                    delete buffer;
                }
                (*(void (__fastcall **)())((char *)tls_98a4 + 4))();
            }
        }
        LiPrintEnd();
    }
    freemem((tagMEMPOOL)8);
}
