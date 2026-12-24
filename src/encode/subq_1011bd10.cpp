// build: ltcg
// Gives every instruction, label and function its offset in its segment, and adds the padding for alignment
// (encode.obj).
#include <intrin.h>
#include "accessors.h"

CHECKED_READ(line)
CHECKED_READ(size)

class ValidateNoWorkerWrite {
};
template<class T, class V> class AccessControlled {
    T value;
public:
    operator T() const { return value; }
};

struct tagLOCBLK;
class Tuple;

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0xc];
    tagSYMBOL *segment;             // 0c
    char field_10[8];
    long position;                  // 18: the offset in the segment; of a segment: where the next function starts
    char field_1c[0x35 - 0x1c];
    signed char labelKind;          // 35
    char field_36[0x47 - 0x36];
    unsigned short field_47_0 : 2;  // 47
    unsigned short isAligned : 1;
    unsigned short field_47_3 : 1;
    unsigned short isUnaligned : 1;
    unsigned short field_47_5 : 11;
    char field_49[0x70 - 0x49];
    int prologSize;                 // 70
    int epilogStart;                // 74
};
#pragma pack(pop)
struct tagSYM {
    tagSYMBOL *symbol;              // 00
};

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned short Size() const { return (unsigned short)bits & 0xfff; }
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                    // 04
    unsigned long opcode;           // 08
    unsigned char kind;             // 0c
    unsigned char flags;            // 0d
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                 // 10
    int field_14;
    Tuple *prev;                    // 18
    int field_1c;
    unsigned short line;            // 20
    unsigned short field_22;
    unsigned char size;             // 24: of an instruction, in bytes
    char field_25[3];
    union {
        tagSYM *entry;              // 28: of an entry
        tagSYMBOL *segment;         // 28: of a segment change
        int alignment;              // 28: of an alignment
    };
    union {
        tagSYMBOL *label;           // 2c
        tagLOCBLK *lexicalBlock;    // 2c
    };
    Tuple *src;                     // 30
    Tuple *aliases;                 // 34: other labels of the same place

    static Tuple *FindNextLabelOrInstr(Tuple *);
    static Tuple *FindNextInstrSegment(Tuple *);
    static Tuple *MakeInstr(unsigned long, TupleType, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static void Remove(Tuple *, int);
};
enum { TUPLE_IS_INSTR = 1, TUPLE_FLAG_2 = 2 };
enum {
    KIND_PSEUDO = 0x16,
    KIND_ENTRY = 0x17,
    KIND_EXIT = 0x18,
    KIND_LABEL = 0x1a,
    KIND_DATA = 0x1f,
};
enum {
    OPSWITCH = 0x74,
    OPALIGN = 0x16a,
    OPPROLOGEND = 0x595,
    OPEPILOGSTART = 0x597,
    OPBLOCKSTART = 0x598,
    OPBLOCKEND = 0x599,
    OPALIGNTO = 0x59c,
    OPSEGMENT = 0x59f,
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                   // 1c
};
struct tagFLOWGRAPH {
    tagBLOCK *first;                // 00
};
// The code of a function that stands in another segment.
struct SEPCODE {
    tagSYMBOL *label;               // 00
    Tuple *start;                   // 04
    SEPCODE *next;                  // 08
    int begin;                      // 0c
    int length;                     // 10
};
struct tagFUNC {
    tagSYMBOL *symbol;              // 00
    int field_4;
    tagFLOWGRAPH *graph;            // 08
    char field_c[0x48 - 0xc];
    int firstLine;                  // 48
    char field_4c[0x6c - 0x4c];
    int length;                     // 6c
    int field_70;
    int field_74;
    int field_78;
    int field_7c;
    char field_80[0xe4 - 0x80];
    union {
        unsigned ehFlags;           // e4
        struct {
            unsigned field_e4_0 : 19;
            unsigned isPagePacked : 1;
            unsigned field_e4_20 : 12;
        };
    };
    unsigned flags;                 // e8
    tagSYMBOL *otherLabel;          // ec
    int otherStart;                 // f0
    int otherLength;                // f4
    SEPCODE *others;                // f8
};
enum { FUNC_PAGE_PACKED = 0x80000, FUNC_EH = 0x5a00000 };           // e4
enum { FUNC_COMDAT = 0x40000000 };      // e8

