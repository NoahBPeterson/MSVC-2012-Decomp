// Rewrites the instructions of a candidate after colouring. Each region of the candidate either has a register, or its
// definitions go back to memory, or it was only there for a value nobody reads.
// build: ltcg

enum { KIND_REG = 1, KIND_BLOCK = 0x19 };
enum { TUPLE_IS_INSTR = 1 };
enum tagMEMPOOL { DefaultPool = 0 };

class TupleType {
public:
    unsigned bits;
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    static bool EquivType(const TupleType &, const TupleType &);
};
struct tagSYM;
class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind, flags;
    char field_e[2];
    TupleType type;
    char field_14[0xc];
    unsigned short line, field_22;
    tagSYM *sym, *reg;
    int field_2c;
    Tuple *src, *dst;
    int offset;

    static Tuple *ChangeToSym(Tuple *);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *ReplaceDstMemOpt(Tuple *, Tuple *, Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
};

typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];

// Sparse words start immediately after the 32-bit bit position.
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
#pragma pack(pop)
struct tagBV {
    tagSBV *head;
    unsigned bitCount;
};

struct tagBLOCK;
struct tagFUNC {
    char field_0[0x48];
    unsigned lineBase;
};
struct tagSYM {
    TupleType type;
    char field_4[5];
    unsigned char flags;
    char field_a[2];
    tagSYM *base; // the symbol whose storage this one shares
    tagSYM *next;
    char field_14[0xc];
    unsigned index;
    int size;
    int offset;
    char field_2c[0x64 - 0x2c];
};

struct tagNCOLLOAD {
    tagNCOLLOAD *next;
    Tuple *insertAt;
    Tuple *definition; // the definition is repeated here instead of a load
    tagBLOCK *from, *to;
    unsigned position;
    int field_18;
    unsigned flags;
};
struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;
    unsigned position;
};
struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next, *prev;
    unsigned start, end;
};
struct tagNCOLREGION {
    tagNCOLREGION *next;
    char field_4[0xc];
    tagNCOLTUPRGN *ranges;
    tagNCOLTUPNUMLIST *defs, *uses;
    tagSYM *reg;
    tagNCOLLOAD *loads;
    char field_24[0x14];
    unsigned flags;
};
struct tagNCOLLIFETIME {
    int field_0;
    tagSYM *sym;
    tagNCOLREGION *regions;
    char field_c[0xc];
    tagNCOLTUPNUMLIST *uses;
    int field_1c;
    tagBV *stores; // the definitions that need a store
    char field_24[0xc];
    Tuple *memory; // the operand the value was loaded from, if it was only a load
};

struct CompilerState {
    char pad_8[0xdca8];
    unsigned absoluteLine; // 0xdcb0
    char pad_dcb4[8];
    unsigned line;         // 0xdcbc
    char pad_dcc0[0xf654 - 0xdcc0];
    Tuple **tuples;        // 0xf654
    char pad_f658[0x113f4 - 0xf658];
    tagSYM *registers;     // 0x113f4
};
struct ThreadBlock {
    int field_0[2];
    CompilerState state;
};
__declspec(thread) ThreadBlock tls_0;
extern const unsigned g_103ea52c;
extern const TupleType g_103e7368, g_103e736c, g_103e7370;

Tuple *NColAttemptToSinkStore(Tuple *, unsigned, tagNCOLREGION *, tagNCOLLIFETIME *, Tuple *);
Tuple *NColGetArcInsertPoint(tagNCOLLOAD *, tagFUNC *, tagBLOCK **, tagSYM *);
Tuple *NColFindAppearOnList(Tuple *, tagSYM *);
int NColDefIsAlreadyStored(Tuple *, tagNCOLLIFETIME *, tagNCOLREGION *, unsigned);
int NColHasRecalc(unsigned);
void NColCleanupLoad(tagNCOLLOAD *);
void NColMdInsertCandLoad(Tuple *, tagSYM *, tagSYM *);
void NColMdInsertCandStore(Tuple *, tagSYM *, tagSYM *);
void NColMdInsertMemOprLoad(Tuple *, Tuple *, tagSYM *, tagSYM *);
void NColMdInsertMemOprStore(Tuple *, Tuple *, tagSYM *, tagSYM *);
void NColRemoveDummyComponentUses(Tuple *, Tuple *, unsigned);
void NColRewriteComponentUses(Tuple *, unsigned);
void NColTupRemove(Tuple *, unsigned, int);
tagSYM *RegGetSubReg(tagSYM *, int, int);
tagSYM *NColMdGetSubreg(Tuple *, tagSYM *, tagSYM *);
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);
unsigned char SbvTestBit(tagBV *, unsigned long);

// The size, read in place: with a profile the member functions of the class would be called.
#define SIZE(type) ((unsigned short)(type).bits & 0xfff)

// Tests that stand in several places. They are macros because the profile has numbers of its own for each place.
// The operand on the list that is a use of the candidate and has no register yet.
#define FIND_APPEAR(leaf, list)                                                                                        \
    for (leaf = list; leaf; leaf = leaf->next)                                                                         \
        if (leaf->kind == KIND_REG && !leaf->reg && leaf->sym->base == sym)                                            \
            break;
