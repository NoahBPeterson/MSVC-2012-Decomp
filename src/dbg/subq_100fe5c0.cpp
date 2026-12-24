// @ 0x100fe5c0 forced 0,1,15,2,3,7,8,9,11,14,4,5,6,10/12,13; frame align pad; reg t276 ecx; reg t275 eax; reg t274 eax
// build: /GS
// IdScopeManager::PopulateIdScope from dbg.obj: walks the module chain, then reads
// a record stream (module->field_2c4) and maps each _GUID to its tagMOD.
// The std::map pieces are hand-declared as in subq_101b3010.cpp (same map type).
#include <utility>
#include <string.h>
#include "pool.h"

struct tagMOD;
struct _GUID {
    unsigned long a;
    unsigned short b, c;
    unsigned char d[8];
};

namespace std {
template<class K, class V, class Pr, class A> class map;
}

class IdScopeManager {
public:
    struct LessGuid {
        bool operator()(const _GUID &, const _GUID &) const;
    };
    typedef std::map<_GUID, tagMOD *, LessGuid, UTCPoolAllocator<4, std::pair<_GUID, tagMOD *> > > Map;
    void PopulateIdScope(Map *map);

    tagMOD *module;                                  // 0x00
    char field_4[0x48];                               // 0x04
    bool populated;                                  // 0x4c
    unsigned field_50;                               // 0x50
    unsigned field_54;                               // 0x54
};

struct ScopeOwner { char field_0[0x1c]; tagMOD *module; };

struct tagMOD {
    char field_0[0x2b0];
    ScopeOwner *field_2b0;                            // 0x2b0
    char field_2b4[0x10];
    unsigned short *field_2c4;                        // 0x2c4
    IdScopeManager *scope;                           // 0x2c8
};

