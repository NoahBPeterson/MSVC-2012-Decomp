// @ 0x1023de70 exact
// std::pair<unsigned char const * const, LocalSymInfo>::`scalar deleting destructor'.
// LocalSymInfo's range vector is the vector<unsigned char, UTCPoolAllocator<8, unsigned char> >
// instantiation (pool 8 mangles as $07). The allocator's deallocate is empty, so the delete
// half is gone.
template <int Pool, class T> class UTCPoolAllocator {};

namespace std {
template <class T, class A> class vector {
    T *first, *last, *end;
protected:
    void _Tidy();
public:
    __forceinline ~vector() { _Tidy(); }
    static void operator delete(void *) {}
};

template <class T1, class T2> class pair {
public:
    T1 first;
    T2 second;
    static void operator delete(void *) {}
};
}

struct LocalSymInfo {
    unsigned field_0;
    std::vector<unsigned char, UTCPoolAllocator<8, unsigned char> > ranges;
};

std::pair<unsigned char const * const, LocalSymInfo> *subq_1023de70_p;

void subq_1023de70_probe()
{
    delete subq_1023de70_p;
}
