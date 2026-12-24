// build: ltcg
// The line numbers of a function for the debug information (dbg.obj). The link has to see which registers the small
// callees leave alone, so their bodies stand here too.
#include "buffer.h"
#include "tuple.h"

struct tagSYMBOL;
struct tagFUNC;

namespace DebugInfoClasses {

using CPPCollectionClasses::Array;

// An array whose bookkeeping the line-number code reads and clears.
template<class T, int N, class Alloc>
class DbgArray : public Array<T, N, Alloc> {
public:
    __forceinline void Reset() { this->length = 0; this->count = 0; }
    __forceinline unsigned Count() const { return this->count; }
};

struct CV_Line_t { unsigned long offset, flags; };
struct CV_Column_t { unsigned short start, end; };

template<class T>
class LineBuffer : public Array<T, 256, PoolAlloc0> {
};

struct Relocation {
    int kind;
    unsigned offset;
    tagSYMBOL *symbol, *target;
};

class DebugSSubsection {
protected:
    int kind;                                          // 0x00
    void GenerateReloc(int, tagSYMBOL *, tagSYMBOL *);
public:
    DbgArray<unsigned char, 1024, PoolAlloc0> bytes;   // 0x04
    DbgArray<Relocation, 16, PoolAlloc0> relocations;  // 0x418
};

class V7DebugSSectionWriter {
public:
    unsigned AddSubsection(DebugSSubsection &);
};

class DebugSLines : public DebugSSubsection {
public:
    virtual void FlushFileBlock();
    char field_530[0xc];                                // 0x530
    unsigned long file;                                // 0x53c
    unsigned lineCount;                                // 0x540
    unsigned blockSize;                                // 0x544
    LineBuffer<CV_Line_t> lines;                       // 0x548
    void db_lines(V7DebugSSectionWriter &, tagFUNC *, unsigned long);
protected:
    void ResetFileBlock(unsigned long);
    void InitLineNumbersForCon(tagSYMBOL *, int, int, unsigned long);
    void StartNewFileBlock(const unsigned short *, unsigned char, unsigned char, unsigned char *);
    void AddLineNumber(unsigned, unsigned long);
};

}

// The source-line record a line number comes from; only the bytes the debug
// emitter copies (kind, size, checksum) are named.
struct tagSOURCEHASH {
    unsigned char kind;                                // 0x00
    unsigned char size;                                // 0x01
    unsigned char checksum[];                          // 0x02
};
unsigned long __fastcall LinVirtualToPhysicalExtended(unsigned long, unsigned short **, tagSOURCEHASH **);

struct InlinedFrame {
    InlinedFrame *outer;                               // 0x00
    int field_4;                                       // 0x04
    unsigned long line;                                // 0x08
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                                      // 0x1c
};
struct tagFUNCDATA {
    tagBLOCK *blocks;                                  // 0x00
};
struct tagLINESYM {
    tagSYMBOL *field_0;                                 // 0x00
    Tuple *tuple;                                      // 0x04
    tagLINESYM *field_8;                               // 0x08
    unsigned field_c;                                  // 0x0c
    unsigned field_10;                                 // 0x10
};
struct tagFUNC {
    tagSYMBOL *section;                                // 0x00
    int field_4;                                       // 0x04
    tagFUNCDATA *funcdat;                              // 0x08
    char field_c[0x20];                                // 0x0c
    tagREGION *root;                                   // 0x2c (rgn.obj reads it)
    char field_30[0x18];                               // 0x30
    unsigned long field_48;                            // 0x48
    char field_4c[0x20];                               // 0x4c
    int field_6c;                                      // 0x6c
    char field_70[0x88];                               // 0x70
    tagLINESYM *field_f8;                              // 0xf8
};
struct tagLINERANGE {
    tagLINERANGE *next;                                // 0x00
    tagLINERANGE *prev;                                // 0x04
    unsigned start, end;                               // 0x08, 0x0c  virtual lines
    unsigned physical;                                 // 0x10
    unsigned short *filename;                          // 0x14
    tagSOURCEHASH *sourceHash;                         // 0x18
    InlinedFrame *frame;                               // 0x1c
};
// The thread's block from its start: a build linked by itself needs the variables at their places in it.
struct ThreadState {
    char field_0[0x1153c];
    tagLINERANGE *lastRange;                           // 0x1153c  the end of the line map
    tagLINERANGE *foundRange;                          // 0x11540  the last one looked up
    int field_11544;
    unsigned highestLine;                              // 0x11548
    char field_1154c[0x123f4 - 0x1154c];
    int field_123f4;                                   // 0x123f4
};
__declspec(thread) ThreadState tls_0;

// The body of src/vlines/ranges.cpp.
static __forceinline tagLINERANGE *LookUpLineRange(unsigned long line)
{
    if (!line || line > tls_0.highestLine)
        return 0;
    tagLINERANGE *range = tls_0.foundRange;
    if (!range)
        range = tls_0.lastRange;
    for (;;) {
        if (line >= range->start && line <= range->end) {
            tls_0.foundRange = range;
            return range;
        }
        if (line < range->start)
            range = range->prev;
        else if (line > range->end)
            range = range->next;
    }
}
__declspec(noinline) tagLINERANGE *__fastcall LinVirtualToLineRange(unsigned long line)
{
    return LookUpLineRange(line);
}

// A stand-in for the function's body (src/dbg/subq_1011a110.cpp), for what the callers can see: the second and the
// last argument are not read.
__declspec(noinline) void DebugInfoClasses::DebugSLines::InitLineNumbersForCon(tagSYMBOL *symbol, int, int size, unsigned long)
{
    bytes.Reset();
    relocations.Reset();
    blockSize = size;
    GenerateReloc(0, symbol, 0);
    ResetFileBlock(0);
}

