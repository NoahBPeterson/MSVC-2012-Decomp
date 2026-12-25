// build: /Ot /GS
// Encodes a function's instructions into the object file's code and data (encode.obj).
#include "accessors.h"

CHECKED_READ(line)
CHECKED_READ(sourceLine)

class ValidateNoWorkerWrite {
};
template<class T, class V> class AccessControlled {
    T value;
public:
    __forceinline operator T() const { return value; }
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

// The thread's block, with the fields this function uses.
struct ThreadBlock {
    char field_0[0x58f0];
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
extern __declspec(thread) ThreadBlock tls_0;

// The assertion after the read keeps the read in front of the test of the count in Append.
static __forceinline unsigned char MarkOfThread()
{
    ThreadBlock *thread = &tls_0;
    unsigned char mark = thread->mark;
    __assume(thread != 0);
    return mark;
}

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
#pragma function(memcpy)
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

__forceinline void DATABUF::Append(const char *bytes, unsigned count, unsigned char marked)
{
    if (count) {
        unsigned start = used;
        mark = marked;
        if (count > size - start)
            assert(g_10016428, 0xc68);
        const char *from = bytes;
        unsigned left = count;
        char *to = data + start;
        if (count <= 8) {
            do {
                *to++ = *from++;
            } while (--left);
        } else {
            memcpy(to, bytes, count);
        }
        used += count;
    }
}

// @ 0x100c0a30 open 91% frame: with `0,1,2,3,4,5,6,15,16,17,29,31,32,33,34,35,36,38,39,65,66,40,7,8,10,12,18,19,20,23,24,25,27,28,63,46,47,48,49,50,52,59,61,62,64,68,70,82,83,89,11,21,22,37,30,51,60,71,72,73,74,75,76,77,78,79,81,53,54,55,56,58,9,26,57,69,80/13,14,41,42,43,44,45,67,84,85,86,87,88; frame align pad; conv ?decode@@YIHPAUtagFUNC@@PAVTuple@@PADJHPAUtagSYMBOL@@PAUDATABUF@@@Z dead=0; conv ?WvmEmitFunctionHeader@@YIHPAUtagFUNC@@JPAUDATABUF@@@Z dead=1; reg _func$GSCopy$1#1 esi; reg _count$1#1 edx; reg _start$1 ecx; reg _to$1 eax; reg _left$1#1 edx; reg _from$1#1 esi; reg _count$1#2 ecx; reg _lastLine$1 edx; spill _homeEnd$1; reg _lastLine$1#1 ecx; prio _out$1 last; reg _out$1#4 edx; reg _out$1#1 ebx; reg t899 ecx; reg t939#1 edx; reg s1073#1 ecx; reg t886#1 ecx; reg t887#1 eax; prio _count$1 last; reg _offset$1#1 eax; reg _offset$1#2 eax; reg _offset$1#3 eax; reg _offset$1#4 ecx; reg _offset$1#6 ecx; reg _offset$1#7 ecx` every instruction, register, branch and block is the original's (1292 bytes of 1300); left is one thing: `home` and `otherEnd` have each other's stack slot (the 8 bytes are the shorter offsets and an alignment). c2 sorts equal slots by where the third use of each local stands in the block order, and the original's order needs the third use of `line` in front of that of `otherEnd`: try the entry case in front of the segment-change case in the switch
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
    tls_0.sourceLine = 0;
    int lastFile = 0;
    long offset = -1;
    long header;
    char code[0x40];

    for (Tuple *t = func->graph->first->first; t; t = t->next) {
        tls_0.line = t->line;
        if (Read_line(t))
            tls_0.sourceLine = Read_line(t) + func->firstLine;

        if ((t->flags & TUPLE_IS_INSTR) && Read_line(t)) {
            tls_0.sourceLine = Read_line(t) + func->firstLine;
            if (lastLine != tls_0.sourceLine) {
                lastLine = tls_0.sourceLine;
                tagLINERANGE *range = LinVirtualToLineRange(lastLine);
                int file;
                if (range) {
                    tls_0.lineRange = range;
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
                    int source = tls_0.sourceLine;
                    tls_0.sourceLine = LinSetLinenum(special);
                    int first = func->firstLine;
                    if ((unsigned)(tls_0.sourceLine - first) > 0xffff) {
                        t->line = 0xffff;
                    } else {
                        t->line = Read_sourceLine(&tls_0) - first;
                    }
                    tls_0.sourceLine = source;
                }
            }
            int count;
            if (tls_0.isManaged)
                count = WvmDecode(t, code, offset, 1, out);
            else
                count = decode(func, t, code, offset, 1, segment, out);
            out->Append(code, count, MarkOfThread());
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
                    tls_0.file = file;
            }
            offset = entry->position;
            segment = entry->segment;
            out = CoffGetDataBuffer(segment, 1);
            if (offset != (SymbolEmission::DeferSymbolEmission ? out->used : segment->position + out->used)) {
                long gap = offset - (SymbolEmission::DeferSymbolEmission ? out->used : segment->position + out->used);
                if (tls_0.isManaged)
                    memset(code, 0, gap);
                else
                    memset(code, 0xcc, gap);
                out->Write(code, gap);
            }
            if (tls_0.isManaged) {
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
    if (tls_0.isManaged && (func->flags & FUNC_EH)) {
        int pad = (4 - offset % 4) % 4;
        for (int i = 0; i < pad; i++)
            code[i] = 0;
        out->Write(code, pad);
        offset += pad + WvmEmitEHTable(func, header, out);
    }
    CoffGetDataBuffer(home, 1);
    obj_entryend(symbol);
    if (PogoMasterFlag == 2 && PogoPagePacker && !(func->flags & FUNC_PAGE_PACKED)) {
        PogoRecordSegmentSize(symbol, (otherLabel ? homeEnd : offset) - func->symbol->position);
    }
}
