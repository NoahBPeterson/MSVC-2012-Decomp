#include "tuple.h"

// What a branch's target operand (a kind-4 tuple) points at: a label symbol.
#pragma pack(push, 1)
struct MdLabelSym {
    char field_0[0x18];
    int field_18;                                   // +0x18
    char field_1c[0x18];
    unsigned char field_34;                         // +0x34: 3 for a block label
    char field_35[2];
    struct MdLabelInfo *field_37;                   // +0x37
};
#pragma pack(pop)

struct MdLabelInfo {
    char field_0[0x24];
    unsigned char field_24;                         // +0x24
};

unsigned __fastcall MapOpcode(unsigned op);

// @ 0x101ace70 open 98% other: the range test of the switch: the original tests 0x6af with je ahead of ja, here ja comes first (with 0x6af tested by an if ahead of the switch the order is right, but the table index is then made with add -0x634 for sub 0x634); with that the block order is all that is left. Counts on the switch and on the range checks do not turn it
long __fastcall WvmMdAdjustBranchLength(Tuple **pt, long offset, unsigned char condition, long delta)
{
    Tuple *t = *pt;
    Tuple *src = t->src;
    if (src->kind != 4)
        return 0;
    MdLabelSym *label = (MdLabelSym *)src->field_24;
    if (label->field_34 != 3)
        return 0;
    int len = label->field_18;
    if (label->field_37->field_24 != condition)
        len += delta;
    len -= offset;
    if (len >= -0x80 && len <= 0x7f)
        return 0;
    switch ((unsigned)t->opcode) {
    case 0x63f: t->opcode = MapOpcode(0x627); break;
    case 0x640: t->opcode = MapOpcode(0x628); break;
    case 0x635: t->opcode = MapOpcode(0x62b); break;
    case 0x63e: t->opcode = MapOpcode(0x633); break;
    case 0x641: t->opcode = MapOpcode(0x629); break;
    case 0x6af: t->opcode = MapOpcode(0x6ae); break;
    case 0x634: t->opcode = MapOpcode(0x62a); break;
    case 0x63a: t->opcode = MapOpcode(0x62f); break;
    case 0x636: t->opcode = MapOpcode(0x62c); break;
    case 0x63b: t->opcode = MapOpcode(0x630); break;
    case 0x637: t->opcode = MapOpcode(0x62d); break;
    case 0x63c: t->opcode = MapOpcode(0x631); break;
    case 0x638: t->opcode = MapOpcode(0x62e); break;
    case 0x63d: t->opcode = MapOpcode(0x632); break;
    default: return 0;
    }
    *(unsigned char *)&t->field_24 += 3;
    return 3;
}

// The flow graph of bp.obj, as this file reads it: tagBLOCK and tagARC of
// flowblocks.h, with the fields below 0x24 and past 0xb8 that propagate_freq uses.
struct tagARC;
struct tagBLOCK {
    tagBLOCK *next;             // 0x00
    tagBLOCK *prev;             // 0x04
    tagARC *incoming;           // 0x08
    tagARC *outgoing;           // 0x0c
    char field_10[0x14];        // 0x10..0x23
    int flags;                  // 0x24
    char field_28[0xb8 - 0x28];
    int number;                 // 0xb8: reverse postorder number
    char field_bc[0xd0 - 0xbc];
    __int64 freq;               // 0xd0: executions, out of 100,000,000
};
struct tagARC {
    tagARC *nextOut;            // 0x00: next arc of the source block's outgoing list
    tagARC *nextIn;             // 0x04: next arc of the destination block's incoming list
    tagBLOCK *source;           // 0x08
    tagBLOCK *destination;      // 0x0c
    char field_10[8];           // 0x10
    __int64 freq;               // 0x18: frequency this arc carries
    char field_20[8];           // 0x20
    __int64 pct;                // 0x28: share of the source block's frequency
    __int64 backFreq;           // 0x30: frequency of a back arc into the head block
};

__int64 __fastcall allmul(__int64, __int64);
__int64 __fastcall alldiv(__int64, __int64);

// @ 0x100832c0 forced 0,1,4,16,17,18,19,29,20,21,22,23,24,25,26,34,28,6,7,13,15,8,9,10,11,12,30,31,2,3,5,32,14,27,33; speed off; counts entry=1000 bi@9.0=0:0:0 bi@33.0=0:0:0 bi@41.0=0:0:0 fill
void __fastcall propagate_freq(tagBLOCK *block, tagBLOCK *head)
{
    int flags = block->flags;
    if (flags & 1)
        return;
    tagARC *arc;
    if (block != head) {
        arc = block->incoming;
        while (arc) {
            if (!(arc->source->flags & 1) && arc->source->number < arc->destination->number)
                return;
            arc = arc->nextIn;
        }
        block->freq = 0;
        __int64 back = 0;
        for (arc = block->incoming; arc; arc = arc->nextIn) {
            if (arc->source->number < arc->destination->number)
                block->freq += arc->freq;
            else
                back += arc->backFreq;
        }
        if (back > 99999999)
            back = 99999999;
        block->freq = block->freq * 100000000 / (100000000 - back);
    } else {
        block->freq = 100000000;
    }
    block->flags = flags | 1;
    for (arc = block->outgoing; arc; arc = arc->nextOut) {
        arc->freq = arc->pct * block->freq / 100000000;
        if (arc->destination == head)
            arc->backFreq = arc->pct * block->freq / 100000000;
    }
    for (arc = block->outgoing; arc; arc = arc->nextOut) {
        if (arc->source->number < arc->destination->number)
            propagate_freq(arc->destination, head);
    }
}