struct DATABUF {
    DATABUF *next;                  // 00
    unsigned used;                  // 04
    int size;                       // 08
    char *data;                     // 0c
    int field_10;
    unsigned char isFixed : 1;      // 14
    unsigned char isComdat : 1;
    unsigned char isFree : 1;
    unsigned char isManaged : 1;
    unsigned char field_14_4 : 1;
    unsigned char field_14_5 : 3;
    char field_15[3];
    tagSYMBOL *segment;             // 18
    tagSYMBOL *function;            // 1c
    int field_20;
};
struct tagMOD {
    char field_0[0x394];
    unsigned field_394_0 : 12;      // 394
    unsigned debugBlocks : 1;
    unsigned field_394_13 : 12;
    unsigned field_394_25 : 1;
    unsigned field_394_26 : 6;
};

// The thread's state starts at offset 8 of its block. The link of this file alone shows offsets in the block, so the
// block is laid out here.
struct ThreadState {
    char field_8[0x850 - 8];
    tagMOD *compiland;              // 850
    char field_854[0xca04 - 0x854];
    DATABUF *buffers;               // ca04
    char field_ca08[0xdcb0 - 0xca08];
    int sourceLine;                 // dcb0
    char field_dcb4[0xdcbc - 0xdcb4];
    int line;                       // dcbc
    char field_dcc0[0xdcf4 - 0xdcc0];
    int field_dcf4;
    char field_dcf8[0xdd08 - 0xdcf8];
    int field_dd08;
    char field_dd0c[0xdd24 - 0xdd0c];
    tagSYMBOL *function;            // dd24
    char field_dd28[0x123f4 - 0xdd28];
    int isManaged;                  // 123f4: the function becomes IL
    char field_123f8[0x12424 - 0x123f8];
    int ehClauses;                  // 12424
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
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern TupleType g_103e7350;
extern void *(__fastcall *g_103e6fb4)(unsigned);        // allocates

char *getmem(unsigned, unsigned);
int AlignmentWins(Tuple *, int);
DATABUF *CoffGetDataBuffer(tagSYMBOL *, int);
void LexicalBlockUpdateBlockBinaryLocation(tagLOCBLK *, tagSYMBOL *, unsigned long);
void LexicalBlockAddBlockBinaryLocation(tagLOCBLK *, tagSYMBOL *, unsigned long);
long MdmAlignFuncStartForHotPatch(long, tagSYMBOL *, int, int);

// These two stand here with their bodies (src/tuple), as the caller relies on ecx and edx over the calls.
__declspec(noinline) Tuple *Tuple::FindNextInstrSegment(Tuple *t)
{
    for (t = t->next; t; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR)
            return t;
        if (t->opcode == OPSEGMENT)     // the segment ends here: no instruction in it
            return 0;
    }
    return 0;
}

__declspec(noinline) Tuple *Tuple::FindNextLabelOrInstr(Tuple *t)
{
    for (t = t->next; t; t = t->next)
        if ((t->flags & TUPLE_IS_INSTR) || t->kind == KIND_LABEL)
            return t;
    return 0;
}

// The address of the state gets out, so that c2 reads it again after a store through a pointer.
__declspec(noinline) ThreadState *StateOfThread()
{
    return &tls_0.state;
}

// CoffGetDataBuffer, as the original has it inline for a function's first segment.
static __forceinline DATABUF *GetBuffer(ThreadBlock *block, tagSYMBOL *segment)
{
    DATABUF *buffer;
    for (buffer = block->state.buffers; buffer; buffer = buffer->next)
        if (buffer->segment == segment)
            break;
    if (!buffer) {
        buffer = (DATABUF *)g_103e6fb4(sizeof(DATABUF));
        buffer->isFixed = 1;
        buffer->segment = segment;
        buffer->function = block->state.function;
        buffer->next = block->state.buffers;
        block->state.buffers = buffer;
    }
    return buffer;
}

static __forceinline unsigned IsAligned(const tagSYMBOL *symbol)
{
    unsigned value = symbol->isAligned;
    __assume(value < 2);
    return value;
}

static __forceinline unsigned IsUnaligned(const tagSYMBOL *symbol)
{
    unsigned value = symbol->isUnaligned;
    __assume(value < 2);
    return value;
}

static __forceinline unsigned char IsNotPagePacked(const tagFUNC *func)
{
    unsigned char value = ~func->isPagePacked & 1;
    __assume(value < 2);
    return value;
}

