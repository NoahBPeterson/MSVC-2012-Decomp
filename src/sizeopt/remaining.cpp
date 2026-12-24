// build: ltcg
// Other sizeopt.obj routines.
struct tagPOGOVALUEPROBE;
struct tagPROBEINFO;
class Tuple;

struct casenode_st {
    casenode_st *next;
    int field_4;
    __int64 low;                            // +08: the first value of the case
    __int64 high;                           // +10: the last value of the case
};

struct tagSYM {
    int field_0;
    int field_4;
    int field_8;
    tagSYM *root;                           // +0c
    tagSYM *nextEquiv;                      // +10
    int field_14;
    Tuple *def;                             // +18
    char field_1c[8];
    long size;                              // +24
    long offset;                            // +28
};

struct SwitchInfo {
    int field_0;
    int field_4;
    unsigned id;
};

struct tagPOGOVALUEPROBE {
    int field_0;
    Tuple *assign;
};

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};

typedef void(__fastcall *Insertion)(Tuple *, Tuple *);

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    void *block;
    unsigned short line;
    unsigned short field_22;
    tagSYM *sym;
    SwitchInfo *info;
    int field_2c;
    Tuple *src;
    Tuple *dst;

    static void __fastcall InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeTmpVar(TupleType);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, Insertion, Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, Insertion, Tuple *);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeTmpCompare(unsigned long, TupleType, Tuple *, Tuple *, Insertion, Tuple *);
    static Tuple *MakeBranch(unsigned long, unsigned char, Tuple *, Tuple *, Tuple *, Insertion, Tuple *);
    static Tuple *FindPrevOpcode(Tuple *, unsigned long);
    static Tuple *ReplaceSrc(Tuple *, Tuple *, Tuple *);
    static Tuple *ChangeLeafType(Tuple *, TupleType);
};

struct SizeOptState {
    char field_0[0x1073c];
    int pogoMode;                           // 1: switch probes are being placed, 2: value counts are read
};
__declspec(thread) SizeOptState tls_0;

extern TupleType g_103f3380;                // the unsigned type of a switch on 64 bits
extern TupleType g_103f338c;                // the signed one

tagPOGOVALUEPROBE *PogoSwLookupSwitch(unsigned);
tagPROBEINFO *PogoSetSwitchBranchInfo(Tuple *);
void PogoAnnotateValueBranch(Tuple *, __int64, __int64);

// Its body stands in sym/setdef.cpp. It is here because the linked callers keep the tuple in edx over the call.
__declspec(noinline) void SymSetSyDef(tagSYM *sym, Tuple *def)
{
    for (tagSYM *s = sym->root; s; s = s->nextEquiv)
        if (s == sym || (s->offset < sym->size + sym->offset && sym->offset < s->size + s->offset))
            s->def = def;
}

static __forceinline void SetDef(tagSYM *sym, Tuple *def)
{
    if (sym->root->nextEquiv)
        SymSetSyDef(sym, def);
    else
        sym->def = def;
}

// A switch on a 64-bit value: the value is converted to 32 bits, and two branches to the default label catch the
// values below the first case and above the last. Returns whether the type is unsigned.
// @ 0x101e4990 open 91% regalloc: whole body; the original reads the symbol of the converted temporary again in each arm of its definition, keeps the insertion point in a stack slot and the thread block in ebx, and compares the probe mode twice in memory after the first branch
int __fastcall SzoInt64Switch(casenode_st *node, Tuple *instr, Tuple *label, __int64 belowCount, __int64 belowTotal,
                              __int64 aboveCount, __int64 aboveTotal)
{
    __int64 low = node->low;
    __int64 high;
    do {
        high = node->high;
        node = node->next;
    } while (node);
    int isUnsigned;
    TupleType type = (instr->dst->type.bits & 0x1f000) == 0x1000 ? (isUnsigned = 1, g_103f3380)
                                                                    : (isUnsigned = 0, g_103f338c);
    Tuple *value = Tuple::MakeTmpVar(instr->src->type);
    Tuple *convert = Tuple::MakeTmpUnary(0x514, type, value, Tuple::InsertBefore, instr);
    SetDef(convert->dst->sym, convert);
    Tuple *assign = Tuple::MakeUnary(0x510, value->type, value, instr->src, Tuple::InsertBefore, convert);
    if (tls_0.pogoMode == 1) {
        Tuple *sw = Tuple::FindPrevOpcode(instr, 0x58f);
        tagPOGOVALUEPROBE *probe = PogoSwLookupSwitch(sw->info->id);
        Tuple::ReplaceSrc(sw, sw->src, value);
        probe->assign = assign;
    }
    Tuple::ReplaceSrc(instr, instr->src, convert->dst);
    Tuple::ChangeLeafType(instr->dst, type);
    instr->type = type;
    Tuple *where = assign->next;
    if (isUnsigned) {
        Tuple *compare = Tuple::MakeTmpCompare(0x53d, value->type, value, Tuple::MakeIntConst(value->type, low),
                                               Tuple::InsertBefore, where);
        Tuple *branch = Tuple::MakeBranch(0x546, 3, label, compare->dst, compare, Tuple::InsertBefore, where);
        if (tls_0.pogoMode == 1)
            PogoSetSwitchBranchInfo(branch);
        else if (tls_0.pogoMode == 2)
            PogoAnnotateValueBranch(branch, belowCount, belowTotal);
    }
    Tuple *compare = Tuple::MakeTmpCompare(0x53d, value->type, value, Tuple::MakeIntConst(value->type, high),
                                           Tuple::InsertBefore, where);
    Tuple *branch = Tuple::MakeBranch(0x546, 4, label, compare->dst, compare, Tuple::InsertBefore, where);
    if (tls_0.pogoMode == 1)
        PogoSetSwitchBranchInfo(branch);
    else if (tls_0.pogoMode == 2)
        PogoAnnotateValueBranch(branch, aboveCount, aboveTotal);
    return isUnsigned;
}
