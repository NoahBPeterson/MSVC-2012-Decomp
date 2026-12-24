// Functions for batch 122: DbgEmitStringTable and InitLineNumbersForCon (dbg.obj),
// PogoInlinePruneBadPICallSites (pogoinline.obj). Each object file sees its own layout of
// the shared records, so every function declares here what it needs.
// build: /GS
#include "buffer.h"

struct tagSYMBOL;

class IdScopeManager {
public:
    void Emit();
};

namespace DebugInfoClasses {

using CPPCollectionClasses::Array;

// An array that can be emptied from outside; Reset is the inline pair of stores.
template<class T, int N, class Alloc>
class DbgArray : public Array<T, N, Alloc> {
public:
    void Reset() { this->length = 0; this->count = 0; }
};

// The byte buffer of the debug emitter: the growable array and the number of bytes in it.
template<int N, class Alloc>
class SymbolBuffer : public DbgArray<unsigned char, N, Alloc> {
public:
    void AppendWord(unsigned short);
    void AppendDWord(unsigned long);
};

// The string table: an array of characters and an index of the offsets.
template<class Alloc>
class StringTable : public DbgArray<char, 4096, Alloc> {
public:
    char index[0x20];
    unsigned Count() const { return this->count; }
};

struct Relocation {
    int kind;
    unsigned offset;
    tagSYMBOL *symbol, *target;
};

class DebugSSubsection {
protected:
    int kind;                                  // 0x00
    SymbolBuffer<1024, PoolAlloc0> bytes;       // 0x04
    DbgArray<Relocation, 16, PoolAlloc0> relocations; // 0x418
    void GenerateReloc(int, tagSYMBOL *, tagSYMBOL *);
};

struct CV_Line_t { unsigned long offset, flags; };
struct CV_Column_t { unsigned short start, end; };

template<class T>
class LineBuffer : public Array<T, 256, PoolAlloc0> {
public:
    void Reset() { this->length = 0; this->count = 0; }
};

class DebugSLines : public DebugSSubsection {
public:
    virtual void FlushFileBlock();             // the vtable pointer sits before the base
protected:
    unsigned field_530;                        // 0x530
    unsigned field_534;                        // 0x534
    unsigned field_538;                        // 0x538
    unsigned long file;                        // 0x53c
    unsigned lineCount;                        // 0x540
    unsigned blockSize;                        // 0x544
    LineBuffer<CV_Line_t> lines;               // 0x548
    LineBuffer<CV_Column_t> columns;           // 0xd5c
    void InitLineNumbersForCon(tagSYMBOL *, int, int, unsigned long);
    void ResetFileBlock(unsigned long);
};



struct DebugSSectionWriter {
    tagSYMBOL *section;                           // 0x00
    SymbolBuffer<4096, PoolAlloc4> bytes;          // 0x04
    CPPCollectionClasses::Buffer<1024, PoolAlloc0> relocations; // 0x1018
    unsigned relocationCount;                     // 0x1428
    DebugSSectionWriter(tagSYMBOL *sym) : section(sym), relocationCount(0) {}
};

class V7DebugSSectionWriter : public DebugSSectionWriter {
    unsigned lastSubsection;                      // 0x142c
    V7DebugSSectionWriter *next;                  // 0x1430
    unsigned field_1434;                          // size only: nothing here reads it
public:
    __forceinline V7DebugSSectionWriter(tagSYMBOL *sym) : DebugSSectionWriter(sym), lastSubsection(~0u) {}
    __forceinline ~V7DebugSSectionWriter()
    {
        if (relocations.ownsBuffer && relocations.data)
            ((PooledMemoryAllocatorFreelist *)relocations.data)[-1].used = 0;
        if (bytes.ownsBuffer && bytes.data)
            ((PooledMemoryAllocatorFreelist *)bytes.data)[-1].used = 0;
    }
    void WriteSubsection(int, const void *, unsigned);
};

// The debug emitter state, reached through the thread block at 0x850.
struct DebugState {
    char field_0[0x2c8];
    IdScopeManager *idScope;                      // 0x2c8
    char field_2cc[0x1c];
    tagSYMBOL *field_2e8;                          // 0x2e8
    char field_2ec[0x90];
    StringTable<PoolAlloc4> *strings;              // 0x37c
};
extern __declspec(thread) DebugState *tls_850;

// @ 0x1018c220 open 87% frame: the link pads the frame by 4 (the object size past next is a guess); the destructor owns checks are profile-cold blocks
extern "C" void __fastcall DbgEmitStringTable(DebugState *state)
{
    if (state->idScope)
        state->idScope->Emit();
    StringTable<PoolAlloc4> *strings = state->strings;
    if (strings->Count()) {
        V7DebugSSectionWriter writer(tls_850->field_2e8);
        writer.WriteSubsection(0xf3, strings->data, strings->Count());
        state->strings = 0;
    }
}

extern __declspec(thread) int tls_123f4;


}

// ---------------------------------------------------------------------------
// PogoInlinePruneBadPICallSites (pogoinline.obj)
// ---------------------------------------------------------------------------

struct tagBV;
class ValidateNoWorkerWrite {};
template<class T, class V> struct AccessControlled { T value; };

#pragma pack(push, 1)
struct tagPOGODATASET {
    tagPOGODATASET *next;                    // +0
    char field_4[4];
    int field_8;                            // +8
    char field_c[0x34];
    tagBV *field_40;                        // +0x40
};

struct tagPGD {
    char field_0[8];
    tagPOGODATASET *datasets;                // +8
    char field_c[0xc];
    unsigned num_entries;                   // +0x18
    tagBV *entry_bits;                      // +0x1c
    char field_20[0x18];
    struct tagSYMBOL **entries;             // +0x38
};

struct tagSYMBOL {
    char field_0[0x58];
    struct tagCALLGRAPHNODE *node;           // +0x58
};

struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;                 // +0
    char field_4[0x9a];
    tagPGD *pgd;                            // +0x9e
    char field_a2[0x25];
    unsigned long field_c7;                 // +0xc7
    char field_cb[0x31];
    // The word at 0xfc, seen whole and as its third byte.
    union {
        unsigned flags;                     // +0xfc
        struct { unsigned short low; unsigned char field_fe, field_ff; } bytes;
    };
};
#pragma pack(pop)

struct tagCALLGRAPHEDGE;
struct tagCALLGRAPHCALLSITE {
    int field_0;
    int field_4;
    unsigned long count;                    // +8
};

struct FBVNEXTPOS { int field_0, field_4, field_8, field_c; };

extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;

unsigned long __fastcall FbvNextEx(tagBV *, FBVNEXTPOS *);
tagCALLGRAPHEDGE *__fastcall PogoCgFindCallGraphCallee(tagCALLGRAPHNODE *, tagSYMBOL *);
tagCALLGRAPHCALLSITE *__fastcall PogoCgFindCallGraphCallSite(tagCALLGRAPHEDGE *, unsigned);
tagPOGODATASET *__fastcall PogoPrepLocateDataSet(tagCALLGRAPHNODE *, unsigned long);
void __fastcall PogoInlineUndoPartialInlineDS(tagCALLGRAPHNODE *, tagPOGODATASET *);
void __fastcall SbvFreeList(tagBV *);
