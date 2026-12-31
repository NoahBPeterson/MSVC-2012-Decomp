// Gives the def-range record of a symbol, making it on first use.
#include "tuple.h"
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
namespace CPPCollectionClasses {
template<int Pool> class PooledMemoryAllocator {};
template<class T, unsigned N, class A> class Array {
public:
    T *data;
    unsigned length;
    T inlineData[N];
    char field_pad[0x10 - 8];
    unsigned count;
    void Append(const T &item);
    void Append(const T *const items, unsigned n);
};
}
namespace std {
template<class T> struct _List_simple_types;
template<class T> class _List_val;
template<class T> class _List_const_iterator { public: void *ptr; };
template<class T> class _List_iterator { public: void *ptr; };
template<class T, class A> struct _List_base_types;
template<int, class Base> class _List_alloc;
template<class T, class A> class _List_alloc<0, _List_base_types<T, A> > {
public:
    struct Node { Node *next; Node *prev; T value; };
    Node *head;
    unsigned count;
    _List_alloc(const A &);
};
template<class T, class A> class list : private A, public _List_alloc<0, _List_base_types<T, A> > {
    typedef _List_val<_List_simple_types<T> > Values;
public:
    typedef _List_const_iterator<Values> const_iterator;
    list() : _List_alloc<0, _List_base_types<T, A> >(static_cast<const A &>(*this)) {}
    _List_iterator<Values> erase(const_iterator where);
    unsigned size() const { return this->count; }
    T &front() { return this->head->next->value; }
    void pop_front() { const_iterator first; first.ptr = this->head->next; erase(first); }
};
template<class T, class A> class vector {
public:
    T *first;
    T *last;
    T *end;
    vector() : first(0), last(0), end(0) {}
    unsigned size() const { return last - first; }
    T &operator[](unsigned i) { return first[i]; }
};
}
template<int Pool, class T> class UTCPoolAllocator {};
struct tagLOCBLK;
struct InlinedFrame;
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x18];
    int offset;
    char field_1c[0x10];
    unsigned long typeIndex;
    char field_30[4];
    unsigned char storage;
    char field_35[10];
    unsigned char field_3f;
};
#pragma pack(pop)
namespace OptDbg { struct SymDefRangeInfo; struct InlineeInfo; }
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;
    char field_8[0x18];
    int field_20;
    char field_24[0x1c];
    OptDbg::SymDefRangeInfo *info;
};
struct tagFUNC {
    tagSYMBOL *symbol;
};
struct CV_LVARFLAGS {
    unsigned short fIsParam : 1;
    unsigned short rest : 15;
};
namespace DebugInfoClasses {
class DebugSOptimizedCodeSymbols {
public:
    virtual void EnterInlinee(tagLOCBLK *block, OptDbg::InlineeInfo *inlinee);
    virtual void LeaveInlinee();
    int field_4;
    CPPCollectionClasses::Array<unsigned char, 0x400, CPPCollectionClasses::PooledMemoryAllocator<0> > buffer;
};
}
namespace OptDbg {
struct SymDefRangeInfo {
};
struct InlineeInfo {
    char field_0[0x20];
    unsigned char *first;
    unsigned char *last;
};
struct InlineSite {
    char field_0[0xc];
    unsigned index;
    bool inlined;
};
class CDbgInfoGenerator {
public:
    struct LocBlkList {
        tagLOCBLK *head;
        LocBlkList *next;
        InlinedFrame *frame;
        LocBlkList *child;
    };
    CDbgInfoGenerator(tagFUNC *func, DebugInfoClasses::DebugSOptimizedCodeSymbols *syms);
protected:
    virtual void CollectBinaryAnnotation();
    virtual void GenSymDbgInfoForLocBlk(tagLOCBLK *block);
    SymDefRangeInfo *GetDbgSymbol(tagSYM *sym);
public:
    DebugInfoClasses::DebugSOptimizedCodeSymbols *syms;
    std::vector<InlineeInfo *, UTCPoolAllocator<8, InlineeInfo *> > inlinees;
    tagFUNC *func;
    std::vector<tagLOCBLK *, UTCPoolAllocator<8, tagLOCBLK *> > merged;
    std::list<InlinedFrame *, UTCPoolAllocator<8, InlinedFrame *> > frames;
    std::vector<int, UTCPoolAllocator<8, int> > field_2c;
};
}
template<int Pool, class T, class A1, class A2, class A3> T *__fastcall Allocate(A1 &&a1, A2 &&a2, A3 &&a3);
char *__fastcall und_name_aux(tagSYMBOL *, int, int);
namespace OptDbg {
static __forceinline SymDefRangeInfo *Make(tagSYMBOL *symbol)
{
    unsigned long type = symbol->typeIndex;
    CV_LVARFLAGS flags = { symbol->storage == 1 && (symbol->field_3f & 0xe) == 6 };
    const char *name = und_name_aux(symbol, 0, 1);
    return Allocate<8, SymDefRangeInfo>(name, type, flags);
}
// @ 0x101dcbf0 exact
SymDefRangeInfo *CDbgInfoGenerator::GetDbgSymbol(tagSYM *sym)
{
    SymDefRangeInfo *info = sym->info;
    if (!info) {
        tagSYMBOL *symbol = sym->symbol;
        info = Make(symbol);
        sym->info = info;
    }
    return info;
}
}
