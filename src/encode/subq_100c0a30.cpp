// build: ltcg /GS
// Encodes a function's instructions into the object file's code and data (encode.obj).
#include <intrin.h>
#include "accessors.h"

CHECKED_READ(line)

class ValidateNoWorkerWrite {
};
template<class T, class V> class AccessControlled {
    T value;
public:
    operator T() const { return value; }
};

struct tagSOURCEHASH;
struct tagSYMBOL {
    char field_0[0xc];
    tagSYMBOL *segment;         // 0c
    char field_10[8];
    long position;              // 18: of a symbol: its offset in the segment
};
struct tagSYM {
    tagSYMBOL *symbol;          // 00
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                // 04
    unsigned long opcode;       // 08
    unsigned char kind;         // 0c
    unsigned char flags;        // 0d
    char field_e[0x20 - 0xe];
    unsigned short line;        // 20
    unsigned short field_22;
    int field_24;
    union {
        tagSYM *entry;          // 28: of an entry
        tagSYMBOL *segment;     // 28: of a segment change
    };
    tagSYMBOL *label;           // 2c
    char field_30[0x43 - 0x30];
    unsigned char lineFlags;    // 43: of a branch: 4 and 8 give it a line number of its own

    static Tuple *FindNextLabelOrInstr(Tuple *);
};
enum {
    KIND_FIRST_INSTR = 0xc,
    KIND_BRANCH = 0xe,
    KIND_LAST_INSTR = 0x15,
    KIND_PSEUDO = 0x16,
    KIND_ENTRY = 0x17,
    KIND_LABEL = 0x1a,
    KIND_DATA = 0x1f,
};
enum { TUPLE_IS_INSTR = 1 };
enum { OPSEGMENT = 0x59f };
enum { LINE_STEP_INTO = 0xf00f00, LINE_HIDDEN = 0xfeefee };

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;               // 1c
};
struct tagFLOWGRAPH {
    tagBLOCK *first;            // 00
};
struct tagFUNC {
    tagSYMBOL *symbol;          // 00
    int field_4;
    tagFLOWGRAPH *graph;        // 08
    char field_c[0x48 - 0xc];
    int firstLine;              // 48
    char field_4c[0x74 - 0x4c];
    int field_74;
    int field_78;
    int field_7c;
    char field_80[0xe4 - 0x80];
    unsigned flags;             // e4
};
enum { FUNC_PAGE_PACKED = 0x80000, FUNC_EH = 0x5a00000 };

struct DATABUF {
    DATABUF *next;
    unsigned used;              // 04
    unsigned size;              // 08
    char *data;                 // 0c
    int field_10;
    unsigned char field_14_0 : 5;
    unsigned char mark : 1;     // 14
    unsigned char field_14_6 : 2;

    void Write(const char *bytes, unsigned count);
    __forceinline void Append(const char *bytes, unsigned count, unsigned char marked);
};
struct tagLINERANGE {
    char field_0[0x14];
    int file;                   // 14
};

// The thread's state starts at offset 8 of its block. The link of this file alone shows offsets in the block, so the
// block is laid out here.
struct ThreadState {
    char field_8[0x58f0 - 8];
    unsigned char mark;         // 58f0
    char field_58f1[0xdcb0 - 0x58f1];
    int sourceLine;             // dcb0
    char field_dcb4[0xdcbc - 0xdcb4];
    int line;                   // dcbc
    char field_dcc0[0x11540 - 0xdcc0];
    tagLINERANGE *lineRange;    // 11540
    char field_11544[0x1154c - 0x11544];
    unsigned short *file;       // 1154c
    char field_11550[0x123f4 - 0x11550];
    int isManaged;              // 123f4: the function becomes IL
};
struct ThreadBlock {
    int field_0[2];
    ThreadState state;
};
__declspec(thread) ThreadBlock tls_0;

