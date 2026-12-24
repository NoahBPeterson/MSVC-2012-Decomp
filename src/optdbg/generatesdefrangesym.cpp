// build: ltcg /GS /EHs-c-
// Two methods of the debug-info generator (optdbg.obj): the def-range records of one local, and the line annotations
// of the functions that were inlined.
// The bodies of callees below are here because the whole-program link has seen the real ones: it leaves out arguments
// that they do not read, and keeps values in the registers that they leave alone.
struct tagMOD;
struct InlinedFrame;
class Tuple;

struct InlineOptions {
    int field_0;
    int field_4;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    int field_0;
    const char *name;                               // 0x4
    tagMOD *module;                                 // 0x8
    char field_c[0x1c];
    unsigned hash;                                  // 0x28
    char field_2c[8];
    unsigned char storage;                          // 0x34
    char field_35[0xa];
    unsigned char flags3f;                          // 0x3f: bits 1..3 are the storage class
    char field_40[0x72];
    InlineOptions *inlined;                         // 0xb2
};
#pragma pack(pop)
struct CV_LVAR_ADDR_RANGE {
    unsigned long offStart;
    unsigned short isectStart;
    unsigned short cbRange;
};
enum SYM_ENUM_e {
    S_NONE = 0x115a                                 // no range has been seen yet
};

namespace CPPCollectionClasses {
template <int Pool> class PooledMemoryAllocator {};
// Storage that starts inside the object and moves to the pool when it grows.
template <unsigned N, class A> class Buffer {
public:
    char *data;                                     // 0x00
    unsigned length;
    unsigned capacity;
    bool pooled;                                    // 0x0c
    char storage[N];
    Buffer();
    // the byte 8 before a pool block marks it free
    ~Buffer() { if (pooled && data) data[-8] = 0; }
};
template <class T, unsigned N, class A> class Array : public Buffer<N * sizeof(T), A> {
public:
    unsigned count;
    Array() : count(0) {}
    void Append(const T &item);
    // the `if` keeps the test of a loop in one place
    bool Contains(unsigned i) const { if (i < count) return true; return false; }
    void Clear() { this->length = 0; count = 0; }
    // the assertion keeps the element's address out of a register of its own: base and offset stay apart
    T &operator[](unsigned i) { T *items = (T *)this->data; __assume(items != 0); return items[i]; }
};
template <class T, unsigned N, class A> class SortedArray : public Array<T, N, A> {
public:
    void Sort();
};
}

struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;
    char field_8[0x38];
    void *info;                                     // 0x40: the ranges where the debugger finds it
};
struct tagLOCSYM {
    tagLOCSYM *next;
    tagSYMBOL *symbol;
};
struct InlinedFrame {
    InlinedFrame *outer;
    tagSYMBOL *function;                            // 0x4
    unsigned long line;                             // 0x8
    int index;                                      // 0xc: from 1, once it has an emitter
    bool userCode;                                  // 0x10
    unsigned short tracked;                         // 0x12: locals with debug info
};
struct tagLOCBLK {
    int field_0;
    tagLOCSYM *syms;                                // 0x4
    int field_8;
    tagLOCBLK *next;                                // 0xc
    InlinedFrame *frame;                            // 0x10
};
struct SegmentInfo {
    char field_0[0x4c];
    unsigned char kind;                             // 0x4c
};
class Tuple {
public:
    int field_0;
    Tuple *next;                                    // 0x4
    unsigned opcode;                                // 0x8
    char field_c;
    unsigned char flags;                            // 0xd: bit 0 for a machine instruction
    char field_e[0x12];
    unsigned short line;                            // 0x20
    char field_22[2];
    unsigned char size;                             // 0x24: of the encoded instruction
    char field_25[3];
    SegmentInfo *segment;                           // 0x28
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                                   // 0x1c
};
struct tagGRAPH { tagBLOCK *entry; };
struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    tagGRAPH *graph;                                // 0x8
    char field_c[0x1c];
    tagLOCBLK *blocks;                              // 0x28
    char field_2c[0xc0];
    tagSYMBOL *coldSymbol;                          // 0xec: the separated part of the function
};
struct tagLINERANGE {
    tagLINERANGE *next;
    tagLINERANGE *prev;
    unsigned start;                                 // 0x8
    unsigned end;                                   // 0xc
    unsigned physical;
    unsigned short *filename;
    void *sourceHash;
    InlinedFrame *frame;                            // 0x1c
};
struct BeSymEntry {
    BeSymEntry *next;
    tagSYMBOL *sym;
    tagSYM *beSym;
};
struct BeSymMap {
    BeSymEntry *buckets[0x400];
};
extern __declspec(thread) BeSymMap tls_858;
extern __declspec(thread) tagLINERANGE *tls_1153c;  // the first range
extern __declspec(thread) tagLINERANGE *tls_11540;  // the range found last
extern __declspec(thread) unsigned long tls_11548;  // the last virtual line

