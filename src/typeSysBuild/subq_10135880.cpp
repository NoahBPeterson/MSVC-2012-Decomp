// build: ltcg
// TypeSystem::Builder::CreateLocalTI2TypeMap (typeSysBuild.obj): for every type index of a set, looks up the
// index it was merged to and that one's rich type, and enters the type into the type record provider's own map.
//
// The library's hash map is declared by hand, as in subq_10133280.cpp: what the original has inline is
// __forceinline, what it calls is not.
#include <xstddef>
#include <stdexcept>
#include <intrin.h>

char *getmem(unsigned pool, unsigned size);

template<int _Pool, class _Ty> class UTCPoolAllocator {
public:
    enum { pool = _Pool };
    };

struct tagRICHTYPE;

namespace std {


template<class _Ty> struct _List_simple_types {
    typedef _Ty value_type;
    };

template<class _Ty, class _Voidptr> struct _List_node {
    _List_node *_Next;
    _List_node *_Prev;
    _Ty _Myval;
    };

template<class _Ty> class _List_val {
public:
    typedef typename _Ty::value_type value_type;
    typedef _List_node<value_type, void *> *_Nodeptr;
    _Nodeptr _Myhead;                           // the list node before begin(), its end()
    unsigned int _Mysize;
    };

template<class _Mylist, class _Base = _Iterator_base0>
class _List_unchecked_const_iterator : public _Base {
public:
    typedef _List_unchecked_const_iterator<_Mylist, _Base> _Myiter;
    typedef typename _Mylist::_Nodeptr _Nodeptr;
    typedef typename _Mylist::value_type &reference;

    __forceinline _List_unchecked_const_iterator() { }
    __forceinline _List_unchecked_const_iterator(_Nodeptr _Pnode, const _Mylist *)
        { _Ptr = _Pnode; }                       // unchecked iterators do not adopt the list

    __forceinline reference operator*() const
        { return (_Ptr->_Myval); }

    __forceinline _Myiter &operator++()
        { _Ptr = (_Nodeptr)_Ptr->_Next; return (*this); }
    __forceinline _Myiter &operator--()
        { _Ptr = (_Nodeptr)_Ptr->_Prev; return (*this); }

    __forceinline bool operator==(const _Myiter &_Right) const
        { return (_Ptr == _Right._Ptr); }
    __declspec(noinline) bool operator!=(const _Myiter &_Right) const   // a call where it is used
        { return (_Ptr != _Right._Ptr); }

    _Nodeptr _Ptr;                              // pointer to node
    };

template<class _Mylist>
class _List_unchecked_iterator
    : public _List_unchecked_const_iterator<_Mylist> {
public:
    typedef _List_unchecked_iterator<_Mylist> _Myiter;
    typedef _List_unchecked_const_iterator<_Mylist> _Mybase;
    typedef typename _Mylist::_Nodeptr _Nodeptr;

    __forceinline _List_unchecked_iterator() { }
    __forceinline _List_unchecked_iterator(_Nodeptr _Pnode, const _Mylist *_Plist)
        : _Mybase(_Pnode, _Plist) { }

    __forceinline _Myiter &operator++()
        { ++(*(_Mybase *)this); return (*this); }
    __forceinline _Myiter &operator--()
        { --(*(_Mybase *)this); return (*this); }
    };

template<class _Mylist>
class _List_iterator
    : public _List_unchecked_const_iterator<_Mylist> {
public:
    typedef _List_unchecked_const_iterator<_Mylist> _Mybase;
    typedef typename _Mylist::_Nodeptr _Nodeptr;

    __forceinline _List_iterator() { }
    __forceinline _List_iterator(_Nodeptr _Pnode, const _Mylist *_Plist)
        : _Mybase(_Pnode, _Plist) { }
    };

struct _Inlined { };
} // namespace std
// Placement new that is inlined under a profile too.
__forceinline void *__cdecl operator new(size_t, void *_Where, std::_Inlined) { return (_Where); }
namespace std {

// The element, with a copy constructor that is always inlined.
template<class _Ty2> struct pair<const unsigned int, _Ty2> {
    __forceinline pair(const pair &_Right)
        : first(_Right.first), second(_Right.second) { }

    __forceinline pair(unsigned int _Val1, const _Ty2 &_Val2)
        : first(_Val1), second(_Val2) { }

    const unsigned int first;
    _Ty2 second;
    };

// What _Insert returns, with a constructor that is always inlined.
template<class _Mylist> struct pair<_List_iterator<_Mylist>, bool> {
    __forceinline pair(const _List_iterator<_Mylist> &_Val1, bool _Val2)
        : first(_Val1), second(_Val2) { }

    _List_iterator<_Mylist> first;
    bool second;
    };

template<class _Ty, class _Alloc> struct _List_base_types {
    typedef _Ty value_type;
    };

template<bool _Al_has_storage, class _Alloc_types, class _Alloc>
class _List_alloc : public _List_val<_List_simple_types<typename _Alloc_types::value_type> > {
public:
    typedef typename _Alloc_types::value_type value_type;
    typedef _List_node<value_type, void *> _Node;
    typedef _Node *_Nodeptr;

