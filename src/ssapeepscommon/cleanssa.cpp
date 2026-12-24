// The CleanSSA pass: its per-function state, the propagation of the
// definitions that reach each block, and the proof that two definitions are
// the same constant.
struct tagBLOCK;

class TupleType {
public:
    unsigned bits;                  // bits 0..11 the size, 12..16 the base type
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned short Size() const { return (unsigned short)bits & 0xfff; }
};

class Tuple {
public:
    char pad_0[0x10];               // 0x00
    TupleType type;                 // 0x10
    char pad_14[0x28 - 0x14];       // 0x14
    __int64 value;                  // 0x28: of an integer constant

    static __int64 FixIval(__int64 value, TupleType type);
};

enum tagMEMPOOL { MEMPOOL_SSA = 8 };

// The 32 registers that CleanSSA tracks, and the flags register.
enum { TRACKED_REGS = 33 };

struct tagBV {
    unsigned __int64 *words;        // 0x00
};

// An entry of a block's predecessor list.
struct BlockEdge {
    void *field_0;                  // 0x00
    BlockEdge *next;                // 0x04
    tagBLOCK *block;                // 0x08
};

struct tagBLOCK {
    tagBLOCK *next;                 // 0x00
    void *field_4;                  // 0x04
    BlockEdge *preds;               // 0x08
    char pad_0c[0xb8 - 0x0c];       // 0x0c
    unsigned number;                // 0xb8
};

struct tagFUNC {
    char pad[8];
    tagBLOCK **blocks;              // 0x08
};

// The thread's state.
struct ThreadState {
    char pad_0[0xdc50];
    unsigned blocks;                // 0xdc50: number of blocks
    char pad_dc54[0x114dc - 0xdc54];
    unsigned definitions;           // 0x114dc: number of SSA definitions
    char pad_114e0[0x11ccc - 0x114e0];
    tagBV *trackedRegs;             // 0x11ccc
    Tuple **volatile operands;               // 0x11cd0: a definition's operand
    int trackedIndex[0x160];        // 0x11cd4: index of a tracked register
    unsigned *made[TRACKED_REGS];   // 0x12254: per block, the definition made in it
    unsigned *atStart[TRACKED_REGS];    // 0x122d8: per block, the one that reaches its start
    unsigned *atEnd[TRACKED_REGS];  // 0x1235c: per block, the one that reaches its end
    unsigned nextSet;               // 0x123e0
    Tuple **members;                // 0x123e4: a set's members
    unsigned *sets;                 // 0x123e8: a definition's set
    unsigned *parents;              // 0x123ec: a set's parent
};
extern __declspec(thread) ThreadState tls_0;

// The last three tables, seen from offset 8 of the state, as some of the loops
// over them do.
struct DefinitionTables {
    char pad_8[0x12254 - 0x8];
    unsigned *made[TRACKED_REGS];
    unsigned *atStart[TRACKED_REGS];
    unsigned *atEnd[TRACKED_REGS];

    // Where a register's other tables are from its place in atStart.
    enum { MADE = -TRACKED_REGS, AT_END = TRACKED_REGS };
};
extern __declspec(thread) DefinitionTables tls_8;

extern const unsigned g_10005e18[];                 // the numbers of the tracked registers
extern const unsigned __int64 BIT_masks[];
extern const TupleType g_103fa2d4;

char *__fastcall getmem(unsigned, unsigned);
tagBV *__fastcall FbvCreate(tagMEMPOOL, unsigned long);
unsigned __fastcall CleanSsaBaseSet(unsigned);
Tuple *__fastcall CleanSsaSearchSetForIntConst(unsigned);

// Set up the state of the pass: the sets of equal definitions, the tables of
// the tracked registers and the vector that has their bits.
// @ 0x10126750 forced prio t394 first; reg t394 ebx; reg t388 esi
void __fastcall CleanSsaBegin(tagFUNC *)
{
    tls_0.nextSet = 1;
    tls_0.members = (Tuple **)getmem(MEMPOOL_SSA, (tls_0.definitions + 1) * 4);
    tls_0.operands = (Tuple **)getmem(MEMPOOL_SSA, (tls_0.definitions + 1) * 4);
    tls_0.sets = (unsigned *)getmem(MEMPOOL_SSA, (tls_0.definitions + 1) * 4);
    tls_0.parents = (unsigned *)getmem(MEMPOOL_SSA, (tls_0.definitions + 1) * 4);
    tls_0.trackedRegs = FbvCreate(MEMPOOL_SSA, 0x160);

    unsigned size = tls_0.blocks * 4;
    for (int i = 0; i < TRACKED_REGS; ++i) {
        DefinitionTables *tables = &tls_8;
        unsigned reg = g_10005e18[i];
        tables->made[i] = (unsigned *)getmem(MEMPOOL_SSA, size);
        tables->atStart[i] = (unsigned *)getmem(MEMPOOL_SSA, size);
        tables->atEnd[i] = (unsigned *)getmem(MEMPOOL_SSA, size);
        unsigned __int64 *words = tls_0.trackedRegs->words;
        words[reg >> 6] |= BIT_masks[reg & 63];
        tls_0.trackedIndex[reg] = i;
    }
}