// ---- coffemit.obj ----

// A buffer of an Ifile: a ring of them stands off tagIFILE::buf.
struct IfileBuf {
    IfileBuf *next;                                 // 0x00
    unsigned used;                                  // 0x04
    unsigned size;                                  // 0x08
    char *data;                                     // 0x0c
    char field_10[4];                               // 0x10
    unsigned char flags;                            // 0x14
};
struct IfileState {
    char field_0[0x4d];
    unsigned char flags;                            // 0x4d
};
struct IfileSig {
    char field_0[0x1c];
    int field_1c;                                   // 0x1c: the signature computed so far
};
struct tagIFILE {
    IfileBuf *buf;                                  // 0x00: the buffer being written
    unsigned written;                               // 0x04
    char field_8[8];
    IfileState *state;                              // 0x10
};
// The thread's ifile state, at the offsets this file reads.
struct IfileThread {
    char field_0[0x58e4];
    IfileSig *sig;                                  // 0x58e4
    char field_58e8[4];
    tagIFILE *ifile;                                // 0x58ec
    int mode;                                       // 0x58f0
};

class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };

extern "C" int _tls_index;                          // __tls_index: slot index into the thread-local array
extern "C" unsigned long __readfsdword(unsigned long);
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern unsigned g_103e6fe8;
extern void *(__fastcall *g_103e6fb4)(unsigned);
extern "C" __declspec(dllimport) void *__cdecl memcpy(void *, const void *, unsigned);
extern "C" __declspec(dllimport) int __cdecl SigForPbCb(char *, unsigned, int);
extern "C" void *__cdecl memset(void *, int, unsigned);

void __declspec(noreturn) __fastcall assert(const unsigned short *, int);
struct DATABUF;
DATABUF *__fastcall IfileAllocFixedBuf(unsigned long, int);
void *__fastcall p2malloc(unsigned);
void __fastcall CoffSpillIfilesToTmpFiles();

static __forceinline int ModeOf(IfileThread *thread)
{
    int mode = thread->mode;
    __assume(thread != 0);                          // Keeps both reads, as in the original.
    return mode;
}

// @ 0x1011f890 open 89% layout: the assert exits are folded into CoffUpdateChecksum's cold piece in the original, so they cannot be followed; the TLS block and the roles of n and the buffer pointer differ too
void __fastcall IfilePutNbytes(const char *buf, unsigned n, int fill)
{
    if (!n)
        return;
    IfileThread *thread = (IfileThread *)((void **)__readfsdword(0x2c))[_tls_index];
    tagIFILE *f = thread->ifile;
    if (f->state && (f->state->flags & 2)) {
        f->written += n;
        return;
    }
    IfileBuf *b = f->buf;
    if (!b) {
        b = (IfileBuf *)IfileAllocFixedBuf(n >= 0x28 ? n : 0x28, 0);
        f->buf = b;
        b->next = b;
    }
    unsigned avail = b->size - b->used;
    if (avail < n) {
        IfilePutNbytes(buf, avail, fill);
        n -= avail;
        if (!fill)
            buf += avail;
        unsigned size = 2 * b->size;
        if (size >= 500)
            size = 500;
        if (size <= n)
            size = n;
        IfileBuf *nb = (IfileBuf *)g_103e6fb4(0x18);
        if (size) {
            nb->data = (char *)p2malloc(size);
            nb->size = size;
        }
        nb->flags &= 0xfe;
        nb->next = f->buf->next;
        f->buf->next = nb;
        f->buf = nb;
        b = nb;
    }
    if (n) {
        unsigned room = b->size - b->used;
        b->flags &= 0xdf;
        if (n > room)
            assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\coffemit.c", 0xc68);
        if (fill) {
            memset(b->data + b->used, *buf, n);
        } else {
            char *d = b->data + b->used;
            if (n > 8) {
                memcpy(d, buf, n);
            } else {
                for (unsigned k = n; k; k--)
                    *d++ = *buf++;
            }
        }
        b->used += n;
    }
    if (ModeOf(thread)) {
        char *p = b->data + b->used - n;
        if (ModeOf(thread) != 1)
            assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\coffemit.c", 0x79e);
        if (thread->sig)
            thread->sig->field_1c = SigForPbCb(p, n, thread->sig->field_1c);
    }
    f->written += n;
    g_103e6fe8 += n;
    if (Ltcg.value && g_103e6fe8 > 0x8f0d180)
        CoffSpillIfilesToTmpFiles();
}