    __forceinline _Nodeptr _Buynode0(_Nodeptr _Next, _Nodeptr _Prev)
        {   // allocate a node and set its links
        _Nodeptr _Pnode = (_Nodeptr)getmem(_Alloc::pool, sizeof(_Node));
        if (&_Pnode->_Next)
            _Pnode->_Next = _Next;
        if (&_Pnode->_Prev)
            _Pnode->_Prev = _Prev;
        return (_Pnode);
        }
    };

template<class _Ty, class _Alloc>
class list : public _List_alloc<false, _List_base_types<_Ty, _Alloc>, _Alloc> {
public:
    typedef _List_node<_Ty, void *> *_Nodeptr;

    __forceinline void _Incsize(unsigned int _Count)
        {   // alter element count
        if (0xfffffff - this->_Mysize - 1 < _Count)
            _Xlength_error("list<T> too long");
        this->_Mysize += _Count;
        }

    __forceinline static void _Construct(_Ty *_Ptr, const _Ty &_Val)
        { new (_Ptr, _Inlined()) _Ty(_Val); }

    template<class _Valty>
    __forceinline void _Insert(_Nodeptr _Pnode, _Valty &&_Val)
        {   // insert _Val at _Pnode
        _Nodeptr _Newnode = this->_Buynode0(_Pnode, _Pnode->_Prev);
        _Construct(&_Newnode->_Myval, _Val);
        _Incsize(1);
        _Pnode->_Prev = _Newnode;
        _Newnode->_Prev->_Next = _Newnode;
        }
    };

template<class _Ty> class _Hash_vec {
public:
    __forceinline _Ty &operator[](unsigned int _Idx)
        { return (_Myfirst[_Idx]); }
    _Ty *_Myfirst;
    _Ty *_Mylast;
    _Ty *_Myend;
    };

template<> struct equal_to<unsigned int> {
    __forceinline bool operator()(const unsigned int &_Left, const unsigned int &_Right) const
        { return (_Left == _Right); }
    };

template<class _Kty, class _Hasher, class _Keyeq>
class _Uhash_compare {
public:
    typedef unsigned int size_type;
    __forceinline size_type operator()(const _Kty &) const;   // the hash, inlined
    __declspec(noinline) bool operator()(const _Kty &, const _Kty &) const;  // kept a call
    __forceinline bool _Differ(const _Kty &_Left, const _Kty &_Right) const  // the same test, inlined
        { return (!_Keyeq()(_Left, _Right)); }
    };

// Has a body here: the link then sees that it changes nothing and reads no `this`, moves the loads of _Begin out of
// the loop in _Insert and drops the `this` argument.
template<class _Kty, class _Hasher, class _Keyeq>
__declspec(noinline) bool _Uhash_compare<_Kty, _Hasher, _Keyeq>::operator()(const _Kty &_Left, const _Kty &_Right) const
    { return (_Left != _Right); }

template<class _Kty, class _Hasher, class _Keyeq>
typename _Uhash_compare<_Kty, _Hasher, _Keyeq>::size_type
_Uhash_compare<_Kty, _Hasher, _Keyeq>::operator()(const _Kty &_Keyval) const
    {   // _Hash_seq, its loop over the four bytes written out
    const unsigned char *_First = (const unsigned char *)&_Keyval;
    unsigned int _Val = 2166136261U;
    _Val = (_Val ^ _First[0]) * 16777619U;
    _Val = (_Val ^ _First[1]) * 16777619U;
    _Val = (_Val ^ _First[2]) * 16777619U;
    _Val = (_Val ^ _First[3]) * 16777619U;
    return (_Val);
    }

template<class _Kty, class _Ty, class _Uhash, class _Alloc, bool _Multi>
class _Umap_traits : public _Uhash {
public:
    typedef _Alloc allocator_type;
    using _Uhash::operator();
    typedef _Kty key_type;
    typedef pair<const _Kty, _Ty> value_type;

