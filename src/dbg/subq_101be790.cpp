// @ 0x101be790 exact
// std::vector<unsigned long, UTCPoolAllocator<4, unsigned long> >::`scalar deleting destructor'.
// Its _Tidy call goes to the vector<unsigned char, UTCPoolAllocator<8, unsigned char> >
// instantiation: the two _Tidy bodies are identical and the original build kept one
// COMDAT for both. The allocator's deallocate is empty, so the delete half is gone.
template<int Pool, class T> class UTCPoolAllocator {};

namespace std {
template<class T, class A> class vector {
    T *first, *last, *end;
protected:
    void _Tidy();
    template<class U, class B> friend class vector;
public:
    __forceinline ~vector() { _Tidy(); }
    static void operator delete(void *) {}
};
}

template<>
__forceinline std::vector<unsigned long, UTCPoolAllocator<4, unsigned long> >::~vector()
{
    reinterpret_cast<std::vector<unsigned char, UTCPoolAllocator<8, unsigned char> > *>(this)->_Tidy();
}

std::vector<unsigned long, UTCPoolAllocator<4, unsigned long> > *subq_101be790_p;

void subq_101be790_probe()
{
    delete subq_101be790_p;
}