class SymbolEmission {
public:
    static AccessControlled<bool, ValidateNoWorkerWrite> DeferSymbolEmission;
};
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoPagePacker;
extern AccessControlled<void (__fastcall *)(tagSYMBOL *, DATABUF *), ValidateNoWorkerWrite> obj_entry;
extern AccessControlled<void (__fastcall *)(tagSYMBOL *), ValidateNoWorkerWrite> obj_entryend;
extern const unsigned short g_10016428[];

extern "C" __declspec(dllimport) void *__cdecl memcpy(void *, const void *, unsigned);
extern "C" void *__cdecl memset(void *, int, unsigned);
int decode(tagFUNC *, Tuple *, char *, long, int, tagSYMBOL *, DATABUF *);
int WvmDecode(Tuple *, char *, long, int, DATABUF *);
DATABUF *CoffGetDataBuffer(tagSYMBOL *, int);
tagLINERANGE *LinVirtualToLineRange(unsigned long);
unsigned long LinSetLinenum(unsigned long);
unsigned long LinVirtualToPhysicalExtended(unsigned long, unsigned short **, tagSOURCEHASH **);
int WvmEmitFunctionHeader(tagFUNC *, long, DATABUF *);
long WvmEmitEHTable(tagFUNC *, long, DATABUF *);
void PogoRecordSegmentSize(tagSYMBOL *, long);
void __declspec(noreturn) assert(const unsigned short *, int);

// The address of the state gets out, so that c2 reads it again after a store through a pointer.
__declspec(noinline) ThreadState *StateOfThread()
{
    return &tls_0.state;
}

__forceinline void DATABUF::Append(const char *bytes, unsigned count, unsigned char marked)
{
    if (count) {
        unsigned start = used;
        mark = marked;
        if (count > size - start)
            assert(g_10016428, 0xc68);
        char *to = data + start;
        if (count <= 8) {
            unsigned left = count;
            do {
                *to++ = *bytes++;
            } while (--left);
        } else {
            memcpy(to, bytes, count);
        }
        used += count;
    }
}