    __forceinline static const _Kty &_Kfn(const value_type &_Val)
        { return (_Val.first); }
    };

template<class _Traits> class _Hash : public _Traits {
public:
    typedef typename _Traits::key_type key_type;
    typedef typename _Traits::value_type value_type;
    typedef unsigned int size_type;
    typedef _List_val<_List_simple_types<value_type> > _Mylist;
    typedef _List_unchecked_iterator<_Mylist> _Unchecked_iterator;
    typedef _List_unchecked_const_iterator<_Mylist> _Unchecked_const_iterator;
    typedef _List_iterator<_Mylist> iterator;
    typedef pair<iterator, bool> _Pairib;
    typedef typename _Mylist::_Nodeptr _Nodeptr;

    list<value_type, typename _Traits::allocator_type> _List;                              // list of elements, must initialize before _Vec
    _Hash_vec<_Unchecked_iterator> _Vec;         // vector of list iterators, begin() then end()-1
    size_type _Mask;                            // the key mask
    size_type _Maxidx;                          // current maximum key value
    float _Max_bucket_size;                     // current maximum bucket size

protected:
    __forceinline _Unchecked_iterator &_Vec_lo(size_type _Bucket)
        { return (_Vec[2 * _Bucket]); }

    __forceinline _Unchecked_iterator &_Vec_hi(size_type _Bucket)
        { return (_Vec[2 * _Bucket + 1]); }

    __forceinline _Unchecked_iterator _Begin(size_type _Bucket)
        { return (_Vec_lo(_Bucket)); }

    __forceinline _Unchecked_iterator _Unchecked_end()
        { return (_Unchecked_iterator(_List._Myhead, &_List)); }

    __forceinline _Unchecked_iterator _End(size_type _Bucket)
        {   // end iterator for bucket _Bucket
        if (_Vec_lo(_Bucket) == _Unchecked_end())
            return (_Unchecked_end());
        _Unchecked_iterator _Ans = _Vec_hi(_Bucket);
        return (++_Ans);
        }

    __forceinline size_type _Hashval(const key_type &_Keyval) const
        {   // hash value, masked and wrapped to current table size
        size_type _Num = _Uhash_compare<key_type, hash<key_type>, equal_to<key_type> >::operator()(_Keyval) & _Mask;
        if (_Maxidx <= _Num)
            _Num -= (_Mask >> 1) + 1;
        return (_Num);
        }

    __forceinline void _Unchecked_splice(_Unchecked_const_iterator _Where,
        _Unchecked_const_iterator _First, _Unchecked_const_iterator _Last)
        {   // splice [_First, _Last) before _Where
        _Nextnode(_Prevnode(_First._Ptr)) = _Last._Ptr;
        _Nextnode(_Prevnode(_Last._Ptr)) = _Where._Ptr;
        _Nextnode(_Prevnode(_Where._Ptr)) = _First._Ptr;

        _Nodeptr _Pnode = _Prevnode(_Where._Ptr);
        _Prevnode(_Where._Ptr) = _Prevnode(_Last._Ptr);
        _Prevnode(_Last._Ptr) = _Prevnode(_First._Ptr);
        _Prevnode(_First._Ptr) = _Pnode;
        }

    __forceinline static _Nodeptr &_Nextnode(_Nodeptr _Pnode)
        { return ((_Nodeptr &)_Pnode->_Next); }
    __forceinline static _Nodeptr &_Prevnode(_Nodeptr _Pnode)
        { return ((_Nodeptr &)_Pnode->_Prev); }

    __forceinline _Unchecked_iterator _Unchecked_begin()
        { return (_Unchecked_iterator(_List._Myhead->_Next, &_List)); }

    template<class _Valty>
    __forceinline _Unchecked_iterator _Buynode_if_nil(_Valty &&_Val, _Nil)
        {   // node doesn't exist, make it
        _List._Insert(_Unchecked_begin()._Ptr, (_Valty &&)_Val);
        return (_Unchecked_begin());
        }

    __forceinline void _Destroy_if_not_nil(_Nil)
        {   // node doesn't exist, do nothing
        }

    __forceinline void _Insert_bucket(_Unchecked_iterator _Plist, _Unchecked_iterator _Where, size_type _Bucket)
        {   // fix iterators after inserting _Plist before _Where
        if (_Vec_lo(_Bucket) == _Unchecked_end())
            {   // make single element bucket
            _Vec_lo(_Bucket) = _Plist;
            _Vec_hi(_Bucket) = _Plist;
            }
        else if (_Vec_lo(_Bucket) == _Where)
            _Vec_lo(_Bucket) = _Plist;           // move beginning down one element
        else if (++_Vec_hi(_Bucket) != _Plist)
            --_Vec_hi(_Bucket);                 // move end back
        }

    __forceinline void _Check_size()
        {   // grow the table as needed
        if (max_load_factor() < load_factor())
            {   // too many elements in a bucket: grow
            size_type _Newsize = _Maxidx;
            if (_Newsize < 512)
                _Newsize *= 8;
            else if (_Newsize < 0x1fffffff)
                _Newsize *= 2;
            _Init(_Newsize);
            _Reinsert();
            }
        }
    void _Init(size_type _Buckets);
    void _Reinsert();

public:
    __forceinline size_type size() const
        { return (_List._Mysize); }
    __forceinline size_type bucket_count() const
        { return (_Maxidx); }
    __forceinline float load_factor() const
        { return ((float)size() / (float)bucket_count()); }
    __forceinline float max_load_factor() const
        { return (_Max_bucket_size); }

    __forceinline iterator lower_bound(const key_type &_Keyval)
        {   // find leftmost not less than _Keyval
        size_type _Bucket = _Hashval(_Keyval);
        for (_Unchecked_iterator _Where = _Begin(_Bucket); !(_Where == _End(_Bucket)); ++_Where)
            if (!this->_Differ(this->_Kfn(*_Where), _Keyval))
                return (this->_Differ(_Keyval, this->_Kfn(*_Where)) ? end() : _Make_iter(_Where));
        return (end());
        }

    __forceinline iterator _Make_iter(_Unchecked_const_iterator _Where) const
        { return (iterator(_Where._Ptr, &_List)); }

    __forceinline iterator end()
        { return (iterator(_List._Myhead, &_List)); }

    template<class _Valty, class _Nodety>
    __forceinline _Pairib _Insert(_Valty &&_Val, _Nodety _Pnode)
        {   // try to insert existing node with value _Val
        size_type _Bucket;
        _Unchecked_iterator _Where;

        _Bucket = _Hashval(this->_Kfn(_Val));
        _Where = _End(_Bucket);
        for (; !(_Where == _Begin(_Bucket)); )
            if (this->_Differ(
                this->_Kfn(_Val), this->_Kfn(*--_Where)))
                ;   // still too high in bucket list
            else if (((_Uhash_compare<key_type, hash<key_type>, equal_to<key_type> > &)*this)(
                this->_Kfn(*_Where), this->_Kfn(_Val)))
                {   // found insertion point, back up to it
                ++_Where;
                break;
                }
            else
                {   // discard new list element and return existing
                _Destroy_if_not_nil(_Pnode);
                return (_Pairib(_Make_iter(_Where), false));
                }

        _Unchecked_iterator _Plist = _Buynode_if_nil((_Valty &&)_Val, _Pnode);
        _Unchecked_iterator _Next = _Plist;

        if (!(_Where == ++_Next))   // move element into place
            _Unchecked_splice(_Where, _Plist, _Next);

        _Insert_bucket(_Plist, _Where, _Bucket);
        _Check_size();
        return (_Pairib(_Make_iter(_Plist), true));
        }
    };

template<class _Kty, class _Ty, class _Hasher, class _Keyeq, class _Alloc>
class unordered_map
    : public _Hash<_Umap_traits<_Kty, _Ty, _Uhash_compare<_Kty, _Hasher, _Keyeq>, _Alloc, false> > {
    };

} // namespace std

