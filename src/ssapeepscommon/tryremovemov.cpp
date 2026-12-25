// build: ltcg
// Drops a move of a register to itself: the uses of its result take over the definition of its source.
struct tagSYM {
    char field_0[8];
    unsigned char kind;                          // 0x08
    char field_9[3];
    tagSYM *base;                                // 0x0c
    char field_10[0x10];
    unsigned number;                             // 0x20
    int field_24;
    unsigned offset;                             // 0x28
};

struct TupleType {
    unsigned bits;
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                                 // 0x04
    unsigned opcode;                             // 0x08
    unsigned char kind;                          // 0x0c
    char field_d[3];
    TupleType type;                              // 0x10
    unsigned ssaKind : 2;                        // 0x14
    unsigned ssa : 30;                           // the SSA definition number
    Tuple *def;                                  // 0x18
    unsigned flags;                              // 0x1c
    int field_20;
    int field_24;
    tagSYM *reg;                                 // 0x28
    int field_2c;
    Tuple *src;                                  // 0x30
    Tuple *dst;                                  // 0x34
};

struct SsaUse { Tuple **link; Tuple *instr; };
struct SsaDefUses { unsigned count, capacity; SsaUse *list; };

struct MdState {
    char field_0[0x7c];
    tagSYM *reservedReg;                         // 0x7c
    char field_80[0xe8 - 0x80];
    unsigned flags;                              // 0xe8
};

// The state of the compiling thread: what this function reads of it.
struct ThreadState {
    char field_0[0xdccc];
    MdState *md;                                 // 0xdccc
    char field_dcd0[0x1073c - 0xdcd0];
    int field_1073c;                             // 0x1073c
    char field_10740[0x114cc - 0x10740];
    SsaDefUses *uses;                            // 0x114cc: the uses of each SSA definition
};
__declspec(thread) ThreadState tls_0;

extern const unsigned long RegAttrib[];

int __fastcall PpSsaCanRewrite(Tuple *, Tuple *, Tuple *);
int __fastcall MscIsTupCopy(Tuple *, int);
Tuple *__fastcall PpSsaFindDef(Tuple *, Tuple **);
void __fastcall SsaRemoveAllUses(Tuple *);
void __fastcall SsaAddAllUses(Tuple *);
void __fastcall PpSsaTupRemove(Tuple *);

static __forceinline ThreadState *State()
{
    ThreadState *state = &tls_0;
    return state;
}

static __forceinline unsigned char Kind(Tuple *t) { return t->kind; }

// Accessors that end in a reference: the original loads the field again at each use.
static __forceinline tagSYM *Reg(Tuple *t)
{
    tagSYM *const &reg = t->reg;
    return reg;
}

static __forceinline Tuple *Next(Tuple *t)
{
    Tuple *const &next = t->next;
    return next;
}

// This one ends in an assertion: with a plain read the registers of the whole function come out differently.
static __forceinline Tuple *Def(Tuple *t)
{
    Tuple *def = t->def;
    __assume(t != 0);
    return def;
}

// Whether bit n is in the set. Two returns keep the mask as a value.
static __forceinline int MaskOf(unsigned n, int set)
{
    int mask = (1 << n) & set;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline bool IsPhysReg(Tuple *t)
{
    tagSYM *reg;
    return Kind(t) == 1 && (reg = Reg(t)) != 0 && reg->kind == 1;
}

// Whether the SSA form knows the definition of an operand.
static __forceinline bool HasDefinition(Tuple *t)
{
    if (!MaskOf(Kind(t), 6) && !MaskOf(Kind(t), 0x60))
        return false;
    if (IsPhysReg(t) && (RegAttrib[t->reg->number] & 4))
        return false;
    if (!Def(t))
        return false;
    return true;
}

// @ 0x10077f70 forced 0,1,2,3,4,39,40,5,6,7,9,11,12,13,15,16,17,18,20,21,22,23,24,25,27,28,29,30,31,32,33,34,35,36,37,38,14,8/10,19,26; frame align pad; reg _t$1#2 edx; reg t760 ecx; reg t762 ecx; swap 159; swap 165; conv ?MscIsTupCopy@@YIHPAVTuple@@H@Z dead=1
int __fastcall PpSsaTryRemoveMOV(Tuple *t, Tuple **out)
{
    if (State()->field_1073c == 1)
        return 0;
    Tuple *dst = t->dst;
    if (!IsPhysReg(dst))
        return 0;
    Tuple *src = t->src;
    if (!IsPhysReg(src))
        return 0;

    unsigned from = Reg(src)->base->number;
    unsigned to = Reg(dst)->base->number;
    unsigned i = 0;
    // An instruction that writes a second register stays.
    if (dst->next && Kind(Next(dst)) == 1)
        return 0;
    if ((State()->md->flags & 0x4000000) && Reg(dst) == State()->md->reservedReg)
        return 0;

    if (from != to) {
        if (!PpSsaCanRewrite(t, src, dst))
            return 0;
        *out = t;
        return 1;
    }
    // The same register: the move goes if it keeps the whole value, at the same place in the register.
    if (!MscIsTupCopy(t, 1))
        return 0;
    if (((unsigned short)src->type.bits ^ (unsigned short)dst->type.bits) & 0xfff)
        return 0;
    if (Reg(dst)->offset != Reg(src)->offset)
        return 0;
    if (!HasDefinition(src) || !HasDefinition(dst))
        return 0;
    Tuple *def;
    if (!PpSsaFindDef(src, &def))
        return 0;

    unsigned id = dst->ssa;
    while (i < State()->uses[id].count) {
        SsaUse *list = State()->uses[id].list;
        Tuple *use = list[i].instr;
        Tuple **link = list[i].link;
        SsaRemoveAllUses(use);
        (*link)->def = def;
        SsaAddAllUses(use);
        // Taking the uses away may have moved another use to this place.
        if (State()->uses[id].list[i].link == link)
            ++i;
    }
    *out = t->next;
    PpSsaTupRemove(t);
    return 1;
}
