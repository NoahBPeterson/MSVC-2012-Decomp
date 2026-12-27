// Builds the debug info of the function: flow graph, symbol reset, reaching names, then the local symbols.
#include "context.h"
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
    void clear() throw();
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
    void clear() throw();
    unsigned size() const { return last - first; }
    T &operator[](unsigned i) { return first[i]; }
protected:
    void _Tidy() throw();
};
}
template<int Pool, class T> class UTCPoolAllocator {};
struct tagLOCBLK;
struct InlinedFrame;
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[8];
    struct tagMOD *mod;
    char field_c[0xc];
    int offset;
    char field_1c[0x10];
    unsigned long typeIndex;
    char field_30[4];
    unsigned char storage;
    char field_35[6];
    unsigned bits;
    unsigned char field_3f;
    unsigned char field_40;
    unsigned char field_41;
    unsigned char field_42;
    char field_43[0x1c];
    unsigned long field_5f;
};
#pragma pack(pop)
class IdScopeManager {
public:
    unsigned long EncodeIdCrossScope(tagMOD *mod, bool, unsigned long id);
};
struct tagMOD {
    char field_0[8];
    const wchar_t *file;
    char field_c[0x2bc];
    IdScopeManager *idScopes;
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
    void EmitDebugInfo();
protected:
    void ExposeImplicitDefinition(Tuple *t);
    void ExposeImplicitDefinition();
    void RepairIsParam();
    void DiscoverTrackingLocalSyms();
    virtual void CollectBinaryAnnotation();
    virtual void GenSymDbgInfoForLocBlk(tagLOCBLK *block);
    void GenerateSLocalSyms() throw();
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
struct tagFLOWGRAPH;
void __fastcall FgBuildFlowGraphMinimal(tagFUNC *func, bool);
int __fastcall FgNumberBlocksHelper(tagFLOWGRAPH *graph, tagSYMBOL *symbol, int);
void __fastcall LoMakeFormalRegisterParamsExplicit(tagFUNC *func);
struct tagSYMCHUNK {
    tagSYMCHUNK *next;
    tagSYM *end;
    int field_8;
    tagSYM syms[1];
};
struct tagSYMTAB {
    char field_0[0x10];
    tagSYMCHUNK *chunks;
};
namespace ReachingName {
// The map's node list and bucket vector; the linker folded their clear and _Tidy into these instances.
struct Nodes : std::list<Tuple *, UTCPoolAllocator<8, Tuple *> > {
    __forceinline ~Nodes() { clear(); }
};
struct Buckets : std::vector<unsigned char, UTCPoolAllocator<8, unsigned char> > {
    __forceinline ~Buckets() { _Tidy(); }
};
class ReachingNameAnalyzer {
public:
    ReachingNameAnalyzer(tagFUNC *func, OptDbg::CDbgInfoGenerator *dbg);
    void AnalyzeNamingDefAndCollectDefRanges() throw();
    Nodes nodes;
    Buckets buckets;
    char field_14[0x24];
    __forceinline ~ReachingNameAnalyzer() {}
};
}
namespace OptDbg {
// @ 0x101db980 forced conv ?FgBuildFlowGraphMinimal@@YIXPAUtagFUNC@@_N@Z dead=1; frame align pad
void CDbgInfoGenerator::EmitDebugInfo()
{
    tlsContext.tls_dc54 = 1;
    tlsContext.rebuilding = 1;
    FgBuildFlowGraphMinimal(func, true);
    tlsContext.rebuilding = 0;
    tlsContext.tls_dc54 = 0;
    FgNumberBlocksHelper(*(tagFLOWGRAPH **)((char *)func + 8), func->symbol, 1);
    for (tagSYMCHUNK *chunk = ((tagSYMTAB *)tlsContext.symtab)->chunks; chunk; chunk = chunk->next)
        for (tagSYM *sym = chunk->syms; sym < chunk->end; sym++)
            if (sym->kind != 0x10) {
                sym->field_38 = 0;
                sym->field_3c = 0;
                sym->info = 0;
                sym->field_48 = 0;
                sym->field_44 = 0;
            }
    for (unsigned i = 0; i < 364; i++) {
        tlsContext.registers[i].field_38 = 0;
        tlsContext.registers[i].info = 0;
    }
    RepairIsParam();
    ExposeImplicitDefinition();
    DiscoverTrackingLocalSyms();
    LoMakeFormalRegisterParamsExplicit(func);
    ReachingName::ReachingNameAnalyzer analyzer(func, this);
    analyzer.AnalyzeNamingDefAndCollectDefRanges();
    GenerateSLocalSyms();
}
}
