// src/optdbg/optdbg.h as fleet session s038 wrote it; its files build with this one
// Declarations reconstructed from the code of optdbg.obj. New members and classes are appended as functions need them.
#pragma once
#include "symbol.h"
#include <vector>
#include <list>
#include "tuple.h"
#include "pool.h"

struct InlinedFrame;
struct tagSYM;
struct tagLOCBLK {
    tagSYM *sym;                                    // +0
    tagLOCBLK *next;                                // +4
    char field_8[8];                                // +8
    void *field_10;                                 // +0x10
};

struct CV_LVAR_ADDR_GAP { char field_0[4]; };
struct CV_LVAR_ADDR_RANGE { char field_0[8]; };
struct CV_LVARFLAGS { unsigned short field_0; };

enum tagMEMPOOL { MEMPOOL_FIRST = 0 };
struct PooledMemoryAllocatorFreelist { int field_0; };

namespace CPPCollectionClasses {

template <class Alloc> struct GrowableBuffer {
    char *data;                                     // +0
    unsigned size;                                  // +4
    unsigned capacity;                              // +8
    bool owns;                                      // +0xc
protected:
    void AllocBuffer(unsigned cb, bool keep, bool zero);
    void Grow(unsigned cb);
public:
    void Append(const void *src, unsigned cb, void **start);
};

template <int N, class Alloc> struct Buffer {
    char *current;                                  // +0
    unsigned used;                                  // +4
    unsigned capacity;                              // +8
    bool flag;                                      // +0xc
    char field_d[3];                                // padding so the storage starts at 0x10
    char storage[N];                                // +0x10
    Buffer();
};

template <class T, int N, class Alloc> struct Array : GrowableBuffer<Alloc> {
    T storage[N];                                   // +0x10
    unsigned count;                                 // +0x10 + N*sizeof(T)
    void Append(const T &value);
    void Append(const T &value, unsigned n);
};

template <class T, int N, class Alloc> struct SortedArray : Array<T, N, Alloc> {
protected:
    static int __cdecl Compare(const void *a, const void *b);
public:
    void Sort();
};

template <int N> class PooledMemoryAllocator {
    template <class> friend struct GrowableBuffer;
protected:
    static void *AllocBytes(unsigned cb);
public:
    static PooledMemoryAllocatorFreelist *GetFreeListInstance(tagMEMPOOL pool);
};

} // namespace CPPCollectionClasses

struct DEFRANGESYMREGISTERREL {
    unsigned short field_0;
    unsigned short field_2;
    unsigned short field_4;
    unsigned short flag : 1;
    unsigned short reserved : 3;
    unsigned short reg : 12;
};

void UnpackUdtMember(DEFRANGESYMREGISTERREL &rel, unsigned value);

template <int Pool, class T, class A, class B>
T *Allocate(A &&func, B &&syms);

struct tagFUNC;
struct tagSYM;
struct tagSYMBOL;
enum SYM_ENUM_e { SYM_ENUM_ZERO = 0 };

namespace DebugInfoClasses {
class DebugSSymbols {
public:
    void db_entry(tagFUNC *func, bool emit);
};
class DebugSOptimizedCodeSymbols : public DebugSSymbols {
public:
    char field_0[4];
    void db_entry(tagFUNC *func);
};
}

namespace CodeViewInfo {

struct BinaryAnnotation {
    unsigned state;                                 // +0
    int field_4;                                    // +4
    char field_8[8];                                // +8
    unsigned long field_10;                         // +0x10
    int field_14;                                   // +0x14
    int field_18;                                   // +0x18
    int field_1c;                                   // +0x1c
    std::vector<unsigned char, UTCPoolAllocator<8, unsigned char> > bytes;  // +0x20
    BinaryAnnotation();
    bool SwitchFile(unsigned long file);
    void Finish(bool emit);
    void AddLine(unsigned long a, unsigned long b, unsigned long c);
private:
    void Encode(unsigned long value);
    void EncodeOneLine(bool emit);
public:
};

unsigned EncodeSignedInt32(int value);
unsigned CVCompressData(unsigned value, void *out);

} // namespace CodeViewInfo

struct tagFUNC {

