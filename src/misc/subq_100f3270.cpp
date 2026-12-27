// build: /EHs-c-
// misc.obj: the summary of how long every function took to compile, slowest first for the outliers. It only runs when
// the switch g_103e815c is set, so in the original all of it is cold.
#include <math.h>
#include "pool.h"
#pragma intrinsic(sqrt)

// The parts of the C++ library that the function uses, under the library's names. The small members are __forceinline
// because this compiler does not inline the library's own when it is given a profile; the original has them inlined.
namespace std {
struct _Iterator_base0 { };
template <class T> struct less;
template <class T> struct _Simple_types {
    typedef T value_type;
};
template <class T> struct _Tree_simple_types {
    typedef T value_type;
};

template <class T, class VoidPtr> struct _Tree_node {
    _Tree_node *_Left, *_Parent, *_Right;
    char _Color, _Isnil;
    T _Myval;                       // 0x10 for the map below
};

template <class Types> class _Tree_val {
public:
    typedef typename Types::value_type value_type;
    typedef _Tree_node<value_type, void *> *_Nodeptr;
    _Nodeptr _Myhead;
    size_t _Mysize;
};

template <class Tree, class Base = _Iterator_base0> class _Tree_unchecked_const_iterator : public Base {
public:
    typename Tree::_Nodeptr _Ptr;
    _Tree_unchecked_const_iterator &operator++();
};

template <class Tree> class _Tree_const_iterator : public _Tree_unchecked_const_iterator<Tree> {
public:
    typedef typename Tree::value_type value_type;
    __forceinline _Tree_const_iterator(typename Tree::_Nodeptr node) { this->_Ptr = node; }
    __forceinline const value_type &operator*() const { return this->_Ptr->_Myval; }
    __forceinline const value_type *operator->() const { return &this->_Ptr->_Myval; }
    __forceinline _Tree_const_iterator &operator++()
    {
        _Tree_unchecked_const_iterator<Tree>::operator++();
        return *this;
    }
    __declspec(noinline) bool operator==(const _Tree_const_iterator &other) const { return this->_Ptr == other._Ptr; }
    __declspec(noinline) bool operator!=(const _Tree_const_iterator &other) const { return !(*this == other); }
};

template <class Key, class T, class Less, class Alloc> class map : public _Tree_val<_Tree_simple_types<pair<Key const, T> > > {
public:
    typedef _Tree_const_iterator<_Tree_val<_Tree_simple_types<pair<Key const, T> > > > const_iterator;
    __forceinline const_iterator begin() const { return const_iterator(this->_Myhead->_Left); }
    __forceinline const_iterator end() const { return const_iterator(this->_Myhead); }
    __forceinline size_t size() const { return this->_Mysize; }
};

template <class Types> class _Vector_val {
public:
    typedef typename Types::value_type value_type;
    value_type *_Myfirst;
    value_type *_Mylast;
    value_type *_Myend;
};

template <class Vector> class _Vector_const_iterator {
public:
    typename Vector::value_type *_Ptr;
    __declspec(noinline) bool operator==(const _Vector_const_iterator &other) const { return this->_Ptr == other._Ptr; }
    __declspec(noinline) bool operator!=(const _Vector_const_iterator &other) const { return !(*this == other); }
};

template <class Vector> class _Vector_iterator : public _Vector_const_iterator<Vector> {
public:
    __forceinline _Vector_iterator(typename Vector::value_type *p) { this->_Ptr = p; }
    __forceinline typename Vector::value_type &operator*() const { return *this->_Ptr; }
    __forceinline _Vector_iterator &operator++()
    {
        ++this->_Ptr;
        return *this;
    }
};

template <class T, class Alloc> class vector : public _Vector_val<_Simple_types<T> > {
public:
    typedef _Vector_iterator<_Vector_val<_Simple_types<T> > > iterator;
    __forceinline vector()
    {
        this->_Myfirst = 0;
        this->_Mylast = 0;
        this->_Myend = 0;
    }
    __forceinline ~vector() { _Tidy(); }
    __forceinline iterator begin() { return iterator(this->_Myfirst); }
    __forceinline iterator end() { return iterator(this->_Mylast); }
    void reserve(size_t count);
    void push_back(T &&value);

protected:
    void _Tidy();
};

template <class Iterator, class Less> void sort(Iterator first, Iterator last, Less less);
}

#pragma pack(push, 1)
struct tagFUNC {
    char field_0[0xcf];
    unsigned instrs;                // 0xcf, printed as the number of instructions
};
#pragma pack(pop)

struct tagSYMBOL {
    int field_0;
    const char *name;               // 0x04
    char field_8[0x18];
    unsigned flags;                 // 0x20; 0x400000: an initializer that is compiled serially
    char field_24[0x34];
    tagFUNC *func;                  // 0x58
};

