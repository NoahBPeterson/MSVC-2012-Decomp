// build: ltcg /Ob1 /EHs-c-
// Constructs a VectorizerDiagnosticManager, disabling its flag unless module flag 0x400000 is set.
#include "context.h"
struct tagFUNC;

struct tagMOD {
    char pad_00[0x398];
    unsigned long flags; // 0x398
};

template<int Pool, class T> class UTCPoolAllocator {};
namespace std {
template<class T, class A> struct _List_base_types;
template<class T, class P> struct _List_node;
template<bool, class Types> class _List_alloc;
template<class T, class A> class _List_alloc<false, _List_base_types<T, A> > {
    _List_node<T, void *> *head;
    unsigned size;
public:
    _List_node<T, void *> *_Buynode0(_List_node<T, void *> *next, _List_node<T, void *> *prev);
    _List_alloc(const A &);
};
// The library's constructor, defined outside the class so that /Ob1 keeps the call.
template<class T, class A>
_List_alloc<false, _List_base_types<T, A> >::_List_alloc(const A &)
    : head(0), size(0)
{
    head = _Buynode0(0, 0);
}
}
typedef UTCPoolAllocator<0x21, unsigned short *> MessageAllocator;
typedef std::_List_alloc<false, std::_List_base_types<unsigned short *, MessageAllocator> > MessageList;

class VectorizerDiagnosticManager {
public:
    MessageList messages; // 0x00
    tagFUNC *fn;          // 0x08
    unsigned int field_c; // 0x0c
    unsigned int enabled; // 0x10

    VectorizerDiagnosticManager(tagFUNC *fn, unsigned int a, unsigned int b);
};

// @ 0x10164de0 exact
VectorizerDiagnosticManager::VectorizerDiagnosticManager(tagFUNC *f, unsigned int a, unsigned int b)
    : messages(MessageAllocator()), fn(f), field_c(a), enabled(b)
{
    if (!(tlsContext.module->flags & 0x400000u))
        enabled = 0;
}