char *getmem(unsigned pool, unsigned size);
extern "C" __declspec(dllimport) char *__cdecl strstr(const char *text, const char *pattern);
__forceinline void *operator new(unsigned size, int pool) { return getmem(pool, size); }

// (0x1005fc70, p2symtab)
__declspec(noinline) tagSYM *SSGetBESym(tagSYMBOL *sym)
{
    BeSymMap *map = &tls_858;
    __assume(map != 0);
    BeSymEntry *entry = map->buckets[sym->hash & 0x3ff];
    while (entry && entry->sym != sym)
        entry = entry->next;
    return entry ? entry->beSym : 0;
}

// (0x100c0220, vlines)
__declspec(noinline) tagLINERANGE *LinVirtualToLineRange(unsigned long line)
{
    if (!line || line > tls_11548)
        return 0;
    tagLINERANGE *range = tls_11540 ? tls_11540 : tls_1153c;
    while (line < range->start || line > range->end) {
        if (line < range->start)
            range = range->prev;
        else if (line > range->end)
            range = range->next;
    }
    tls_11540 = range;
    return range;
}

namespace std {
template <class T, class Alloc> class vector {
public:
    T *_Myfirst;
    T *_Mylast;
    T *_Myend;
    void push_back(T &&value);
    T &operator[](unsigned i) { return _Myfirst[i]; }
};
}
template <int Pool, class T> class UTCPoolAllocator;