#pragma intrinsic(_BitScanForward)

typedef unsigned __int64 BitWord;
#pragma pack(push, 4)
struct tagSBV {
    unsigned firstBit;
    BitWord bits;
    tagSBV *next;
};
struct tagSBVNEXTPOS {
    tagSBV *node;
    BitWord remaining;
};
#pragma pack(pop)
struct tagBV;
extern const BitWord BIT_clear_masks[];

unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);

// SbvNextEx(0, pos) as the original has it inline: the next member of the set.
static __forceinline unsigned long NextMember(tagSBVNEXTPOS *pos)
{
    if (!pos->remaining) {
        if (!pos->node)
            return ~0UL;
        pos->node = pos->node->next;
        if (!pos->node)
            return ~0UL;
        pos->remaining = pos->node->bits;
    }
    unsigned long word = (unsigned long)pos->remaining;
    unsigned long base;
    if (word) {
        base = 0;
    } else {
        word = (unsigned long)(pos->remaining >> 32);
        base = 32;
    }
    unsigned long bit;
    if (!_BitScanForward(&bit, word))
        return ~0UL;
    bit += base;
    unsigned long member = pos->node->firstBit + bit;
    pos->remaining &= BIT_clear_masks[member & 63];
    return member;
}

namespace TypeSystem {

typedef std::unordered_map<unsigned int, unsigned int, std::hash<unsigned int>,
    std::equal_to<unsigned int>, UTCPoolAllocator<35, std::pair<unsigned int, unsigned int> > > IndexMap;
typedef std::unordered_map<unsigned int, tagRICHTYPE *, std::hash<unsigned int>,
    std::equal_to<unsigned int>, UTCPoolAllocator<35, std::pair<unsigned int, tagRICHTYPE *> > > LocalTypeMap;
typedef std::unordered_map<unsigned int, tagRICHTYPE *, std::hash<unsigned int>,
    std::equal_to<unsigned int>, UTCPoolAllocator<37, std::pair<unsigned int, tagRICHTYPE *> > > TypeMap;
}
template<int Pool, class T, class Arg> T *Allocate(Arg &&);