// The line of a tuple in the function it ended up in (TupGetFlatLineNumber, src/vlines/flatline.cpp).
#define FLAT_LINE(name, lookup)                                         \
    static __forceinline unsigned long name(Tuple *t)                   \
    {                                                                   \
        unsigned long line = t->line;                                   \
        tagLINERANGE *range = lookup(line);                             \
        if (range) {                                                    \
            for (InlinedFrame *f = range->frame; f; f = f->outer)       \
                line = f->line;                                         \
            return line;                                                \
        }                                                               \
        return 0;                                                       \
    }
FLAT_LINE(FlatLineOfFirst, LinVirtualToLineRange)
FLAT_LINE(FlatLine, LookUpLineRange)

__declspec(noinline) Tuple *__fastcall Tuple::FindNextInstr(Tuple *t)
{
    for (t = t->next; t; t = t->next)
        if (t->flags & TUPLE_IS_INSTR)
            return t;
    return 0;
}
__declspec(noinline) Tuple *__fastcall Tuple::FindNext(Tuple *t, unsigned char kind)
{
    t = t->next;
    while (t && t->kind != kind)
        t = t->next;
    return t;
}

// The line by value: an accessor with an assertion, so the test loads it into a register of its own.
static __forceinline unsigned short LineOf(Tuple *t)
{
    unsigned short line = t->line;
    __assume(line <= 0xffff);
    __assume(t != 0);
    return line;
}
using DebugInfoClasses::DebugSLines;
using DebugInfoClasses::V7DebugSSectionWriter;
using DebugInfoClasses::CV_Line_t;

// @ 0x100bfef0 open 97% frame: with a guessed profile (counts, speed off) and the padding the frame is the original's 0x28 and the two calls share their hash and path slots, so the profile decides the frame. What is still different then: the original keeps last in edx and adds to offset in memory, has the thread's block in esi over the range lookup, and tests start and end again inside the lookup's loop where c2 joins the two pairs here. Holding the looked-up line in the record's flags puts offset in memory, and hash = 0 before last gives the original's `and [hash], eax`; a while loop or a state pointer in the lookup, and the order of the locals, change nothing; volatile offset and /Ot are further off.
void DebugSLines::db_lines(V7DebugSSectionWriter &writer, tagFUNC *func, unsigned long end)
{
    unsigned short *file = 0;
    unsigned last = 0;
    int offset = 0;
    // The record of the function's scope, and the looked-up line waits in its flags: nearer the original's code.
    CV_Line_t entry;
    Tuple *t = func->funcdat->blocks->first->next;
    InitLineNumbersForCon(func->section, (int)func, func->field_6c, (unsigned long)func);

    if (!tls_0.field_123f4) {
        for (Tuple *i = t; i; i = i->next) {
            unsigned flat = i->line;
            tagLINERANGE *range = LinVirtualToLineRange(flat);
            if (!range)
                continue;
            for (InlinedFrame *f = range->frame; f; f = f->outer)
                flat = f->line;
            if (!flat)
                continue;
            tagSOURCEHASH *hash = 0;
            last = func->field_48 + flat;
            unsigned short *path;
            unsigned long phys = LinVirtualToPhysicalExtended(last, &path, &hash);
            if (!hash)
                continue;
            file = path;
            StartNewFileBlock(path, hash->kind, hash->size, hash->checksum);
            AddLineNumber(phys, 0);
            break;
        }
    }

    Tuple *first = func->funcdat->blocks->first;
    Tuple *instr = Tuple::FindNextInstr(first);
    if (instr && LineOf(instr) == 0)
        instr->line = Tuple::FindNext(first, 0x17)->line;

    for (; t; t = t->next) {
        if (t->opcode == 0x59f) {
            FlushFileBlock();
            if (bytes.Count() == 0xc) {
                bytes.Reset();
                relocations.Reset();
            }
            writer.AddSubsection(*this);
            file = 0;
            last = 0;
            tagLINESYM *e = func->field_f8;
            while (e) {
                if (t == e->tuple)
                    break;
                e = e->field_8;
            }
            InitLineNumbersForCon(e->field_0, (int)&writer, e->field_10, (unsigned long)&writer);
            offset = 0;
        } else if (t->flags & TUPLE_IS_INSTR) {
            unsigned flat = FlatLine(t);
            if (flat && last != func->field_48 + flat) {
                last = func->field_48 + flat;
                unsigned short *path = 0;
                tagSOURCEHASH *hash = 0;
                entry.flags = LinVirtualToPhysicalExtended(last, &path, &hash);
                if (path != file) {
                    file = path;
                    StartNewFileBlock(path, hash->kind, hash->size, hash->checksum);
                }
                if (offset >= 0) {
                    entry.offset = offset;
                    entry.flags = (entry.flags & 0xffffff) | 0x80000000;
                    lines.Append(entry);
                    blockSize += sizeof(entry);
                }
            }
        }
        offset += (unsigned char)t->rangeNumber;
    }

    FlushFileBlock();
    if (bytes.Count() == 0xc) {
        bytes.Reset();
        relocations.Reset();
    }
    writer.AddSubsection(*this);
}

// Another caller, so that the link does not take 0x17 for the only kind anybody looks for.
Tuple *FindNextLabel(Tuple *t)
{
    return Tuple::FindNext(t, KIND_LABEL);
}
