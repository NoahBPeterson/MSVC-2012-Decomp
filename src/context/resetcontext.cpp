// build: /Zc:wchar_t- /EHs-c-
// Clears the state of a thread's compiler context and empties its two maps.
#include <map>
#include <sstream>
#include "pool.h"
#pragma function(memset)
// Pool 48 is the ordinary heap: what it hands out goes back through free.
template<class T> class UTCPoolAllocator<48, T> {
public:
    typedef T value_type;
    typedef T *pointer;
    typedef const T *const_pointer;
    typedef T &reference;
    typedef const T &const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template<class U> struct rebind { typedef UTCPoolAllocator<48, U> other; };
    UTCPoolAllocator() {}
    template<class U> UTCPoolAllocator(const UTCPoolAllocator<48, U> &) {}
    pointer allocate(size_type n) const { return (pointer)malloc(n * sizeof(T)); }
    pointer allocate(size_type n, const void *) const { return (pointer)malloc(n * sizeof(T)); }
    void deallocate(pointer p, size_type) const { free(p); }
    size_type max_size() const { return (size_type)-1 / sizeof(T); }
    pointer address(reference r) const { return &r; }
    const_pointer address(const_reference r) const { return &r; }
    template<class U> void construct(pointer p, U &&v) const { new ((void *)p) T(std::forward<U>(v)); }
    template<class U> void destroy(U *p) const { p->~U(); }
};
struct tagMOD;
struct _iobuf;
class WARNING_TABLE {
public:
    int first, second;
};
typedef std::basic_stringstream<unsigned short, std::char_traits<unsigned short>, UTCPoolAllocator<48, unsigned short> > Stream;
// A map whose clear() is expanded in place, down to the first level of the walk over its nodes.
template<class K, class V> class PoolMap : public std::map<K, V, std::less<K>, UTCPoolAllocator<48, std::pair<K, V> > > {
public:
    __forceinline void Clear()
    {
        _Nodeptr done = this->_Parent(this->_Myhead);
        for (_Nodeptr node = done; !this->_Isnil(node); done = node) {
            this->_Erase(this->_Right(node));
            node = this->_Left(node);
            UTCPoolAllocator<48, int>().destroy(&this->_Myval(done));
            free(done);
        }
        this->_Parent(this->_Myhead) = this->_Myhead;
        this->_Left(this->_Myhead) = this->_Myhead;
        this->_Right(this->_Myhead) = this->_Myhead;
        this->_Mysize = 0;
    }
};
struct CContext {
    char field_0[0x6a4];
    PoolMap<_iobuf *, Stream> *streams;
    PoolMap<tagMOD *, WARNING_TABLE> *warnings;
    char field_6ac[0x44];
    char state[0x122c0];
};
extern __declspec(thread) CContext tls_8;
void InitContextMembers(CContext *);
#pragma inline_depth(2)
// @ 0x100940a0 forced 0,1,2,3,4,6/5; conv ??_G?$pair@QAU_iobuf@@V?$basic_stringstream@GU?$char_traits@G@std@@V?$UTCPoolAllocator@$0DA@G@@@std@@@std@@QAEPAXI@Z dead=1
void ResetContext()
{
    CContext *context = &tls_8;
    __assume(context != 0);
    memset(context->state, 0, sizeof(context->state));
    InitContextMembers(context);
    context->warnings->Clear();
    context->streams->Clear();
}