namespace TypeSystem {
class TRP {
public:
    virtual void slot_0() = 0;
    virtual void Begin() = 0;
    virtual void slot_8() = 0;
    virtual void End() = 0;
    IndexMap *merged;                           // 4: type index -> the index it was merged to
    tagBV *indices;
    LocalTypeMap *types;                        // c
};

class LookupContext {
public:
    TypeMap *types;
};

class Builder {
public:
    void CreateLocalTI2TypeMap(tagBV *, LookupContext *, TRP *, IndexMap *);
};

// @ 0x10135880 open 82% regalloc: the original is built for speed under a profile, frame align on; with `speed on; counts entry=1000 L3#1=1/9 L8#1=1/20 L10#1=1/3 L13#1=1/3 L15#1=1/9 fill; frame align on` the code agrees but for registers and block order (it keeps the hash of index in ebx, index spilled)
void Builder::CreateLocalTI2TypeMap(tagBV *set, LookupContext *context, TRP *trp, IndexMap *)
{
    IndexMap *merged = trp->merged;
    if (!trp->types)
        trp->types = Allocate<35, LocalTypeMap>(merged->size());
    LocalTypeMap *types = trp->types;

    tagSBVNEXTPOS pos;
    for (unsigned index = SbvNextEx(set, &pos); index != ~0u; index = NextMember(&pos)) {
        IndexMap::iterator it = merged->lower_bound(index);
        if (!(it == merged->end())) {
            unsigned target = it._Ptr->_Myval.second;
            TypeMap::iterator found = context->types->lower_bound(target);
            if (!(found == context->types->end())) {
                tagRICHTYPE *type = found._Ptr->_Myval.second;
                if (type)
                    types->_Insert(std::pair<const unsigned, tagRICHTYPE *>(index, type), std::_Nil());
            }
        }
    }
}
}