union _LARGE_INTEGER {
    struct { unsigned LowPart; int HighPart; };
    __int64 QuadPart;
};

class MTDependencyGraph {
public:
    char field_0[8];
    bool field_8;
};
class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled {
public:
    T value;
};
extern AccessControlled<MTDependencyGraph *, ValidateNoWorkerWrite> g_MTDependencyGraph;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e815c;              // print the summary
int __cdecl dbprint(const char *format, ...);
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceFrequency(_LARGE_INTEGER *frequency);

typedef std::map<tagSYMBOL *, std::pair<_LARGE_INTEGER, _LARGE_INTEGER>, std::less<tagSYMBOL *>,
    UTCPoolAllocator<48, std::pair<tagSYMBOL *, std::pair<_LARGE_INTEGER, _LARGE_INTEGER> > > > TimingMap;

// The comparison is a lambda in the original, whose name is a hash of the source; it is declared under that name.
#pragma warning(disable:4483)
class __identifier("<lambda_9fa8879af373473040e07f1e47e60646>") {
public:
    template <class T> bool operator()(const T &left, const T &right) const;      // left.seconds > right.seconds
};

typedef __identifier("<lambda_9fa8879af373473040e07f1e47e60646>") SlowerFirst;
struct NoCapture { };              // an instance of a class with a lambda's name cannot be constructed, so it is cast from this

// @ 0x100f3270 forced 0,33/1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32; counts entry=0 bi@41.0=0:0:0 bi@109.0=0:0:0 bi@133.0=0:0:0 bi@169.0=0:0:0 bi@209.0=0:0:0 fill; speed off; shrinkwrap off; frame align pad
void GenerateCodeGenSummary(const TimingMap &timings, __int64 elapsed)
{
    if (!g_103e815c.value)
        return;

    struct TimingInfo {
        tagSYMBOL *symbol;
        double seconds;
    };
    typedef std::vector<TimingInfo, UTCPoolAllocator<8, TimingInfo> > TimingVector;

    _LARGE_INTEGER counter;
    QueryPerformanceFrequency(&counter);
    double frequency = (double)counter.QuadPart;
    double elapsedSeconds = (double)elapsed / frequency;
    size_t count = timings.size();
    TimingVector infos;
    infos.reserve(count);
    dbprint("Code Generation Summary\n");

    double serialSeconds = 0;
    double total = 0;
    // the block of its own ends the iterator's scope with the loop, which decides who shares its stack slot
    {
        for (auto timing = timings.begin(), last = timings.end(); timing != last; ++timing) {
            double seconds = (double)(timing->second.second.QuadPart - timing->second.first.QuadPart) / frequency;
            total += seconds;
            TimingInfo info;
            info.symbol = timing->first;
            info.seconds = seconds;
            infos.push_back((TimingInfo &&)info);
        }
    }

    std::sort(infos.begin(), infos.end(),
              reinterpret_cast<const SlowerFirst &>(static_cast<const NoCapture &>(NoCapture())));

    double average = total / count;
    dbprint("\tTotal Function Count: %Iu\n", count);
    dbprint("\tElapsed Time: %.3f sec\n", elapsedSeconds);
    dbprint("\tTotal Compilation Time: %.3f sec\n", total);
    dbprint("\tEfficiency: %.1f%%\n", total * 100.0 / elapsedSeconds);
    dbprint("\tAverage time per function: %.3f sec\n", average);

    double variance = 0;
    for (auto &info : infos) {
        double difference = info.seconds - average;
        variance += difference * difference;
    }
    double deviation = sqrt(variance / count);

    int outliers = 0;
    for (auto &info : infos) {
        if (info.seconds - average > deviation * 2.0)
            outliers++;
    }
    if (outliers > 0) {
        dbprint("\tAnomalistic Compile Times: %d\n", outliers);
        for (auto &info : infos) {
            if (info.seconds - average > deviation * 2.0)
                dbprint("\t\t%s: %.3f sec, %u instrs\n", info.symbol->name, info.seconds,
                        info.symbol->func ? info.symbol->func->instrs : 0);
        }
    }

    if (g_MTDependencyGraph.value->field_8) {
        int serial = 0;
        for (auto &info : infos) {
            if (info.symbol->flags & 0x400000) {
                serial++;
                serialSeconds += info.seconds;
            }
        }
        if (serial > 0) {
            dbprint("\tSerialized Initializer Count: %d\n", serial);
            dbprint("\tSerialized Initializer Time: %.3f sec\n", serialSeconds);
        }
    }
    dbprint("\n");
}
