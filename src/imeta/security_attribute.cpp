// build: /EHs-c- /Zc:wchar_t-
// IMetaHasSecurityCustomAttribute (imeta.obj).
// The parts of <deque> it uses, declared by hand: the original calls the constructor of _Deque_val, _Alloc_proxy,
// pop_back, _Free_proxy and the imported ~_Container_base12, which an instantiation of the header inlines here.
#include "metadata.h"

namespace std {

struct _Container_proxy;

struct __declspec(dllimport) _Container_base12 {
    __forceinline _Container_base12() : _Myproxy(0) {}
    ~_Container_base12();
    _Container_proxy *_Myproxy;
};

template<class T> class allocator {};
template<class T> struct _Deque_simple_types { typedef T value_type; };
template<class T, class Alloc> struct _Deque_base_types {
    typedef _Deque_simple_types<T> _Val_types;
};

template<class Val_types> class _Deque_val : public _Container_base12 {
public:
    _Deque_val();
    typename Val_types::value_type **_Map;
    unsigned _Mapsize;
    unsigned _Myoff;
    unsigned _Mysize;
};

template<bool Al_has_storage, class Alloc_types>
class _Deque_alloc : public _Deque_val<typename Alloc_types::_Val_types> {
public:
    _Deque_alloc() { _Alloc_proxy(); }
    ~_Deque_alloc() { _Free_proxy(); }
    void _Alloc_proxy();
    void _Free_proxy();
};

template<class T, class Alloc = allocator<T> >
class deque : public _Deque_alloc<false, _Deque_base_types<T, Alloc> > {
public:
    ~deque() { _Tidy(); }
    bool empty() const { return this->_Mysize == 0; }
    T &back();
    void pop_back();
    void push_back(const T &);
protected:
    void _Tidy();
};

}

unsigned IMetaGetMethodParentToken(tagCILMETASCOPE *, unsigned method);
extern const __wchar_t *const g_1001d4fc[3];       // the names of the security attributes

// @ 0x101f1560 forced 0,1,2,3,4,5,6,12,13,7,8,9,10,11,14,15,16,17,19,20,21,18
int IMetaHasSecurityCustomAttribute(tagCILMETASCOPE *scope, unsigned method, int classesToo)
{
    if (scope->flags & 2)
        return 1;
    for (unsigned i = 0; i < 3; i++) {
        if (scope->import->GetCustomAttributeByName(method, (const unsigned short *)g_1001d4fc[i], 0, 0) == 0)
            return 1;
        if (classesToo) {
            // The class, its base classes, and the classes around them.
            unsigned type = IMetaGetMethodParentToken(scope, method);
            if (TokenIsNil(type))
                return 0;
            std::deque<unsigned> types;
            types.push_back(type);
            while (!types.empty()) {
                type = types.back();
                types.pop_back();
                if (scope->import->GetCustomAttributeByName(type, (const unsigned short *)g_1001d4fc[i], 0, 0) == 0)
                    return 1;
                unsigned long flags = 0;
                unsigned next;
                if (scope->import->GetTypeDefProps(type, 0, 0, 0, &flags, &next) == 0)
                    types.push_back(next);
                if ((flags & 7) >= 2) {
                    scope->import->GetNestedClassProps(type, &next);
                    types.push_back(next);
                }
            }
        }
    }
    return 0;
}
