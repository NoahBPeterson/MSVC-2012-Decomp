// Shared types and declarations for the renaming passes of ssa_alias.obj.
// Offsets are read off the code of 17.00.61030.
#pragma once
#include "accessors.h"
#include <intrin.h>
#pragma intrinsic(_BitScanForward, _ReadWriteBarrier)

class Tuple;
struct tagBLOCK;
struct tagKillAct;
typedef unsigned __int64 BitWord;

enum SSACLASS { SSACLASS_ONE = 1, SSACLASS_TWO = 2, SSACLASS_THREE = 3 };
enum SSA_CONTEXT { SSA_CONTEXT_ONE = 1, SSA_CONTEXT_TWO = 2 };
enum tagMEMPOOL { MEMPOOL_17 = 0x17, MEMPOOL_18 = 0x18, MEMPOOL_19 = 0x19 };

struct tagSYM {
    unsigned type;                                      // 0x00, a TupleType: bits 12..16 the base type
    int field_4;                                        // 0x04
    unsigned char kind;                                 // 0x08, 1: a register, 2: a global register
    unsigned char field_9;                              // 0x09
    unsigned char field_a;                              // 0x0a
    unsigned char field_b;                              // 0x0b
    tagSYM *base;                                       // 0x0c, the whole this one is a part of
    int field_10;                                       // 0x10, set: its address is taken
    int field_14;                                       // 0x14
    Tuple *def;                                         // 0x18, of a temporary: the instruction
    int field_1c;                                       // 0x1c
    unsigned number;                                    // 0x20
    int size;                                           // 0x24
    int offset;                                         // 0x28, in the base
    int field_2c[6];                                    // 0x2c
    unsigned char field_44;                             // 0x44
};

class TupleType {
public:
    unsigned bits;
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    int IsCompatibleWith(TupleType other) const;
};

class Tuple {
public:
    void *vtable;                                       // 0x00
    Tuple *next;                                        // 0x04
    unsigned opcode;                                    // 0x08
    unsigned char kind;                                 // 0x0c
    unsigned char flags;                                // 0x0d, 1: an instruction
    unsigned char field_e;                              // 0x0e
    unsigned char condition;                            // 0x0f
    TupleType type;                                     // 0x10
    unsigned ssaKind : 2;                               // 0x14
    unsigned defNo : 30;                                // 0x14, the number of the definition, 0: none
    Tuple *ud_link;                                     // 0x18
    int field_1c[2];                                    // 0x1c
    union { tagSYM *sym; struct { unsigned char field_24; unsigned char state; }; };   // 0x24
    union { tagSYM *reg; int hash; };                   // 0x28
    int field_2c;                                       // 0x2c
    Tuple *src;                                         // 0x30
    Tuple *dst;                                         // 0x34

    static int CmpMemRefFields(Tuple *a, Tuple *b);
    static unsigned char IsOpcodeSignSensitive(unsigned long opcode);
    void set_ssa_DefNo(unsigned value);
};

struct tagARC {
    tagARC *nextOut;                                    // 0x00
    tagARC *nextIn;                                     // 0x04
    tagBLOCK *source;                                   // 0x08
    tagBLOCK *destination;                              // 0x0c
};

struct tagBLOCK {
    tagBLOCK *next;                                     // 0x00
    tagBLOCK *prev;                                     // 0x04
    tagARC *incoming;                                   // 0x08
    tagARC *outgoing;                                   // 0x0c
    int field_10[3];                                    // 0x10
    Tuple *first;                                       // 0x1c
    Tuple *last;                                        // 0x20
};

struct BlockList { tagBLOCK *first; tagBLOCK *last; };
struct tagFUNC { int field_0[2]; BlockList *blocks; };

// One entry of a rename stack.
struct tagOPTRENAME {
    int state;                                          // 0x00, 3: killed
    tagBLOCK *block;                                    // 0x04
    Tuple *def;                                         // 0x08
    int hash;                                           // 0x0c
    int uses;                                           // 0x10
    tagKillAct *killActions;                            // 0x14
    tagOPTRENAME *prev;                                 // 0x18, the entry below
    tagOPTRENAME *covering;                             // 0x1c, the next definition of a part of the same symbol
    tagOPTRENAME *parts;                                // 0x20
    int field_24;                                       // 0x24
};

#pragma pack(push, 4)
// A sparse bit vector: a sorted chain of 64-bit words.
struct tagSBV {
    unsigned long firstBit;                             // 0x00
    BitWord bits;                                       // 0x04
    tagSBV *next;                                       // 0x0c
};
struct tagSBVNEXTPOS {
    tagSBV *node;                                       // 0x00
    BitWord bits;                                       // 0x04, not visited yet
};
#pragma pack(pop)