// Propagate the definitions over the blocks until nothing changes: what
// reaches a block's start is what reaches the end of all its predecessors, or
// -1 when they disagree.
// @ 0x1016a200 forced 0,1,2,3,4,5,6,7,8,9,10,11,14,15,16,19,20,21,22,17,18,12,13; speed on; prio _edge$1 first; reg _reaching$1 ebx; reg _value$1 edx; reg _changed$1 eax; reg t622 edi; reg t614 ecx; prio t622 23
void __fastcall CleanSsaComputeGlobalInfo(tagFUNC *func)
{
    for (unsigned i = 0; i < TRACKED_REGS; ++i)
        for (unsigned n = 0; n < tls_0.blocks; ++n)
            tls_0.atEnd[i][n] = tls_0.made[i][n];

    int changed;
    do {
        changed = 0;
        for (tagBLOCK *block = *func->blocks; block; block = block->next) {
            unsigned number = block->number;
            for (unsigned i = 0; i < TRACKED_REGS; ++i) {
                unsigned **table = &tls_8.atStart[i];
                unsigned &reaching = (*table)[number];
                unsigned value = 0;
                for (BlockEdge *edge = block->preds; edge; edge = edge->next) {
                    unsigned other = table[DefinitionTables::AT_END][edge->block->number];
                    if (value != other) {
                        if (value == 0)
                            value = other;
                        else if (other != 0)
                            value = ~0u;
                    }
                }
                if (reaching != value) {
                    reaching = value;
                    changed = 1;
                    if (table[DefinitionTables::MADE][number] == 0)
                        table[DefinitionTables::AT_END][number] = value;
                }
            }
        }
    } while (changed);
}

// A definition's operand. Two ways to read the table: the original reads its address
// again for each operand, but keeps `value1` below for the second comparison, which it
// does only when the reads in between are not volatile.
static __forceinline Tuple *VolatileOperand(unsigned def)
{
    return tls_0.operands[def];
}

static __forceinline Tuple *Operand(unsigned def)
{
    Tuple **operands = const_cast<Tuple **&>(tls_0.operands);
    __assume(operands != 0);
    return operands[def];
}

// Whether two definitions are the same value in their low `width` bytes.
// @ 0x1013f570 forced 0,1,26,27,2,6,7,8,9,15,16,17,18,19,20,21,22,23,24,25,3,4,5,10,11,12,13,14; reg t435 edi; prio t435 first; reg t314 ecx; reg t315 eax; prio _const1$1 35; reg t316#1 ecx; prio t316 38; corder _set2$1 < _set1$1; prio t317 43
int __fastcall CleanSsaProveDef1Eq2(unsigned, unsigned width, unsigned def1, unsigned def2)
{
    unsigned set1 = tls_0.sets[def1];
    unsigned set2 = tls_0.sets[def2];
    if (!set1 || !set2)
        return 0;
    unsigned base1 = CleanSsaBaseSet(set1);
    if (base1 == CleanSsaBaseSet(set2) &&
        VolatileOperand(def1)->type.Size() >= width && VolatileOperand(def2)->type.Size() >= width)
        return 1;
    Tuple *const1 = CleanSsaSearchSetForIntConst(set1);
    Tuple *const2 = CleanSsaSearchSetForIntConst(set2);
    if (!const1 || !const2)
        return 0;
    __int64 value1 = const1->value;
    if (value1 == const2->value &&
        const1->type.Size() >= width && const2->type.Size() >= width &&
        Operand(def1)->type.Size() >= width && Operand(def2)->type.Size() >= width)
        return 1;
    if (value1 == const2->value && width == 8 &&
        VolatileOperand(def1)->type.Size() >= 4 && Operand(def2)->type.Size() >= 4 &&
        const1->type.Size() >= 4 && const2->type.Size() >= 4 &&
        Tuple::FixIval(const1->value, g_103fa2d4) == const1->value &&
        Tuple::FixIval(const2->value, g_103fa2d4) == const2->value)
        return 1;
    return 0;
}