#define IS_STORE(t)                                                                                                    \
    (((t)->flags & TUPLE_IS_INSTR) && MscIsTupCopy(t, 0) && (t)->src->kind == KIND_REG &&                              \
     ((t)->dst->kind == 6 || (t)->dst->kind == 2))
#define SET_LINE(t)                                                                                                    \
    tls_0.state.line = (t)->line;                                                                                      \
    if ((t)->line)                                                                                                     \
        tls_0.state.absoluteLine = (t)->line + func->lineBase;

// A vector of at most 16 bytes.
#define BASE_TYPE(type) (((type).bits >> 12) & 0x1f)
#define IS_VECTOR_TYPE(type)                                                                                           \
    (TupleType::EquivType(type, g_103e7370) || TupleType::EquivType(type, g_103e736c) ||                               \
     TupleType::EquivType(type, g_103e7368) || (BASE_TYPE(type) == 12 && SIZE(type) <= 16) ||                          \
     (BASE_TYPE(type) == 13 && SIZE(type) <= 16) || (BASE_TYPE(type) == 14 && SIZE(type) <= 16))

// Two callees with bodies: the link sees that the first ignores its second argument and the other its first.
__declspec(noinline) int MscIsTupCopy(Tuple *t, int)
{
    switch (t->opcode) {
    case 0x13b: case 0x13c: case 0x13d: case 0x142: case 0x143:
    case 0x15e: case 0x15f: case 0x326: case 0x327: case 0x32a:
    case 0x32b: case 0x344: case 0x345:
        return 1;
    case 0x151: case 0x33c:
        if (!IS_VECTOR_TYPE(t->src->type) || !IS_VECTOR_TYPE(t->dst->type))
            return 0;
        // fall through
    case 0x154: case 0x159: case 0x33e: case 0x342:
        return SIZE(t->type) < 16;
    default:
        return 0;
    }
}

__declspec(noinline) void NColRewriteAppearOnList(Tuple *, Tuple *list, tagSYM *sym, tagSYM *reg)
{
    Tuple *leaf = NColFindAppearOnList(list, sym);
    if (leaf)
        leaf->reg = NColMdGetSubreg(leaf, sym, reg);
}

static __forceinline CompilerState &State()
{
    CompilerState *state = &tls_0.state;
    __assume(state != 0);
    return *state;
}

// SbvGetNode (0x100d3950), inlined: the node that holds the bit, or 0.
static __forceinline tagSBV *GetNode(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    for (tagSBV *node = bv->head; node; node = node->next)
        if (node->firstBit >= first) {
            if (node->firstBit != first)
                return 0;
            return node;
        }
    return 0;
}

static __forceinline unsigned char TestBit(tagBV *bv, unsigned long bit)
{
    tagSBV *node = GetNode(bv, bit);
    if (!node)
        return 0;
    return (node->bits & BIT_masks[bit & 63]) != 0;
}