namespace std {

template<class _Ty1, class _Ty2> struct pair;    // from <utility>

struct _Iterator_base0 {
    };

template<class _Ty> struct _Simple_types {
    typedef _Ty value_type;
    typedef _Ty *pointer;
    typedef _Ty &reference;
    typedef const _Ty *const_pointer;
    typedef const _Ty &const_reference;
    typedef unsigned int size_type;
    typedef int difference_type;
    };

template<class _Ty> class _String_val {
public:
    typedef _Ty value_type;
    };

template<class _Myval> class _String_const_iterator : public _Iterator_base0 {
public:
    typedef _String_const_iterator<_Myval> _Myiter;
    typedef typename _Myval::value_type value_type;

    _String_const_iterator(void *_Ptrarg = 0) : _Ptr(_Ptrarg) { }

    __declspec(noinline) bool operator==(const _Myiter &) const;
    __declspec(noinline) bool operator!=(const _Myiter &) const;

    void *_Ptr;
    };

template<class _Myval>
bool _String_const_iterator<_Myval>::operator==(const _Myiter &_Right) const
    {   // the original link kept one body for the tree and the string iterators
    return (_Ptr == _Right._Ptr);
    }

template<class _Myval>
bool _String_const_iterator<_Myval>::operator!=(const _Myiter &_Right) const
    {   // the original link kept one body for the tree and the string iterators
    return (!(*this == _Right));
    }

template<class _Value_type, class _Voidptr> struct _Tree_node {
    _Voidptr _Left;
    _Voidptr _Parent;
    _Voidptr _Right;
    char _Color;
    char _Isnil;
    char _Pad[2];
    _Value_type _Myval;
    };

template<class _Value_type> struct _Tree_node<_Value_type, void *> {
    typedef _Tree_node<_Value_type, void *> *_Nodeptr;
    _Nodeptr _Left;
    _Nodeptr _Parent;
    _Nodeptr _Right;
    char _Color;
    char _Isnil;
    char _Pad[2];
    _Value_type _Myval;
    };

template<class _Ty> struct _Tree_simple_types : public _Simple_types<_Ty> {
    typedef _Tree_node<_Ty, void *> _Node;
    typedef _Node *_Nodeptr;
    };

template<class _Mytree> class _Tree_const_iterator;
template<class _Mytree> class _Tree_iterator;

template<class _Val_types> class _Tree_val {
public:
    typedef _Tree_val<_Val_types> _Myt;
    typedef typename _Val_types::value_type value_type;
    typedef typename _Val_types::size_type size_type;
    typedef typename _Val_types::difference_type difference_type;
    typedef typename _Val_types::pointer pointer;
    typedef typename _Val_types::const_pointer const_pointer;
    typedef typename _Val_types::reference reference;
    typedef typename _Val_types::const_reference const_reference;
    typedef typename _Val_types::_Nodeptr _Nodeptr;

    typedef _Tree_const_iterator<_Myt> const_iterator;
    typedef _Tree_iterator<_Myt> iterator;

    _Tree_val() : _Myhead(0), _Mysize(0) { }

    _Nodeptr _Myhead;
    size_type _Mysize;
    };

template<class _Mytree> class _Tree_unchecked_const_iterator
    : public _String_const_iterator<_String_val<_Simple_types<char> > > {
public:
    typedef _Tree_unchecked_const_iterator<_Mytree> _Myiter;
    typedef _String_const_iterator<_String_val<_Simple_types<char> > > _Mybase;
    typedef typename _Mytree::_Nodeptr _Nodeptr;

    _Tree_unchecked_const_iterator() { }

    _Tree_unchecked_const_iterator(_Nodeptr _Pnode, const _Mytree *)
        { _Mybase::_Ptr = _Pnode; }

    _Nodeptr _Mynode() const
        { return ((_Nodeptr)_Mybase::_Ptr); }
    };

template<class _Mytree> class _Tree_const_iterator
    : public _Tree_unchecked_const_iterator<_Mytree> {
public:
    typedef _Tree_const_iterator<_Mytree> _Myiter;
    typedef _Tree_unchecked_const_iterator<_Mytree> _Mybase;
    typedef typename _Mytree::_Nodeptr _Nodeptr;

    _Tree_const_iterator() { }

    _Tree_const_iterator(_Nodeptr _Pnode, const _Mytree *_Plist)
        : _Mybase(_Pnode, _Plist) { }
    };

template<class _Mytree> class _Tree_iterator
    : public _Tree_const_iterator<_Mytree> {
public:
    typedef _Tree_iterator<_Mytree> _Myiter;
    typedef _Tree_const_iterator<_Mytree> _Mybase;
    typedef typename _Mytree::_Nodeptr _Nodeptr;

    _Tree_iterator() { }

    _Tree_iterator(_Nodeptr _Pnode, const _Mytree *_Plist)
        : _Mybase(_Pnode, _Plist) { }

    typename _Mytree::value_type *operator->() const
        { return (&_Mybase::_Mynode()->_Myval); }
    };

template<class _Kty, class _Ty, class _Pr, class _Alloc, bool _Mfl> class _Tmap_traits {
public:
    typedef _Kty key_type;
    typedef pair<const _Kty, _Ty> value_type;
    typedef _Pr key_compare;
    typedef _Alloc allocator_type;
    };

#define _DEBUG_LT_PRED(pred, x, y) ((pred)(x, y))

template<class _Traits> class _Tree
    : public _Tree_val<_Tree_simple_types<typename _Traits::value_type> > {
public:
    typedef _Tree<_Traits> _Myt;
    typedef _Tree_val<_Tree_simple_types<typename _Traits::value_type> > _Mybase;
    typedef typename _Traits::key_type key_type;
    typedef typename _Traits::value_type value_type;
    typedef typename _Traits::key_compare key_compare;
    typedef typename _Mybase::_Nodeptr _Nodeptr;
    typedef typename _Mybase::iterator iterator;
    typedef typename _Mybase::const_iterator const_iterator;
    typedef pair<iterator, bool> _Pairib;

    iterator find(const key_type &_Keyval);

    template<class _Valty>
    _Pairib insert(_Valty &&_Val);

    iterator end()
        { return (iterator(this->_Myhead, this)); }
    };

template<class _Kty, class _Ty, class _Pr, class _Alloc> class map
    : public _Tree<_Tmap_traits<_Kty, _Ty, _Pr, _Alloc, false> > {
public:
    typedef _Tree<_Tmap_traits<_Kty, _Ty, _Pr, _Alloc, false> > _Mybase;
    typedef typename _Mybase::iterator iterator;
    };

} // namespace std

__declspec(noinline) bool IdScopeManager::LessGuid::operator()(const _GUID &a, const _GUID &b) const
{
    return memcmp(&a, &b, sizeof(_GUID)) < 0;
}

void IdScopeManager::PopulateIdScope(Map *map)
{
    if (populated)
        return;
    populated = true;
    unsigned short *rec = module->field_2c4;
    if (!rec)
        return;
    tagMOD *other = 0;
    if (module->field_2b0 && module->field_2b0->module && module->field_2b0->module != module) {
        other = module->field_2b0->module;
        if (other->scope)
            other->scope->PopulateIdScope(map);
    }
    tagMOD *owner;
    if (*rec == 0x1515) {
        const _GUID &guid = *(const _GUID *)(rec + 1);
        Map::iterator it = map->find(_GUID(guid));
        if (it == map->end()) {
            owner = module;
            map->insert(std::pair<_GUID, tagMOD *>(guid, owner));
        } else
            owner = it->second;
        field_50 = (unsigned)-1;
    } else {
        owner = module;
        if (other) {
            field_50 = *(unsigned *)(rec + 3) + *(unsigned *)(rec + 1);
            owner = other;
        }
    }
    field_54 = (unsigned)owner;
}