namespace OptDbg {

template <class T, unsigned N> class Array
    : public CPPCollectionClasses::Array<T, N, CPPCollectionClasses::PooledMemoryAllocator<8> > {};

struct ReachingNameRange {
    SYM_ENUM_e type;
    tagSYMBOL *symbol;                              // 0x4: the part of the function that `start` and `end` count from
    unsigned start;                                 // 0x8
    unsigned end;                                   // 0xc
    unsigned offset;                                // 0x10
    int attrib;                                     // 0x14
    unsigned packed;                                // 0x18: register and flags
};
struct SymDefRangeInfo {
    char field_0[0x11c];
    CPPCollectionClasses::SortedArray<ReachingNameRange, 0x40, CPPCollectionClasses::PooledMemoryAllocator<8> > ranges;
};

class BinaryAnnotationEmitter {
public:
    int field_0;
    char field_4[0x40];
    int field_44;
    int field_48;
    int field_4c;
    tagSYMBOL *segment;                             // 0x50
    int start;                                      // 0x54
    int end;                                        // 0x58
    BinaryAnnotationEmitter(tagFUNC *func, int index, InlinedFrame *frame);
    void VisitingStart();
    void VisitingSegmentStart(unsigned long offset, tagSYMBOL *symbol, unsigned long);
    void VisitingTuple(Tuple *t, unsigned long line, int offset, int size);
    void CollectBinaryAnnotation(bool emit);
};
// Stand-ins, simpler than the real ones (0x101dcf30, 0x101dcf90): the unnamed arguments are the ones nobody reads.
__declspec(noinline) void BinaryAnnotationEmitter::VisitingSegmentStart(unsigned long offset, tagSYMBOL *symbol, unsigned long)
{
    CollectBinaryAnnotation(false);
    VisitingStart();
    segment = symbol;
    field_4c = offset;
}
__declspec(noinline) void BinaryAnnotationEmitter::VisitingTuple(Tuple *, unsigned long line, int offset, int size)
{
    if (field_44 != line) {
        CollectBinaryAnnotation(false);
        field_44 = line;
        start = offset;
    }
    end = offset + size;
}

class CDbgInfoGenerator {
protected:
    virtual void CollectBinaryAnnotation();
    void GenerateDefRangeSym(SYM_ENUM_e type, unsigned packed, unsigned offset,
        Array<CV_LVAR_ADDR_RANGE, 0x40> &ranges, tagSYMBOL *symbol);
    void GenerateSDefRangeSym(SymDefRangeInfo *info);
public:
    void *syms;                                     // 0x4
    std::vector<BinaryAnnotationEmitter *, UTCPoolAllocator<8, BinaryAnnotationEmitter *> > emitters;   // 0x8
    tagFUNC *func;                                  // 0x14
};

// The assertion keeps the read apart from the test of it.
static __forceinline void *InfoOf(const tagSYM *sym)
{
    void *info = sym->info;
    __assume(sym != 0);
    return info;
}
// Says whether a local variable of an inlined function has debug info.
static __forceinline bool IsTracked(tagSYMBOL *symbol)
{
    if (symbol->storage == 1) {
        unsigned sclass = symbol->flags3f >> 1 & 7;
        if ((sclass == 1 || sclass == 3) && SSGetBESym(symbol) && InfoOf(SSGetBESym(symbol)))
            return true;
    }
    return false;
}
// The assertion keeps the kind a value of its own, loaded before the comparison.
static __forceinline unsigned char SegmentKind(const Tuple *t)
{
    unsigned char kind = t->segment->kind;
    __assume(t != 0);
    return kind;
}

// Numbers the inlined functions, gives each an emitter, and has the emitters see every instruction with its line.
// @ 0x101db230 forced frame align on; reg _frame$1 ecx
void CDbgInfoGenerator::CollectBinaryAnnotation()
{
    for (tagLOCBLK *blk = func->blocks; blk; blk = blk->next) {
        if (blk->frame) {
            InlinedFrame *frame = blk->frame;
            frame->index = 0;
            for (tagLOCSYM *node = blk->syms; node; node = node->next)
                if (IsTracked(node->symbol))
                    frame->tracked++;
        }
    }

    int count = 0;
    for (tagLOCBLK *blk = func->blocks; blk; blk = blk->next) {
        InlinedFrame *frame = blk->frame;
        if (frame && frame->userCode && !frame->index) {
            ++count;
            frame->index = count;
            emitters.push_back(new (8) BinaryAnnotationEmitter(func, count, frame));
            emitters[count - 1]->VisitingStart();
        }
    }

    tagSYMBOL *symbol = func->symbol;
    if (symbol->inlined && symbol->inlined->field_4 && strstr(symbol->name, "par"))
        return;

    int offset = 0;
    for (Tuple *t = func->graph->entry->first->next; t; t = t->next) {
        if (t->opcode == 0x59f && SegmentKind(t) == 0x20)
            for (int i = count - 1; i >= 0; --i)
                emitters[i]->VisitingSegmentStart(offset, func->coldSymbol, 0);
        if (t->flags & 1) {
            unsigned long line = t->line;
            if (line)
                for (InlinedFrame *frame = LinVirtualToLineRange(line)->frame; frame; frame = frame->outer) {
                    if (frame->index)
                        emitters[frame->index - 1]->VisitingTuple(t, line, offset, t->size);
                    line = frame->line;
                }
            offset += t->size;
        }
    }

    for (int i = count - 1; i >= 0; --i)
        emitters[i]->CollectBinaryAnnotation(true);
}

// Writes the def-range records of one local. Ranges in the same place that lie close together share a record, and a
// record reaches 0xf000 bytes at most.
// @ 0x101dc8b0 forced frame align on
void CDbgInfoGenerator::GenerateSDefRangeSym(SymDefRangeInfo *info)
{
    CPPCollectionClasses::SortedArray<ReachingNameRange, 0x40, CPPCollectionClasses::PooledMemoryAllocator<8> > &sorted =
        info->ranges;
    sorted.Sort();
    Array<CV_LVAR_ADDR_RANGE, 0x40> ranges;
    SYM_ENUM_e type = S_NONE;
    unsigned packed = 0;
    tagSYMBOL *symbol = 0;
    unsigned offset = 0;
    unsigned start = 0;
    for (unsigned i = 0; sorted.Contains(i); i++) {
        if (packed != sorted[i].packed || offset != sorted[i].offset || type != sorted[i].type ||
            symbol != sorted[i].symbol || start + 0xf000 < sorted[i].end) {
            if (ranges.count)
                GenerateDefRangeSym(type, packed, offset, ranges, symbol);
            start = sorted[i].start;
            ranges.Clear();
        }
        type = sorted[i].type;
        packed = sorted[i].packed;
        symbol = sorted[i].symbol;
        offset = sorted[i].offset;
        unsigned first = sorted[i].start;
        unsigned end = sorted[i].end;
        while (end - first > 0xf000) {
            CV_LVAR_ADDR_RANGE part;
            part.offStart = first;
            part.isectStart = 0;
            part.cbRange = 0xf000;
            ranges.Append(part);
            GenerateDefRangeSym(type, packed, offset, ranges, symbol);
            ranges.Clear();
            first += 0xf000;
            start = first;
        }
        CV_LVAR_ADDR_RANGE range;
        range.offStart = first;
        range.isectStart = 0;
        range.cbRange = (unsigned short)(end - first);
        ranges.Append(range);
    }
    if (ranges.count)
        GenerateDefRangeSym(type, packed, offset, ranges, symbol);
}

} // namespace OptDbg
