// Ends the module listing: prints what each module buffered while it was listed.
// build: /EHs-c-
#include "fleet/list_s050.h"
#include <set>
#include <map>
#include "context.h"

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

// The first entries of the listing's callback table (tagListFuncTable in the shared header leaves them unnamed).
struct ListCallbacks {
    void (__fastcall *field_0)();
    void (__fastcall *moduleEnd)();     // called after each module's buffers
};

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled {
public:
    T value;
};
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;

extern AccessControlled<int, ValidateNoWorkerWrite> g_103e7f64;           // non-zero when a listing is being written
enum tagMEMPOOL;
void freemem(tagMEMPOOL);
void LiPrintEnd();
void walk_syms_with_context(int, void *, void (*)(void *, tagSYMBOL *));
_iobuf *sub_101ce7e0(tagMOD *);

// Whether the walk over a module's buffers goes on. With two returns the test stays at the head of the loop, as in the
// original; with the comparison written in the loop itself c2 puts a second copy of it at the end.
__forceinline bool More(const ListBufferSet::iterator &it, const ListBufferSet::iterator &end)
{
    if (it != end)
        return true;
    return false;
}

// Prints and frees the buffers of one module. The arguments are evaluated from the last to the first, so the end is
// read before the beginning, as in the original, and the walk's position is a variable of this function.
__forceinline void PrintBuffers(ListBufferSet::iterator it, const ListBufferSet::iterator &end)
{
    for (; More(it, end); ++it) {
        LISTER_BUFFER *buffer = *it;
        __assume(buffer != 0);      // the original does not test it before the delete
        buffer->Unspill();
        buffer->Print(sub_101ce7e0((tagMOD *)((tagSYMBOL *&)tlsContext.module)));
        delete buffer;
    }
}

// Prints what the modules buffered while they were listed, then frees the listing pool.
// @ 0x100f5450 forced 0,15/1,2,3,4,5,6,7,8,9,10,11,12,13,14; frame align on; inline ??_GLISTER_BUFFER@@QAEPAXI@Z no; conv ??_GLISTER_BUFFER@@QAEPAXI@Z dead=1; conv ??0?$_Tree_alloc@$0A@U?$_Tree_base_types@PAVLISTER_BUFFER@@V?$UTCPoolAllocator@$07PAVLISTER_BUFFER@@@@@std@@@std@@QAE@ABV?$UTCPoolAllocator@$07PAVLISTER_BUFFER@@@@@Z dead=1; conv ??0?$_Tree_alloc@$0A@U?$_Tree_base_types@U?$pair@QAUtagMOD@@V?$set@PAVLISTER_BUFFER@@UListBufferSorter@1@V?$UTCPoolAllocator@$07PAVLISTER_BUFFER@@@@@std@@@std@@V?$UTCPoolAllocator@$07U?$pair@PAUtagMOD@@V?$set@PAVLISTER_BUFFER@@UListBufferSorter@1@V?$UTCPoolAllocator@$07PAVLISTER_BUFFER@@@@@std@@@std@@@@@std@@@std@@QAE@ABV?$UTCPoolAllocator@$07U?$pair@PAUtagMOD@@V?$set@PAVLISTER_BUFFER@@UListBufferSorter@1@V?$UTCPoolAllocator@$07PAVLISTER_BUFFER@@@@@std@@@std@@@@@Z dead=1
void LiModuleEnd()
{
    if (g_103e7f64.value) {
        ListBufferMap buffers;
        tlsContext.segment = LiPrintSegEnd(tlsContext.segment);
        for (tagMOD *mod = ModListHead.value; mod; mod = mod->next) {
            ((int &)tlsContext.moduleName) = mod->field_4;
            if (mod->charflags & 1)
                buffers.insert(std::make_pair(mod, ListBufferSet()));
        }
        walk_syms_with_context(0, &buffers, LiInsertListerBuffer);
        for (tagMOD *mod = ModListHead.value; mod; mod = mod->next) {
            ((int &)tlsContext.moduleName) = mod->field_4;
            if (mod->charflags & 1) {
                ((tagSYMBOL *&)tlsContext.module) = (tagSYMBOL *)mod;     // the current module, whatever the shared declaration calls it
                ListBufferSet &set = buffers[mod];
                PrintBuffers(set.begin(), set.end());
                ((const ListCallbacks *)tlsContext.tls_98a4)->moduleEnd();
            }
        }
        LiPrintEnd();
    }
    freemem((tagMEMPOOL)8);
}