// Tuple kinds 17 and 19, which a load does not go behind.
static __forceinline int IsSkipKind(Tuple *t)
{
    int mask = (1 << t->kind) & 0xa0000;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x10066600 open 95% regalloc: a constant 1 is held in a register in the loop over the definitions where the original compares with the number, and other registers follow from that; not settled by a guessed profile (2,500 tried for size) or by spilling the constants
void NColRewriteCandidate(tagNCOLLIFETIME *life, tagFUNC *func)
{
    tagSYM *sym = life->sym;
    tagBV *stores = life->stores;
    for (tagNCOLREGION *region = life->regions; region; region = region->next) {
        if (region->flags & 8) {
            if (!region->uses && !region->defs->next) {
                unsigned position = region->defs->position;
                if (!SbvTestBit(stores, position) && !NColHasRecalc(position))
                    NColTupRemove(tls_0.state.tuples[position], position, 1);
            }
            continue;
        }

        if (region->flags & 1) {
            // No register: the definitions write to memory, or go away when nobody reads the value.
            for (tagNCOLTUPNUMLIST *def = region->defs; def; def = def->next) {
                unsigned position = def->position;
                Tuple *instr = State().tuples[position];
                if (!life->uses || !SbvTestBit(stores, position)) {
                    NColTupRemove(instr, position, 0);
                    continue;
                }
                Tuple *leaf = NColFindAppearOnList(instr->dst, sym);
                Tuple *memory = life->memory;
                if (!memory) {
                    Tuple::ChangeToSym(leaf);
                    continue;
                }
                tagSYM *part = leaf->sym;
                Tuple *copy = Tuple::ReplaceDstMemOpt(instr, leaf, Tuple::Copy(memory, DefaultPool));
                if (part != sym) {
                    copy->type = part->type;
                    // The original has this kind, and the one in the loop over the uses, in a register for one compare.
                    // A second use in a true hint gives that.
                    unsigned char kind = memory->kind;
                    __assume(kind == 2 || kind == 6);
                    if (kind == 2)
                        copy->sym = SymMakeEquiv(memory->sym, part->type, part->size, part->offset);
                    else
                        copy->offset += part->offset;
                }
            }
            continue;
        }

        if (!region->uses && !region->defs)
            continue;
        tagSYM *reg = region->reg;
        tls_0.state.registers[reg->base->index].flags |= 0x10;
        tls_0.state.registers[reg->index].flags |= 0x10;

        for (tagNCOLTUPNUMLIST *def = region->defs; def; def = def->next) {
            unsigned position = def->position;
            Tuple *instr = tls_0.state.tuples[position];
            Tuple *leaf;
            FIND_APPEAR(leaf, instr->dst)
            if (leaf) {
                leaf->reg = SIZE(reg->type) == 1 ? reg
                                                 : RegGetSubReg(reg, SIZE(leaf->type) * 8, leaf->sym->offset * 8);
            }

            if (TestBit(stores, position) && !NColDefIsAlreadyStored(instr, life, region, position)) {
                SET_LINE(instr)
                Tuple *where = NColAttemptToSinkStore(instr, position, region, life, 0);
                if (life->memory)
                    NColMdInsertMemOprStore(where, life->memory, sym, reg);
                else
                    NColMdInsertCandStore(where, sym, reg);
                continue;
            }

            // A definition that nobody reads: the register is live at this one instruction only.
            tagNCOLTUPRGN *range = region->ranges;
            if ((!region->uses || (range->start == position && range->end == position &&
                                   (!range->next || range->next->start > position + 1))) &&
                (!stores->head || (def == region->defs && !def->next)) && !NColHasRecalc(position) &&
                !instr->dst->next) {
                NColTupRemove(instr, position, 1);
                if (!region->uses) {
                    for (tagNCOLLOAD *load = region->loads; load; load = load->next)
                        NColCleanupLoad(load);
                    region->loads = 0;
                }
                continue;
            }

            Tuple *store = instr;
            do
                store = store->next;
            while (store->opcode == 0x577);
            if (IS_STORE(store) && store->src->kind == KIND_REG && store->src->sym == sym && store->dst->kind == 2)
                NColAttemptToSinkStore(instr, position, region, life, store);
        }

        for (tagNCOLTUPNUMLIST *use = region->uses; use; use = use->next) {
            Tuple *instr = tls_0.state.tuples[use->position];
            if (instr->flags & TUPLE_IS_INSTR) {
                Tuple *leaf;
                for (leaf = instr->src; leaf; leaf = leaf->next) {
                    unsigned char kind = leaf->kind;
                    __assume(kind < 32);
                    if (kind == KIND_REG && !leaf->reg && leaf->sym->base == sym)
                        break;
                }
                if (leaf) {
                    tagSYM *part = reg;
                    if (SIZE(reg->type) != 1) {
                        // RegGetSubReg (0x10066c50), inlined here and called in the loop above.
                        int size = SIZE(leaf->type) * 8;
                        tagSYM *wanted = leaf->sym;
                        tagSYM *whole = reg;
                        if ((whole->type.bits == g_103ea52c ||
                             ((whole->type.bits & 0x1f000) == 0xd000 && SIZE(whole->type) <= 16)) &&
                            size <= 32)
                            whole = &tls_0.state.registers[whole->index + 16];
                        for (part = whole->base; size != part->size || wanted->offset * 8 != part->offset ||
                                                 ((part->type.bits ^ whole->type.bits) & 0x1f000);
                             part = part->next)
                            ;
                    }
                    leaf->reg = part;
                }
            }
        }

        for (tagNCOLLOAD *load = region->loads; load; load = load->next) {
            Tuple *where;
            if (load->flags & 1) {
                tagBLOCK *block;
                where = NColGetArcInsertPoint(load, func, &block, reg);
            } else if (load->flags & 8) {
                where = tls_0.state.tuples[load->position]->next;
                while (!(where->flags & TUPLE_IS_INSTR) && where->kind != KIND_BLOCK)
                    where = where->next;
            } else if (load->flags & 2) {
                where = tls_0.state.tuples[load->position - 1]->next;
                while ((where->flags & TUPLE_IS_INSTR) && !IsSkipKind(where))
                    where = where->next;
            } else {
                where = tls_0.state.tuples[load->position];
            }
            if (load->insertAt)
                where = load->insertAt;

            if (load->flags & 4) {
                Tuple *def = load->definition;
                NColRewriteAppearOnList(def, def->dst, sym, reg);
                def->line = where->line;
                Tuple::InsertBefore(where, def);
                if (!(load->flags & 0xb))
                    NColRemoveDummyComponentUses(tls_0.state.tuples[load->position], def, 0);
                NColRewriteComponentUses(def, load->position);
            } else {
                SET_LINE(where)
                if (life->memory)
                    NColMdInsertMemOprLoad(where, life->memory, sym, reg);
                else
                    NColMdInsertCandLoad(where, sym, reg);
            }
        }
        region->flags |= 4;
    }
}
