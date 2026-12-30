// @ 0x101e0c20 forced inline ??$_Fn@V?$UTCPoolAllocator@$08U?$_List_node@U?$pair@$$CBU?$pair@KK@std@@PAUtagBV@@@std@@PAX@std@@@@U?$pair@$$CBU?$pair@KK@std@@PAUtagBV@@@std@@U?$pair@U?$pair@KK@std@@PAUtagBV@@@3@@_Alloc_construct@std@@SIXU_Wrap_int@1@AAV?$UTCPoolAllocator@$08U?$_List_node@U?$pair@$$CBU?$pair@KK@std@@PAUtagBV@@@std@@PAX@std@@@@PAU?$pair@$$CBU?$pair@KK@std@@PAUtagBV@@@1@$$QAU?$pair@U?$pair@KK@std@@PAUtagBV@@@1@@Z no
// build: ltcg
#include "bitvector.h"
#include <unordered_map>
#include <utility>

// The compiler's pool allocator as the public names spell it; its members live in other
// translation units, so only the declarations are reproduced here (construct stays a call).
template <int Pool, class T>
class UTCPoolAllocator {
public:
    typedef T value_type;
    typedef T *pointer;
    typedef const T *const_pointer;
    typedef T &reference;
    typedef const T &const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef UTCPoolAllocator<Pool, U> other; };

    UTCPoolAllocator() {}
    template <class U> UTCPoolAllocator(const UTCPoolAllocator<Pool, U> &) {}
    pointer allocate(size_type n) const;
    pointer allocate(size_type n, const void *) const;
    void deallocate(pointer, size_type) const;
    size_type max_size() const;
    pointer address(reference r) const;
    const_pointer address(const_reference r) const;
    void construct(pointer p, const T &v) const;
    template <class U> void construct(pointer p, U &&v) const;
    void destroy(pointer p) const;
};

template <int P, class T, int Q, class U>
inline bool operator==(const UTCPoolAllocator<P, T> &, const UTCPoolAllocator<Q, U> &) { return true; }
template <int P, class T, int Q, class U>
inline bool operator!=(const UTCPoolAllocator<P, T> &, const UTCPoolAllocator<Q, U> &) { return false; }

struct SymRegPairHash {
    size_t operator()(const std::pair<unsigned long, unsigned long> &p) const
    {
        return p.first + (p.second << 16);
    }
};
typedef std::pair<unsigned long, unsigned long> SymRegPair;

template class std::unordered_map<SymRegPair, tagBV *, SymRegPairHash, std::equal_to<SymRegPair>, UTCPoolAllocator<9, std::pair<SymRegPair, tagBV *> > >;
