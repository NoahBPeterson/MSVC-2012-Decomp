// Destroys a line-number subsection and gives its buffers back to the pool.
struct tagSYMBOL;
template<int Pool, class T> class UTCPoolAllocator {};
namespace std {
template<class T, class A> class vector {
    T *first, *last, *end;
protected:
    void _Tidy() throw();
public:
    __forceinline ~vector() { _Tidy(); }
};
}
namespace CPPCollectionClasses {
template<int N> class PooledMemoryAllocator {};
template<class A> struct GrowableBuffer {
    void *data;
    unsigned length;
    unsigned size;
    unsigned char ownsBuffer;
    __forceinline ~GrowableBuffer()
    {
        if (ownsBuffer && data)
            ((char *)data)[-8] = 0;
    }
};
template<int Bytes, class A> struct Buffer : GrowableBuffer<A> {
    unsigned char storage[Bytes];
    __forceinline ~Buffer() {}
};
template<class T, int N, class A> struct Array : Buffer<N * sizeof(T), A> {
    unsigned count;
    __forceinline ~Array() {}
    void Append(const T &item);
    void Append(const T items[], unsigned n);
};
}
typedef CPPCollectionClasses::PooledMemoryAllocator<0> PoolAlloc0;
namespace DebugInfoClasses {
template<int N> class SymbolBuffer : public CPPCollectionClasses::Array<unsigned char, N, PoolAlloc0> {
public:
    __forceinline ~SymbolBuffer() {}
};
struct Relocation {
    int kind;
    unsigned offset;
    tagSYMBOL *symbol, *target;
};
class DebugSSubsection {
public:
    int kind;
    SymbolBuffer<1024> bytes;
    CPPCollectionClasses::Array<Relocation, 16, PoolAlloc0> relocations;
    __forceinline ~DebugSSubsection() {}
};
}
namespace TypeSystem { struct Vftable; }
namespace DebugInfoClasses {
struct CV_Line_t { unsigned long offset, flags; };
struct CV_Column_t { unsigned short start, end; };
class DebugSLines {
    void *vftable;
    DebugSSubsection subsection;
    int field_530, field_534, field_538;
    unsigned long file;
    unsigned lineCount, blockSize;
    CPPCollectionClasses::Array<CV_Line_t, 256, PoolAlloc0> lines;
    CPPCollectionClasses::Array<CV_Column_t, 256, PoolAlloc0> columns;
    std::vector<TypeSystem::Vftable *, UTCPoolAllocator<8, TypeSystem::Vftable *> > tables;
public:
    ~DebugSLines();
};
// @ 0x10197770 forced 0,3,6,9,12,10,11,4,5/1,2,7,8
DebugSLines::~DebugSLines()
{
}
}
