// build: ltcg /GS
// Looks for stores after `t` that together write one vector, and rewrites the whole chain of each into packed
// instructions.

enum { KIND_REG = 1 };
enum { TUPLE_IS_INSTR = 1 };

struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;             // 0x08
    char field_9[3];
    tagSYM *base;                   // 0x0c
    char field_10[0x10];
    unsigned number;                // 0x20
};
class Tuple;
class TupleType {
public:
    unsigned bits;                  // bits 12..16: the base type
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return bits >> 12 & 0x1f; }
    unsigned short Size() const { return (unsigned short)bits & 0xfff; }
    static bool EquivType(const TupleType &a, const TupleType &b);
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    unsigned long opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char field_f;
    TupleType type;                 // 0x10
    unsigned defFlags : 2;          // 0x14
    unsigned defNo : 30;
    union { Tuple *def; Tuple *prev; };     // 0x18
    int field_1c;
    unsigned short line;            // 0x20
    short field_22;
    tagSYM *sym;                    // 0x24
    tagSYM *reg;                    // 0x28
    union { tagSYM *indirect; int field_2c; };      // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34

    void set_ssa_DefNo(unsigned number);
    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *MakeInstr(unsigned long opcode, TupleType type, void (*insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakePhysReg(unsigned long reg, TupleType type);
    static Tuple *AppendSrc(Tuple *t, Tuple *leaf);
    static Tuple *AppendDst(Tuple *t, Tuple *leaf);
};
// A table of store chains: rows of stores to combine, one column per element.
struct Chaintbl {
    int rows;                       // 0
    int cols;                       // 4
    Tuple *chain[4][10];            // 0x08
    TupleType type;                 // 0xa8: the type of the combined value
    int total;                      // 0xac: its size in bytes
    int elemSize;                   // 0xb0
    int row;                        // 0xb4: the row with the lowest address
    int highRow;                    // 0xb8: the row with the highest address
    Tuple *first[10];               // 0xbc: per column, the instruction that comes first in the code
    Tuple *last[10];                // 0xe4: and the one that comes last
    Tuple *packed[10];              // 0x10c: the combined memory operand of each column
    Tuple *result;                  // 0x134: the combined leaf of the last column
    int field_138;
};
struct SsaDefUses {
    int count;
    int capacity;
    void *list;
};
struct tagMOD {
    char field_0[0x364];
    unsigned char field_364;
    char field_365[0x398 - 0x365];
    unsigned field_398;
};
struct ThreadState {
    char field_1f0[0x850 - 0x1f0];
    tagMOD *module;                 // 0x850
    char field_854[0x114cc - 0x854];
    SsaDefUses *uses;               // 0x114cc
};
extern __declspec(thread) ThreadState tls_1f0;
extern const __int64 Opcode_dope[];
extern const char Opcode_oprnum[];
extern const TupleType g_103e7370;
extern const TupleType g_103e736c;
extern const TupleType g_103e7368;
extern const TupleType g_103fa2e8;

int PpSsaIsCandidateStore(Tuple *);
int PpSsaInitChaintbl(Chaintbl &, Tuple *);
int PpSsaFindChainFromStore(Chaintbl &, Tuple *, int);
int PpSsaAreMemsCompatible(Tuple *, Tuple *, long);
Tuple *PpSsaDefInRange(Tuple *, Tuple *, Tuple *);
Tuple *PpSsaUseInRange(Tuple *, Tuple *, Tuple *);
int PpSsaInterferenceCheckChainTable(Chaintbl &);
int PpSsaCanCreatePackedConstLeafChainTable(Chaintbl &);
int PpSsaCanCreatePackedMemLeavesChainTable(Chaintbl &);
int PpSsaCanCreatePackedRegLeafChainTable(Chaintbl &);
int PpSsaStoreForwardingCheckChainTable(Chaintbl &);
unsigned long PpSsaGetPackedOpcode(Tuple *, int);
Tuple *PpSsaBroadcast(Tuple *, Chaintbl &);
void PpSsaTupRemove(Tuple *);
int PpSsaCanSwapSrc2WithSrc1Def(Tuple *, int);
int MscIsMisAligned(Tuple *, int);
tagSYM *RegGetSubReg(tagSYM *, int size, int offset);
void SsaAddAllUses(Tuple *);
unsigned SsaAddForwardEdge();

// Its caller relies on ecx, which this leaves alone.
__declspec(noinline) void Tuple::set_ssa_DefNo(unsigned number)
{
    defNo = number;
}

static __forceinline int KindIn(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (!found)
        return 0;
    return found;
}

static __forceinline bool IsPhysReg(Tuple *t)
{
    return t->kind == KIND_REG && t->reg && t->reg->kind == 1;
}

// Whether a value of this type lives in an xmm register.
static __forceinline bool IsXmmType(const TupleType &type)
{
    unsigned base = type.BaseType();
    return base == 5 || TupleType::EquivType(type, g_103e7370) || TupleType::EquivType(type, g_103e736c) ||
           TupleType::EquivType(type, g_103e7368) || (base == 0xc && type.Size() <= 16) ||
           (base == 0xd && type.Size() <= 16) || (base == 0xe && type.Size() <= 16);
}

static __forceinline unsigned LineOf(Tuple *t)
{
    unsigned line = t->line;
    __assume(t != 0);
    return line;
}

// The asserts keep the flag in a register of its own (docs/codegen.md, "Thread-local state").
static __forceinline bool ModuleFlagIsClear()
{
    ThreadState *state = &tls_1f0;
    __assume(state != 0);
    unsigned char flag = state->module->field_364;
    __assume(state->module != 0);
    return !flag;
}

static __forceinline bool IsBinary(Tuple *t)
{
    return (Opcode_dope[t->opcode] & 0x800) && Opcode_oprnum[t->opcode] == 2;
}

static __forceinline void SetSsaDef(Tuple *leaf, int flags, Tuple *def)
{
    leaf->defFlags = flags;
    leaf->def = def;
}

// @ 0x1007e0e0 forced 0,1,90,2,3,4,25,5,6,7,8,24,9,10,11,12,13,14,15,16,22,26,31,32,33,34,35,36,38,39,40,41,42,43,44,45,46,47,48,51,52,54,56,65,66,73,77,78,79,80,83,84,85,86,87,88,89,23,17,18,19,20,21,37,57,58,59,60,61,63,64,74,75,76,62/27,28,29,30,49,50,53,55,67,68,69,70,71,72,81,82; reg s733 ecx; prio t1095 last; reg _src2$1 ecx
int PpSsaBlockSIMD(Tuple *t, Tuple **out)
{
    Chaintbl table;
    int seen = 0;
    if (!PpSsaIsCandidateStore(t))
        return 0;
    if (!PpSsaInitChaintbl(table, t))
        return 0;
    int index = 0;
    if (!PpSsaFindChainFromStore(table, t, index++))
        return 0;
    for (Tuple *p = t->next; p; p = p->next) {
        if (!(p->flags & TUPLE_IS_INSTR))
            continue;
        if (p->field_2c != t->field_2c)
            break;
        if (seen++ > 0x32)
            break;
        if (t->opcode != p->opcode)
            continue;
        if (((unsigned short)t->type.bits ^ (unsigned short)p->type.bits) & 0xfff)
            continue;
        if (!PpSsaIsCandidateStore(p))
            continue;
        if (!PpSsaAreMemsCompatible(t->dst, p->dst, table.total))
            continue;
        if (!PpSsaFindChainFromStore(table, p, index++))
            return 0;
        if (table.cols == 1) {
            Tuple *dst = p->dst;
            if (PpSsaDefInRange(t, p->prev, dst))
                return 0;
            if (PpSsaUseInRange(t, p->prev, dst))
                return 0;
        } else {
            for (int i = 0; i < table.rows; i++) {
                Tuple *store = table.chain[i][0];
                Tuple *dst = store->dst;
                if (PpSsaDefInRange(store->next, p, dst))
                    return 0;
                if (PpSsaUseInRange(store->next, p, dst))
                    return 0;
            }
        }
        if (table.elemSize * table.rows == table.total)
            break;
    }
    if (tls_1f0.module->field_398 & 0x40 && table.cols >= 3) {
        if (TupleType::EquivType(table.type, g_103fa2e8))
            return 0;
        if (table.type.BaseType() == 0xd && table.type.Size() <= 16)
            return 0;
    }
    if (table.elemSize * table.rows != table.total)
        return 0;
    if (!PpSsaInterferenceCheckChainTable(table))
        return 0;
    if (KindIn(t->type.BaseType(), 0x1e)) {
        if (!PpSsaCanCreatePackedConstLeafChainTable(table))
            return 0;
    } else {
        if (!PpSsaCanCreatePackedRegLeafChainTable(table))
            return 0;
    }
    if (!PpSsaCanCreatePackedMemLeavesChainTable(table))
        return 0;
    if (!PpSsaStoreForwardingCheckChainTable(table))
        return 0;

    Tuple *def = 0;
    Tuple *head = 0;
    for (int col = table.cols - 1; col >= 0; col--) {
        Tuple *old = table.chain[table.row][col];
        unsigned long opcode = PpSsaGetPackedOpcode(old, table.total);
        Tuple *where = col == 0 && table.cols > 1 ? table.last[0] : table.first[col];
        Tuple *made = Tuple::MakeInstr(opcode, table.type, Tuple::InsertBefore, where);
        made->line = LineOf(old);
        made->field_2c = old->field_2c;

        Tuple *src = old->src;
        Tuple *leaf;
        if (IsXmmType(src->type)) {
            if (IsPhysReg(src)) {
                if (tls_1f0.uses[src->def->defNo].count == 1) {
                    leaf = Tuple::MakePhysReg(RegGetSubReg(table.result->reg->base, table.total * 8, 0)->number, table.type);
                } else {
                    def = PpSsaBroadcast(src, table);
                    leaf = Tuple::MakePhysReg(RegGetSubReg(src->reg->base, table.total * 8, 0)->number, table.type);
                }
                leaf->set_ssa_DefNo(0);
                SetSsaDef(leaf, 0, def);
            } else {
                leaf = table.packed[col];
            }
        } else {
            leaf = table.result;
        }
        Tuple::AppendSrc(made, leaf);

        if (!IsBinary(old)) {
            Tuple *src2 = old->src->next;
            Tuple *leaf2;
            if (IsPhysReg(src2)) {
                def = PpSsaBroadcast(src2, table);
                leaf2 = Tuple::MakePhysReg(RegGetSubReg(src2->reg->base, table.total * 8, 0)->number, table.type);
                leaf2->set_ssa_DefNo(0);
                SetSsaDef(leaf2, 0, def);
            } else {
                leaf2 = table.packed[col];
            }
            Tuple::AppendSrc(made, leaf2);
        }

        if (IsPhysReg(old->dst)) {
            Tuple *dst = Tuple::MakePhysReg(RegGetSubReg(table.result->reg->base, table.total * 8, 0)->number, table.type);
            dst->set_ssa_DefNo(SsaAddForwardEdge());
            SetSsaDef(dst, 2, made);
            Tuple::AppendDst(made, dst);
            def = made->dst;
        } else {
            Tuple::AppendDst(made, table.packed[col]);
        }
        SsaAddAllUses(made);
        if (ModuleFlagIsClear() && !IsBinary(made) && MscIsMisAligned(table.packed[col], table.total))
            PpSsaCanSwapSrc2WithSrc1Def(made, 1);
        if (!head)
            head = made;
    }
    for (int i = 0; i < table.rows; i++)
        PpSsaTupRemove(table.chain[i][0]);
    *out = head;
    return 1;
}