struct tagBV {
    tagSBV *head;                                       // 0x00
    int pool : 8;                                       // 0x04
    unsigned bitCount : 24;
};

struct VectorPools {
    tagSBV *first[47];
    tagSBV *last[47];
};
extern __declspec(thread) VectorPools tls_450;          // the free nodes, by pool

struct pool { pool *next; unsigned size; };
struct pool_header {
    pool *blocks;                                       // 0x00
    char *next;                                         // 0x04
    unsigned left;                                      // 0x08
    char *spare;                                        // 0x0c
    unsigned spareLeft;                                 // 0x10
};
class MEMALLO {
public:
    pool_header pools[47];
    static pool *GetPool();
};
extern __declspec(thread) MEMALLO tls_8;

struct HshEntry { HshEntry *next; int value; Tuple *tuple; };
struct SymHshEntry { SymHshEntry *next; int value; tagSYM *sym; int field_c; };

extern __declspec(thread) char *tls_113f4;              // the register symbols
extern __declspec(thread) tagOPTRENAME **tls_11460;     // the rename stacks, and which of them are in use:
extern __declspec(thread) tagOPTRENAME **tls_11464;
extern __declspec(thread) tagOPTRENAME **tls_11468;
extern __declspec(thread) tagBV *tls_1146c;
extern __declspec(thread) tagBV *tls_11474;             // with tls_11464
extern __declspec(thread) tagBV *tls_11478;             // with tls_11460
extern __declspec(thread) tagBV *tls_1147c;             // with tls_11468
extern __declspec(thread) tagOPTRENAME **tls_11484;     // by definition number
extern __declspec(thread) int *tls_11488;               // definition number -> hash value
extern __declspec(thread) HshEntry **tls_1148c;         // the indirect operands seen so far, 0xd3 buckets
extern __declspec(thread) SymHshEntry **tls_11490;      // the symbols
extern __declspec(thread) int tls_11498;
extern __declspec(thread) int tls_1149c;                // the last values given out
extern __declspec(thread) int tls_114a0;
extern __declspec(thread) unsigned tls_114a8;
extern __declspec(thread) int tls_114b8;                // parts of a symbol are renamed with it
extern __declspec(thread) int tls_114c8;
extern __declspec(thread) unsigned tls_114dc;           // the last definition number

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled {
public:
    T value;
    __forceinline operator T() const { return value; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;
extern const BitWord BIT_masks[];
extern const BitWord BIT_clear_masks[];

int SsaOptHshLeaf(Tuple *t);
int SsaOptHshEa(Tuple *t);
int SsaOptHshConst(Tuple *t);
int SsaOptHshSymAddr(Tuple *t);
int SsaOptHshIndir(Tuple *t);
void SsaIncreaseCurrentVarLimit();
int SsaCmpTupleTrees(Tuple *a, Tuple *b);
int SsaCmpOpLeafs(Tuple *a, Tuple *b);
tagOPTRENAME *SsaOptTos(int hash, Tuple *t);
void SsaOptRenamePhiArg(Tuple *t, int index);
tagSYM *SsaOptUnaliasedScalarSym(Tuple *t);
tagOPTRENAME *SsaOptPushDefRename(Tuple *t, SSA_CONTEXT context, Tuple *leaf, int hash, tagBLOCK *block);
tagOPTRENAME **SsaObtainStackAndBv(Tuple *instr, Tuple *leaf, tagBV **bvOut);
tagOPTRENAME *SsaOptMaintainAssociateSet(Tuple *leaf, Tuple *t, int hash, tagOPTRENAME *ren, tagOPTRENAME *old,
                                         tagBLOCK *block);
void SsaRealloc(int extra, int which);
void SsaInsertVirtualDominanceFrontier(tagOPTRENAME *ren, tagBLOCK *block, int kind);
void SsaOptInsertRho(Tuple *leaf, Tuple *where, tagOPTRENAME *ren, tagBLOCK *block);
void SsaOptEnd(tagBLOCK *block, int arg, int unused, SSACLASS cls);
int SsaOptIsAliasedRenameCandidate(Tuple *t);
void SsaOptKillReaching(Tuple *t, tagBLOCK *block, SSACLASS cls);
void SsaLoptRenameInstrUnaliased(Tuple *t, tagBLOCK *block, int isInstr);
void SsaLoptRenameInstrOperation(Tuple *t, tagBLOCK *block, int isInstr);
void SsaLoptTerminatePartials(tagBLOCK *block);
void SsaLoptRenameLval(Tuple *leaf, Tuple *t, tagBLOCK *block, int isInstr);
void SsaLoptRenameRval(Tuple *leaf, Tuple *t, tagBLOCK *block, SSACLASS cls);
void SsaLoptPushEntryTup(Tuple *t, tagBLOCK *block, SSACLASS cls);
unsigned long SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
void SbvFreeList(tagBV *bv);
int GrgIsDummyGlobreg(tagSYM *sym);
tagSYM *SymKeyToSym(unsigned long key);
char *getmem(unsigned pool, unsigned size);
void freemem(tagMEMPOOL pool);
extern "C" void *__cdecl memset(void *dst, int value, unsigned n);

void *p2malloc(unsigned size);

// getmem (0x10128440), inlined.
static __forceinline char *PoolAlloc(int index, unsigned size)
{
    MEMALLO *m = &tls_8;
    pool_header *h = &m->pools[index];
    size = (size + 7) & ~7u;
    if (size <= h->spareLeft) {
        char *p = h->spare;
        h->spare = p + size;
        h->spareLeft -= size;
        return p;
    }
    if (size <= h->left) {
        char *p = h->next;
        h->next = p + size;
        h->left -= size;
        return p;
    }
    if (size > 0xff8) {
        pool *b = (pool *)p2malloc(size + 8);
        if (h->blocks) {
            b->next = h->blocks->next;
            h->blocks->next = b;
            h->spareLeft = 0;
        } else {
            h->blocks = b;
            b->next = 0;
            h->left = 0;
        }
        b->size = size;
        b++;
        memset(b, 0, size & ~3u);
        return (char *)b;
    }
    pool *b = MEMALLO::GetPool();
    char *data = (char *)(b + 1);
    if (0xff8 - size < h->left) {
        b->next = h->blocks->next;
        h->blocks->next = b;
        h->spareLeft = b->size - size;
        memset(data, 0, b->size & ~3u);
        h->spare = data + size;
        return data;
    }
    b->next = h->blocks;
    h->spareLeft = h->left;
    h->spare = h->next;
    h->blocks = b;
    h->next = data;
    h->left = b->size - size;
    memset(data, 0, b->size & ~3u);
    h->next += size;
    return data;
}

// The mask is kept in a local for the original's `and` (docs/codegen.md).
static __forceinline int IsKind(Tuple *t, int kinds)
{
    int mask = (1 << t->kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline tagSYM *UnaliasedScalarSym(Tuple *t)
{
    if (t->kind == 2)
        return t->sym;
    if (t->kind == 1 && t->reg && t->reg->kind == 2 && GrgIsDummyGlobreg(t->reg))
        return t->sym;
    return t->reg ? t->reg : t->sym;
}

// Reads the kind each time: the original compares it in memory, once for every test.
template<class T> static __forceinline unsigned char Read_kind(T *p)
{
    return *(volatile unsigned char *)&p->kind;
}

// The barrier keeps a size that is too large from skipping the tests of the other types.
static __forceinline bool IsShortVector(tagSYM *sym, unsigned base, unsigned type)
{
    _ReadWriteBarrier();
    return base == type && ((unsigned short)sym->type & 0xfff) <= 0x10;
}

// Whether a partial definition of the symbol defines all of it: a register of at least four bytes.
static __forceinline bool IsWholeReg(tagSYM *sym)
{
    if (sym->kind != 1)
        return false;
    unsigned base = (sym->type >> 12) & 0x1f;
    if (((1 << base) & 0x1e) && ((unsigned short)sym->type & 0xfff) >= 4)
        return true;
    if (base == 5)
        return true;
    if ((IsShortVector(sym, base, 12) || IsShortVector(sym, base, 13) || IsShortVector(sym, base, 14)) &&
        sym->size == 0x80)
        return true;
    return false;
}

// SbvNextEx (0x100d8c80), inlined, with the cursor in locals.
static __forceinline unsigned long NextBitOf(tagBV *bv, tagSBV *&node, BitWord &bits)
{
    if (bv) {
        node = bv->head;
        if (node)
            bits = node->bits;
        else
            bits = 0;
    } else if (!bits) {
        if (!node)
            return ~0UL;
        node = node->next;
        if (!node)
            return ~0UL;
        bits = node->bits;
    }
    unsigned long low = (unsigned long)bits;
    unsigned long word, base;
    if (low) {
        word = low;
        base = 0;
    } else {
        word = (unsigned long)(bits >> 32);
        base = 32;
    }
    unsigned long offset;
    if (!_BitScanForward(&offset, word))
        return ~0UL;
    unsigned long pos = offset + base;
    __assume(pos < 64);                                 // keeps the sum apart from the next one
    unsigned long bit = node->firstBit + pos;
    bits &= BIT_clear_masks[bit & 63];
    return bit;
}

// The assertion behind the inlined call keeps the jumps of its `return -1` from being threaded through the caller's test.
static __forceinline unsigned long NextBit(tagBV *bv, tagSBV *&node, BitWord &bits)
{
    unsigned long bit = NextBitOf(bv, node, bits);
    __assume(bit == ~0UL || node != 0);
    return bit;
}
