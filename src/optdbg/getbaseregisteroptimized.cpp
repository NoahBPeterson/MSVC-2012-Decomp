// build: ltcg
// Gives the base register of a symbol only when optimized code can address the symbol through it.
#include "accessors.h"
#include "context.h"
CHECKED_READ(symbol)
// Gives the base register of a symbol unless the frame register is used and the symbol and its normalized form agree.
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    int line;
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
};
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
    unsigned char field_40;
    unsigned char field_41;
    unsigned char field_42;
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
    static tagSYM *GetBaseRegister(tagFUNC *func, tagSYM *sym);
    static tagSYM *GetBaseRegisterOptimized(tagFUNC *func, tagSYM *sym);
protected:
    void ExposeImplicitDefinition(Tuple *t);
    void ExposeImplicitDefinition();
    virtual void CollectBinaryAnnotation();
    virtual void GenSymDbgInfoForLocBlk(tagLOCBLK *block);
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
#define IS_PARAM(s) ((s)->storage == 1 && ((s)->field_3f & 0xe) == 6)
namespace OptDbg {
// 0x101dcb20, matched in src/optdbg/basereg.cpp; here so that whole-program code generation sees it.
__declspec(noinline) tagSYM *CDbgInfoGenerator::GetBaseRegister(tagFUNC *func, tagSYM *sym)
{
    tagSYMBOL *symbol = sym->symbol;
    if (symbol->storage == 1 && ((symbol->field_3f & 0xe) == 6 || (symbol->field_42 & 0x80)))
        return func->field_78;
    return func->field_74;
}
static __forceinline int IsStacked(tagSYM *sym) { return sym->kind == 5; }
// @ 0x101dcb40 forced 0,1,2,11,3,4,5,6,7,8,9,10,12,13
tagSYM *CDbgInfoGenerator::GetBaseRegisterOptimized(tagFUNC *func, tagSYM *sym)
{
    tagSYM *base = GetBaseRegister(func, sym);
    int framed = func->field_74 != func->field_78;
    if (base != &tlsContext.registers[5])
        return base;
    if (framed && (IsStacked(sym) != IsStacked(GetNormalizedSym(sym)) || IS_PARAM(Read_symbol(sym)) != IS_PARAM(GetNormalizedSym(sym)->symbol)))
        return base;
    return 0;
}
}
