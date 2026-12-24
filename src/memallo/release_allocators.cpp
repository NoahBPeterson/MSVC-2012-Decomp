// build: ltcg
// Frees the pools of every allocator, at the end of the compilation.
struct MEMALLO;
void realfreeallpools(MEMALLO *allocator);

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled {
public:
    T value;
};

#pragma warning(disable: 4483)          // __identifier with a string
// The class of a lambda in the original, under the name the compiler gave it. It captures nothing. A class with this name
// cannot be constructed, only copied.
class __identifier("<lambda_37e09a82e5576e7dadd302889fe8f668>") {
public:
    void operator()(MEMALLO *allocator) const { realfreeallpools(allocator); }
};
typedef __identifier("<lambda_37e09a82e5576e7dadd302889fe8f668>") ReleaseAllocator;

template<unsigned Pool, class T> class UTCPoolAllocator;
namespace std {
    template<class T, class A> class vector {
    public:
        T *first;
        T *last;
        T *end;
    };

    // @ 0x100fb490 exact
    template<class It, class F> __declspec(noinline) void _For_each(It first, It last, F &f)
    {
        for (; first != last; ++first)
            f(*first);
    }

    template<class It, class F> __forceinline F for_each(It first, It last, F f)
    {
        _For_each(first, last, f);
        return f;
    }
}

struct MEMALLO {
    typedef std::vector<MEMALLO *, UTCPoolAllocator<48, MEMALLO *> > Allocators;
    static AccessControlled<Allocators *, ValidateNoWorkerWrite> allocators;
    // @ 0x100fb460 exact
    template<class F> static __declspec(noinline) F ForEachAllocator(F f)
    {
        return std::for_each(allocators.value->first, allocators.value->last, f);
    }
};

// The call that the original has in CC2::XObjHandler6::IObjFileForFile. Only a call from a function makes the compiler
// return the lambda in al; an explicit instantiation returns it through a hidden pointer.
void ReleaseAllocators()
{
    char lambda = 0;
    MEMALLO::ForEachAllocator(*(ReleaseAllocator *)&lambda);
}