#pragma optimize("t", on)      // the original is compiled for speed (it was hot in the profile)
// @ 0x100c0a30 open 91% regalloc: `frame align pad; reg _func$GSCopy$1 esi; reg t888 ebx; spill _offset$1; reg _lastLine$1 edx; reg t893 edx; reg t854 cl; reg s1023 esi; spill _to$1; reg _out$1 eax; reg _homeEnd$1#1 eax; reg _left$1#1 ebx; reg t844 ecx; reg _offset$1 eax; spill s1034` puts the thread block into ebx and func into esi as in the original (the name is _func$GSCopy$1: lines for _func$1 are not reached) and brings the instructions that differ from about 180 to 48; left are mostly the inlined Append (out in esi, count in memory and copied to ecx for the size test, itself counted down), the frame 8 bytes too large, and the block order
void Encode(tagFUNC *func)
{
    int saved78 = func->field_78;
    int saved74 = func->field_74;
    int saved7c = func->field_7c;
    tagSYMBOL *symbol = func->symbol;
    tagSYMBOL *home = symbol->segment;
    DATABUF *out = 0;
    tagSYMBOL *otherLabel = 0;
    long homeEnd = 0;
    long otherEnd = 0;
    int left = 0;
    tagSYMBOL *segment = 0;
    unsigned long line = 0;
    int lastLine = 0;
    int lastFile = 0;
    long offset = -1;
    long header;
    char code[0x40];

    tls_0.state.sourceLine = 0;
    for (Tuple *t = func->graph->first->first; t; t = t->next) {
        tls_0.state.line = t->line;
        if (Read_line(t))
            tls_0.state.sourceLine = Read_line(t) + func->firstLine;

        if ((t->flags & TUPLE_IS_INSTR) && Read_line(t)) {
            tls_0.state.sourceLine = Read_line(t) + func->firstLine;
            if (lastLine != tls_0.state.sourceLine) {
                lastLine = tls_0.state.sourceLine;
                tagLINERANGE *range = LinVirtualToLineRange(lastLine);
                int file;
                if (range) {
                    tls_0.state.lineRange = range;
                    file = range->file;
                } else {
                    file = 0;
                }
                if (file != lastFile)
                    lastFile = file;
                if (segment != home && !otherLabel) {
                    segment = home;
                    out = CoffGetDataBuffer(home, 1);
                }
            }
        }

        switch (t->kind) {
        case 0x0c: case 0x0d: case 0x0e: case 0x0f: case 0x10:
        case 0x11: case 0x12: case 0x13: case 0x14: case 0x15:
        case KIND_DATA: {
            if (t->kind == KIND_BRANCH && line && Read_line(t)) {
                unsigned long special = 0;
                if (line == LINE_STEP_INTO) {
                    if (t->lineFlags & 4)
                        special = LINE_HIDDEN;
                } else if (t->lineFlags & 8) {
                    special = LINE_STEP_INTO;
                }
                if (special) {
                    int source = tls_0.state.sourceLine;
                    tls_0.state.sourceLine = LinSetLinenum(special);
                    int first = func->firstLine;
                    if ((unsigned)(tls_0.state.sourceLine - first) > 0xffff) {
                        t->line = 0xffff;
                    } else {
                        int relative = *(volatile int *)&tls_0.state.sourceLine - first;
                        __assume(relative <= 0xffff);
                        t->line = relative;
                    }
                    tls_0.state.sourceLine = source;
                }
            }
            int count;
            if (tls_0.state.isManaged)
                count = WvmDecode(t, code, offset, 1, out);
            else
                count = decode(func, t, code, offset, 1, segment, out);
            out->Append(code, count, *(volatile unsigned char *)&tls_0.state.mark);
            offset += count;
            break;
        }

        case KIND_PSEUDO:
            if (t->opcode == OPSEGMENT) {
                // The code goes on in another segment, or comes back from there.
                Tuple *next = Tuple::FindNextLabelOrInstr(t);
                segment = t->segment;
                if (!left) {
                    otherLabel = next->label;
                    left = 1;
                    homeEnd = offset;
                } else if (!otherEnd) {
                    otherEnd = offset;
                }
                out = CoffGetDataBuffer(segment, 1);
                offset = next->label->position;
            }
            break;

        case KIND_ENTRY: {
            tagSYMBOL *entry = t->entry->symbol;
            left = 0;
            if (Read_line(t)) {
                unsigned short *file;
                tagSOURCEHASH *hash = 0;
                line = LinVirtualToPhysicalExtended(Read_line(t) + func->firstLine, &file, &hash);
                if (line)
                    tls_0.state.file = file;
            }
            offset = entry->position;
            segment = entry->segment;
            out = CoffGetDataBuffer(segment, 1);
            if (offset != (SymbolEmission::DeferSymbolEmission ? out->used : segment->position + out->used)) {
                long gap = offset - (SymbolEmission::DeferSymbolEmission ? out->used : segment->position + out->used);
                if (tls_0.state.isManaged)
                    memset(code, 0, gap);
                else
                    memset(code, 0xcc, gap);
                out->Write(code, gap);
            }
            if (tls_0.state.isManaged) {
                header = offset;
                offset += WvmEmitFunctionHeader(func, offset, out);
            }
            if (entry == symbol)
                obj_entry(symbol, out);
            break;
        }

        case KIND_LABEL:
            offset = t->label->position;
            break;
        }
    }

    func->field_74 = saved74;
    func->field_78 = saved78;
    func->field_7c = saved7c;
    if (tls_0.state.isManaged && (func->flags & FUNC_EH)) {
        int pad = (4 - offset % 4) % 4;
        for (int i = 0; i < pad; i++)
            code[i] = 0;
        out->Write(code, pad);
        offset += pad + WvmEmitEHTable(func, header, out);
    }
    CoffGetDataBuffer(home, 1);
    obj_entryend(symbol);
    if (PogoMasterFlag == 2 && PogoPagePacker && !(func->flags & FUNC_PAGE_PACKED)) {
        if (!otherLabel)
            homeEnd = offset - func->symbol->position;
        PogoRecordSegmentSize(symbol, homeEnd);
    }
}
#pragma optimize("", on)
