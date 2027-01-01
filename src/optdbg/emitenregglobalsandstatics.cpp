// build: /GS
// Writes the records of the enregistered globals and statics: locals for function statics, file statics for the rest.
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
#include "fesymbol.h"
#include "module.h"
#include "func.h"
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
    void clear();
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
    void clear();
    unsigned size() const { return last - first; }
    T &operator[](unsigned i) { return first[i]; }
};
}
template<int Pool, class T> class UTCPoolAllocator {};
struct tagLOCBLK;
struct InlinedFrame;
class IdScopeManager {
public:
    unsigned long EncodeIdCrossScope(tagMOD *mod, bool, unsigned long id);
};
namespace OptDbg { struct InlineSite; }
struct tagLOCSYM {
    tagLOCSYM *next;
    tagSYMBOL *symbol;
};
struct tagLOCBLK {
    int field_0;
    tagLOCSYM *syms;
    int field_8;
    int field_c;
    OptDbg::InlineSite *site;
};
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
struct CV_LVARFLAGS {
    unsigned short fIsParam : 1;
    unsigned short rest : 8;
    unsigned short fIsEnregGlob : 1;
    unsigned short fIsEnregStat : 1;
    unsigned short unused : 5;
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
    int field_0;
    tagSYMBOL *inlinee;
    char field_8[4];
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
    void GenerateFileStaticSym(unsigned long type, CV_LVARFLAGS flags, const char *name, const char *file);
    void GenerateSDefRangeSym(SymDefRangeInfo *info);
    void ExposeImplicitDefinition(Tuple *t);
    void ExposeImplicitDefinition();
    virtual void CollectBinaryAnnotation();
    virtual void GenSymDbgInfoForLocBlk(tagLOCBLK *block);
    void GenerateLocalSym(unsigned long type, CV_LVARFLAGS flags, const char *name);
private:
    void EmitEnregGlobalsAndStatics();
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
#include <malloc.h>
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned codePage, unsigned long flags, const wchar_t *wide, int wideCount,
    char *multi, int multiCount, const char *defaultChar, int *usedDefault);
namespace OptDbg {
// @ 0x101dba70 forced frame align pad
void CDbgInfoGenerator::EmitEnregGlobalsAndStatics()
{
    for (unsigned i = enregistered.size(); i != 0;) {
        tagSYM *sym = enregistered[--i];
        SymDefRangeInfo *info = sym->info;
        if (!info || info->flags.fIsEnregStat || !info->ranges)
            continue;
        tagMOD *mod = sym->symbol->mod;
        unsigned long type = info->type;
        tagMOD *home = func->symbol->mod;
        if (mod != home)
            type = home->idScopes->EncodeIdCrossScope(mod, false, type);
        info->flags.fIsEnregGlob = 1;
        if (sym->kind == 7)
            GenerateLocalSym(type, info->flags, info->name);
        else {
            int size = WideCharToMultiByte(65001, 0, (const wchar_t *)mod->file_8, -1, 0, 0, 0, 0);
            char *file = (char *)_alloca(size);
            WideCharToMultiByte(65001, 0, (const wchar_t *)mod->file_8, -1, file, size, 0, 0);
            CV_LVARFLAGS &flags = info->flags;
            flags.fIsEnregStat = 1;
            GenerateFileStaticSym(type, flags, info->name, file);
        }
        GenerateSDefRangeSym(info);
    }
}
}
