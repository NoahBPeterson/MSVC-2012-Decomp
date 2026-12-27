#pragma once
#include "buffer.h"

struct tagSYMBOL;
struct tagLOCBLK;
namespace CodeViewInfo { class BinaryAnnotation; }

// The kinds of CodeView symbol records that dbg.obj writes.
enum CodeViewRecord {
    S_END = 6,
    S_ANNOTATION = 0x1019,
    S_LDATA32 = 0x110c,
    S_SEPCODE = 0x1132,
    S_BUILDINFO = 0x114c,
    S_INLINESITE = 0x114d,
    S_INLINESITE_END = 0x114e,
    S_PROC_ID_END = 0x114f
};
struct CV_Line_t { unsigned long offset, flags; };
struct CV_Column_t { unsigned short start, end; };

namespace CPPCollectionClasses {
template<> void Array<unsigned char, 1024, PoolAlloc0>::Append(const unsigned char &);
}

namespace DebugInfoClasses {
using CPPCollectionClasses::Array;
template<int N>
class SymbolBuffer : public Array<unsigned char, N, PoolAlloc0> {
public:
    void AppendWord(unsigned short);
    void AppendDWord(unsigned long);
    unsigned Count() const { return this->count; }
};

struct Relocation {
    int kind;
    unsigned offset;
    tagSYMBOL *symbol, *target;
};

class DebugSSubsection {
    int kind;
protected:
    SymbolBuffer<1024> bytes;
    Array<Relocation, 16, PoolAlloc0> relocations;
    void GenerateReloc(int, tagSYMBOL *, tagSYMBOL *);
public:
    DebugSSubsection(int);
};

class DebugSSymbols : public DebugSSubsection {
    void db_blockstart(tagSYMBOL *, long, long);
    void db_framecookie(tagSYMBOL *, long);
    void db_typedef(tagSYMBOL *);
    void db_callsiteinfo(tagSYMBOL *, unsigned long, int);
    void db_frameproc_update(tagSYMBOL *);
    void db_constant(tagSYMBOL *);
    int db_numeric(char *, __int64);
    void db_cconst(tagSYMBOL *);
    void db_sepstart(tagSYMBOL *, tagSYMBOL *, long, long);
    void db_annotation(tagSYMBOL *);
    void MergeComequIntoSymbol(tagSYMBOL *, tagSYMBOL *, tagSYMBOL *);
public:
    DebugSSymbols();
    virtual void db_inlineSite(tagLOCBLK *, CodeViewInfo::BinaryAnnotation *);
    virtual void db_inlineSiteEnd();
    void db_buildinfo(unsigned long);
protected:
    virtual void db_funcend();
};

template<class T>
class LineBuffer : public Array<T, 256, PoolAlloc0> {
public:
    unsigned Count() const { return this->count; }
    void Reset() { this->length = 0; this->count = 0; }
};
class DebugSLines : public DebugSSubsection {
    char field_530[12];
    unsigned long file;
    unsigned lineCount, blockSize;
    LineBuffer<CV_Line_t> lines;
    LineBuffer<CV_Column_t> columns;
    unsigned field_1170, field_1174, field_1178;
protected:
    void ResetFileBlock(unsigned long);
    void StartNewFileBlock(const unsigned short *, unsigned char, unsigned char, unsigned char *);
    virtual void FlushFileBlock();
public:
    DebugSLines();
};
}