    int field_0;                                    // +0
    void *field_4;                                  // +4
    void *field_8;                                  // +8
    char field_c[0x28];                             // +0xc
    unsigned char field_34;                         // +0x34
    char field_35[0xa];                             // +0x35
    unsigned char field_3f;                         // +0x3f
    char field_40[2];                               // +0x40
    unsigned char field_42;                         // +0x42
    char field_43[0x31];                            // +0x43
    void *field_74;                                 // +0x74
    void *field_78;                                 // +0x78
};

namespace OptDbg {

struct ReachingNameRange {
    int field_0;                                    // +0
    int field_4;                                    // +4
    int field_8;                                    // +8
    int field_c;                                    // +0xc
    int field_10;                                   // +0x10
    int field_14;                                   // +0x14
    int field_18;                                   // +0x18
    int ProgramKindPriority() const;
    bool operator<(const ReachingNameRange &other) const;
    bool operator==(const ReachingNameRange &other) const;
};

enum RangeAttrib { RangeAttrib_ZERO = 0 };

struct SymDefRangeInfo {
public:
    char field_0[0x11c];
    CPPCollectionClasses::Array<ReachingNameRange, 0x40, CPPCollectionClasses::PooledMemoryAllocator<8> > ranges; // +0x11c
    SymDefRangeInfo(const char *name, unsigned long size, CV_LVARFLAGS flags);
    void AddReachingNameRanges(SYM_ENUM_e a, unsigned b, unsigned c, tagSYMBOL *d, unsigned e, unsigned f, RangeAttrib g);
};

class CDbgInfoGenerator {
public:
    struct LocBlkList {
        tagLOCBLK *head;                            // +0
        LocBlkList *next;                           // +4
        char field_8[4];                            // +8
        int field_c;                                // +0xc
    };
    DebugInfoClasses::DebugSOptimizedCodeSymbols *syms; // +4
private:
    unsigned field_8, field_c, field_10;            // +8, +0xc, +0x10
    tagFUNC *func;                                  // +0x14
    unsigned field_18, field_1c, field_20;          // +0x18, +0x1c, +0x20
    std::list<InlinedFrame *, UTCPoolAllocator<8, InlinedFrame *> > frames; // +0x24
    unsigned field_2c, field_30, field_34;          // +0x2c, +0x30, +0x34
    char field_38[8];                               // +0x38
public:
    CDbgInfoGenerator(tagFUNC *func, DebugInfoClasses::DebugSOptimizedCodeSymbols *syms);
    virtual void CollectBinaryAnnotation();
    static tagSYM *GetNormalizedSym(Tuple *sym);
    static tagSYM *GetBaseRegister(tagFUNC *func, tagSYM *sym);
    static tagSYM *GetPreRenameSymbol(tagSYM *sym);
    static long GetNormalizedSymbolOffset(tagSYM *sym);
    void GenerateProcSym();
    void EmitDebugInfo();
protected:
    void MergeSymList(tagLOCBLK *blk, struct LocBlkList *list);
    void RepairIsParam();
    void GenerateOnStackFullRangeRecord(long offset);
    void GenerateLocalSym(unsigned long, CV_LVARFLAGS, char const *);
    void ExposeImplicitDefinition();
    void ExposeImplicitDefinition(Tuple *t);
};

} // namespace OptDbg


namespace OptDbg {

class BinaryAnnotationEmitter : public CodeViewInfo::BinaryAnnotation {
public:
    tagFUNC *func;                                  // +0x2c
    int field_30;                                   // +0x30
    InlinedFrame *frame;                            // +0x34
    bool emit;                                      // +0x38
    char field_39[0xb];                             // +0x39
    int field_44;                                   // +0x44
    int field_48;                                   // +0x48
    int field_4c;                                   // +0x4c
    int field_50;                                   // +0x50
    int field_54;                                   // +0x54
    int field_58;                                   // +0x58

    BinaryAnnotationEmitter(tagFUNC *f, int n, InlinedFrame *fr);
    void VisitingStart();
    void VisitingSegmentStart(unsigned long, tagSYMBOL *, unsigned long);
    void CollectBinaryAnnotation(bool);
};

} // namespace OptDbg
