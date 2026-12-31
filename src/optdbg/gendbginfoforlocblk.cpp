// Writes the debug info of a lexical block and its children, inside its inline site when it has one.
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
namespace OptDbg { struct SymDefRangeInfo; struct InlineeInfo; class CDbgInfoGenerator; }
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;
    unsigned char kind;
    char field_9[0x17];
    int field_20;
    char field_24[0x14];
    int field_38;
    int field_3c;
    OptDbg::SymDefRangeInfo *info;
    int field_44;
    int field_48;
    char field_4c[0x18];
};
struct tagFUNC {
    tagSYMBOL *symbol;
    char field_4[0x24];
    tagLOCBLK *blocks;
    char field_2c[0x40];
    int field_6c;
    char field_70[4];
    tagSYM *field_74;
    tagSYM *field_78;
    char field_7c[0x68];
    unsigned field_e4;
    char field_e8[4];
    tagSYMBOL *field_ec;
    char field_f0[4];
    unsigned short field_f4;
};
struct CV_LVARFLAGS {
    unsigned short fIsParam : 1;
    unsigned short rest : 15;
};
namespace DebugInfoClasses {
class DebugSSubsection {
    friend class OptDbg::CDbgInfoGenerator;
public:
    int field_0;
    CPPCollectionClasses::Array<unsigned char, 0x400, CPPCollectionClasses::PooledMemoryAllocator<0> > buffer;
};
class DebugSOptimizedCodeSymbols {
public:
    virtual void EnterInlinee(tagLOCBLK *block, OptDbg::InlineeInfo *inlinee);
    virtual void LeaveInlinee();
    DebugSSubsection sub;
};
}
namespace OptDbg {
struct SymDefRangeInfo {
    const char *name;
    char field_4[0x110];
    unsigned long type;
    CV_LVARFLAGS flags;
    char field_11a[0x712];
    int ranges;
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
    static tagSYM *GetNormalizedSym(Tuple *t);
    static tagSYM *GetNormalizedSym(tagSYM *sym);
protected:
    void ExposeImplicitDefinition(Tuple *t);
    void ExposeImplicitDefinition();
    virtual void CollectBinaryAnnotation();
    virtual void GenSymDbgInfoForLocBlk(tagLOCBLK *block);
    void GenDbgInfoForLocBlk(LocBlkList *list);
public:
    DebugInfoClasses::DebugSOptimizedCodeSymbols *syms;
    std::vector<InlineeInfo *, UTCPoolAllocator<8, InlineeInfo *> > inlinees;
    tagFUNC *func;
    std::vector<tagLOCBLK *, UTCPoolAllocator<8, tagLOCBLK *> > merged;
    std::list<InlinedFrame *, UTCPoolAllocator<8, InlinedFrame *> > frames;
    std::vector<tagSYM *, UTCPoolAllocator<8, tagSYM *> > enregistered;
    int sepCode;
    unsigned long sepCodeParent;
};
}
namespace OptDbg {
// @ 0x101dbf10 exact
void CDbgInfoGenerator::GenDbgInfoForLocBlk(LocBlkList *list)
{
    tagLOCBLK *block = list->head;
    bool entered = false;
    InlineSite *site = ((InlineSite **)block)[4];
    if (site && site->inlined) {
        InlineeInfo *inlinee = inlinees[site->index - 1];
        if (inlinee->last - inlinee->first) {
            syms->EnterInlinee(block, inlinee);
            entered = true;
        }
    }
    if (!site || entered)
        GenSymDbgInfoForLocBlk(list->head);
    for (list = list->child; list; list = list->next)
        GenDbgInfoForLocBlk(list);
    if (site && site->inlined && entered) {
        syms->LeaveInlinee();
        site->index = 0;
    }
}
}