// Offsets count from the start of the function's own bytes while the symbols are written later.
static __forceinline int InBuffer(int offset, const tagSYMBOL *segment)
{
    if (!SymbolEmission::DeferSymbolEmission)
        offset -= segment->position;
    return offset;
}

static __forceinline void InsertPadding(Tuple *t, int size, unsigned char flags)
{
    Tuple *padding = Tuple::MakeInstr(OPALIGN, g_103e7350, Tuple::InsertBefore, t);
    padding->flags |= flags;
    padding->line = 0;
    padding->size = size;
}

#pragma optimize("t", on)      // the original is compiled for speed (it was hot in the profile)
// @ 0x1011bd10 open 87% regalloc: whole body; the original keeps t in esi, next in edi and `offset` in ebx with a copy in memory, c2 keeps t in ebx, `offset` in edi and `next` in memory here, which also moves the reloads. With t, next and `offset` forced there and 20 more register and priority lines about 220 of 563 instructions still differ. The entry reads the state through one pointer, as the original does; the original also tests DeferSymbolEmission a second time there
void EncSetOffsets(tagFUNC *func, unsigned char insert, unsigned char)
{
    int saved78 = func->field_78;
    int saved74 = func->field_74;
    int saved7c = func->field_7c;
    tagSYMBOL *symbol = func->symbol;
    DATABUF *out = 0;
    int savedOffset = -1;
    int inProlog = 0;
    int inOther = 0;
    SEPCODE *other = 0;
    int epilogOpen = 0;
    tagSYMBOL *entry = 0;
    tagSYMBOL *segment = 0;
    int offset = -1;

    func->otherLabel = 0;
    Tuple *next;
    for (Tuple *t = func->graph->first->first; t; t = next) {
        next = t->next;
        unsigned short line = t->line;
        if (line) {
            ThreadState *state = &tls_0.state;
            __assume(state != 0);
            state->sourceLine = line + func->firstLine;
        }

        switch (t->kind) {
        case 0x0c: case 0x0d: case 0x0e: case 0x0f: case 0x10:
        case 0x11: case 0x12: case 0x13: case 0x14: case 0x15:
        case KIND_DATA:
            line = t->line;
            tls_0.state.line = line;
            if (line)
                tls_0.state.sourceLine = line + func->firstLine;
            offset += t->size;
            break;

        case KIND_PSEUDO:
            switch (t->opcode) {
            case OPPROLOGEND:
                if (inProlog) {
                    inProlog = 0;
                    symbol->prologSize = offset - symbol->position;
                }
                break;

            case OPEPILOGSTART:
                epilogOpen = 0;
                if (!inOther)
                    symbol->epilogStart = offset == -1 ? 0 : offset - symbol->position;
                break;

            case OPBLOCKSTART:
                if (insert && (!tls_0.state.field_dcf4 || FWvmSafe) && tls_0.state.compiland->debugBlocks &&
                    t->lexicalBlock)
                    LexicalBlockAddBlockBinaryLocation(t->lexicalBlock, symbol, offset);
                break;

            case OPBLOCKEND:
                if (insert && (!tls_0.state.field_dcf4 || FWvmSafe) && tls_0.state.compiland->debugBlocks &&
                    t->lexicalBlock)
                    LexicalBlockUpdateBlockBinaryLocation(t->lexicalBlock, symbol, offset);
                break;

            case 0x59a: case 0x59b: case 0x59d: case 0x59e:
            case 0x5a1: case 0x5a5: case 0x5a6: case 0x5ae:
                break;

            case OPALIGNTO: {
                int pad = (t->alignment - offset) & (t->alignment - 1);
                if (pad && insert)
                    InsertPadding(t, pad, TUPLE_FLAG_2);
                offset += pad;
                break;
            }

            case OPSEGMENT: {
                if (!Tuple::FindNextInstrSegment(t)) {
                    Tuple::Remove(t, 0);
                    break;
                }
                if (!inOther)
                    savedOffset = offset;
                else if (other)
                    other->length = offset - other->begin;
                out->size = InBuffer(offset, segment);
                segment = t->segment;
                out = CoffGetDataBuffer(segment, 0);
                if (SymbolEmission::DeferSymbolEmission)
                    offset = 0;
                else
                    offset = segment->position;
                Tuple *first = Tuple::FindNextLabelOrInstr(t);
                if (!inOther) {
                    inOther = 1;
                    func->otherLabel = first->label;
                    func->otherStart = offset;
                }
                if (insert == 1) {
                    other = (SEPCODE *)getmem(0, sizeof(SEPCODE));
                    other->begin = offset;
                    other->label = first->label;
                    other->start = t;
                    other->next = func->others;
                    func->others = other;
                }
                break;
            }

            default:
                __assume(0);
            }
            break;

        case KIND_ENTRY: {
            ThreadBlock *block = &tls_0;
            __assume(block != 0);
            entry = t->entry->symbol;
            inOther = 0;
            other = 0;
            if (segment)
                out->size = InBuffer(offset, segment);
            segment = entry->segment;
            out = GetBuffer(block, segment);
            if (offset == -1) {
                if (SymbolEmission::DeferSymbolEmission)
                    offset = 0;
                else
                    offset = out->segment->position;
                if (SymbolEmission::DeferSymbolEmission) {
                    if (func->flags & FUNC_COMDAT) {
                        out->isComdat = 1;
                        out->isManaged = block->state.isManaged;
                        out->field_14_4 = block->state.compiland->field_394_25;
                        out->isFree = IsNotPagePacked(func);
                    }
                } else {
                    int useAlignment;
                    if (func->ehFlags & FUNC_PAGE_PACKED) {
                        useAlignment = 0;
                        _ReadWriteBarrier();    // keeps c2 from computing it without a branch
                    } else {
                        useAlignment = 1;
                    }
                    offset = MdmAlignFuncStartForHotPatch(offset, segment, useAlignment, block->state.isManaged);
                }
                if (!(func->flags & FUNC_COMDAT))
                    offset = MdmAlignFuncStartForHotPatch(offset + out->size, segment, 0, block->state.isManaged);
                inProlog = 1;
            }
            if (!SymbolEmission::DeferSymbolEmission || func->isPagePacked)
                entry->position = offset;
            if (block->state.isManaged)
                offset += 0xc;
            break;
        }

        case KIND_EXIT:
            if (inOther) {
                func->otherLength = offset - func->otherStart;
                if (other)
                    other->length = offset - other->begin;
            }
            if (savedOffset != -1) {
                out->size = InBuffer(offset, segment);
                offset = savedOffset;
                savedOffset = -1;
                segment = entry->segment;
                out = CoffGetDataBuffer(segment, 0);
            }
            out->size = InBuffer(offset, segment);
            func->length = offset - symbol->position;
            if (tls_0.state.isManaged)
                func->length -= 0xc;
            if (epilogOpen)
                symbol->epilogStart = func->length;
            break;

        case KIND_LABEL: {
            int labelKind = t->label->labelKind;
            int pad;
            if (IsAligned(t->label) && !IsUnaligned(t->label) && !tls_0.state.isManaged && tls_0.state.field_dd08 &&
                tls_0.state.field_dcf4 && !FWvmSafe && offset % 16 > 0 && AlignmentWins(t, offset) &&
                segment == symbol->segment)
                pad = -offset & 0xf;
            else if (labelKind == 2 && t->next->opcode == OPSWITCH && t->next->type.Size() == 4)
                pad = -offset & 3;
            else
                pad = 0;
            if (pad) {
                if (insert)
                    InsertPadding(t, pad, 0);
                offset += pad;
            }
            if (savedOffset == -1)
                epilogOpen = 1;
            t->label->position = offset;
            t->label->segment = segment;
            for (Tuple *alias = t->aliases; alias; alias = alias->next) {
                alias->label->position = offset;
                alias->label->segment = segment;
            }
            break;
        }
        }
    }

    out->size = InBuffer(offset, segment);
    tls_0.state.sourceLine = 0;
    if (tls_0.state.isManaged && (func->ehFlags & FUNC_EH)) {
        // The table of the exception clauses follows the code, aligned to 4.
        out = CoffGetDataBuffer(func->symbol->segment, 0);
        int end = func->symbol->segment->position + out->size;
        end += (4 - end % 4) % 4;
        out->size = end + tls_0.state.ehClauses * 24 + 4;
    }
    func->field_74 = saved74;
    func->field_78 = saved78;
    func->field_7c = saved7c;
}
#pragma optimize("", on)
