// src/optdbg/optdbg.h as fleet session s039 wrote it; its files build with this one
#pragma once
#include "symbol.h"
#include "tuple.h"

// Forward declarations of the compiler's debug-info structures.
struct tagFUNC;
struct tagLOCBLK;
struct CV_LVARFLAGS {
    unsigned short bits;
    CV_LVARFLAGS() : bits(0) {}
    CV_LVARFLAGS(unsigned short b) : bits(b) {}
};
struct CV_LVAR_ADDR_RANGE;
struct CV_LVAR_ADDR_GAP;
enum SYM_ENUM_e { SYM_ENUM_0 = 0 };
struct PooledMemoryAllocatorFreelist {
    PooledMemoryAllocatorFreelist *field_0;
    PooledMemoryAllocatorFreelist *field_4;
    unsigned char field_8;
    char pad_9[3];
    unsigned int field_c;
};
struct DEFRANGESYMHLSL;
struct InlinedFrame;
struct DEFRANGESYMREGISTERREL;

// A symbol-table entry in the symbol table (defined by tuple.h's forward declaration).
#pragma pack(push, 1)
struct tagSYMBOL {
    int field_0;               // +0
    int field_4;               // +4
    unsigned char field_8;     // +8: kind (shared layout with tagSYM)
    unsigned char field_9;
    unsigned short field_a;
    int field_c;               // +0xc
    char field_10[0x35 - 0x10];
    unsigned char field_35;    // +0x35
    unsigned char field_36;    // +0x36
    tagSYM *field_37;          // +0x37 (unaligned on purpose)
};
#pragma pack(pop)

// A symbol-table entry. Offsets are read from the code of 17.00.61030.
#pragma pack(push, 1)
#pragma pack(pop)

enum tagMEMPOOL { MEMPOOL_7 = 7 };
void force();

namespace CPPCollectionClasses {

template<int N> class PooledMemoryAllocator {
protected:
    static void *AllocBytes(unsigned int n);
public:
    static PooledMemoryAllocatorFreelist *GetFreeListInstance(tagMEMPOOL pool);
    friend void ::force();
};

template<int N, class A> class Buffer {
public:
    Buffer() throw();
    void Append(void const *p);
    char data[N + 0x10];
};

template<class A> class String {
public:
    void Append(char const *s);
    int field_0;                // +0
    char *field_4;              // +4
    char field_padding[0x110 - 8];
    char *field_110;            // +0x110
};

template<class T, int N> class Array {
public:
    T *data;
    int count;
};

} // namespace CPPCollectionClasses

namespace DebugInfoClasses { class DebugSOptimizedCodeSymbols; }

namespace ReachingName {
class ReachingNameAnalyzer;
struct ReachingNamingDefInfo;
}

namespace OptDbg {
template<class T, int N> class Array { public: T *data; int count; };
enum RangeAttrib { RANGE_ATTRIB_0 = 0 };
struct SymDefRangeInfo;
class CDbgInfoGenerator {
public:
    struct LocBlkList;
    static tagSYM *GetNormalizedSym(tagSYM *sym);
    static tagSYM *GetBaseRegister(::tagFUNC *func, tagSYM *sym);
    static tagSYM *GetNormalizedSym(Tuple *tuple);
    static tagSYM *GetBaseRegisterOptimized(::tagFUNC *, tagSYM *);
    void AddDefRangeForParamAtEntry(Tuple *);
    void EmitDebugInfo();
    void GenerateProcSym();
    void CollectDefRange(ReachingName::ReachingNamingDefInfo *, tagSYMBOL *, Tuple *, unsigned int);
protected:
    SymDefRangeInfo *GetDbgSymbol(tagSYM *);
    LocBlkList *ScanWorkListForInlineFrame(LocBlkList *);
    virtual void CollectBinaryAnnotation();
    void DiscoverTrackingLocalSyms();
    void ExposeImplicitDefinition(Tuple *);
    void ExposeImplicitDefinition();
    void GenDbgInfoForLocBlk(LocBlkList *);
    LocBlkList *GenLocBlkWorkList();
    virtual void GenSymDbgInfoForLocBlk(tagLOCBLK *);
    void GenerateDefRangeSym(SYM_ENUM_e, unsigned int, unsigned int, Array<CV_LVAR_ADDR_RANGE, 0x40> &, tagSYMBOL *);
    void GenerateFileStaticSym(unsigned long, CV_LVARFLAGS, char const *, char const *);
    void GenerateLocalSym(unsigned long, CV_LVARFLAGS, char const *);
    void GenerateSDefRangeSym(SymDefRangeInfo *);
    void GenerateSLocalSyms();
private:
    void EmitEnregGlobalsAndStatics();
    void EmitSavedSepCodeSymInfo();
};
class BinaryAnnotationEmitter {
public:
    void CollectBinaryAnnotation(bool);
    void VisitingTuple(Tuple *, unsigned long, int, int);
};

struct SymDefRangeInfo {
    CPPCollectionClasses::Buffer<0x100, CPPCollectionClasses::PooledMemoryAllocator<8> > base; // +0
    int field_110;
    unsigned int field_114;
    unsigned short field_118;
    char pad_11a[2];
    CPPCollectionClasses::Buffer<0x700, CPPCollectionClasses::PooledMemoryAllocator<8> > buffer2; // +0x11c
    int field_82c;
    SymDefRangeInfo(char const *name, unsigned long arg, CV_LVARFLAGS flags);
    void Append(char const *s);
    void AddReachingNameRanges(SYM_ENUM_e, unsigned int, unsigned int, tagSYMBOL *, unsigned int, unsigned int, RangeAttrib);
};

struct ReachingNameRange {
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    int field_14;
    int field_18;
    bool operator<(const ReachingNameRange &o) const;
};
}

namespace CodeViewInfo {
class BinaryAnnotation {
public:
    void AddLine(unsigned long, unsigned long, unsigned long);
private:
    void EncodeOneLine(bool);
    void Encode(unsigned long);
public:
    unsigned int field_0;
    unsigned int field_4;
    unsigned int field_8;
    unsigned int field_c;
    unsigned int field_14;
    unsigned int field_18;
    unsigned int field_1c;
};
}

// Functions the compiler calls from these helpers.
tagSYM * __fastcall SSGetBESym(tagSYMBOL *sym);
char * __fastcall und_name_aux(tagSYMBOL *, int, int);
int __fastcall GetSymbolTag(Tuple *t);
