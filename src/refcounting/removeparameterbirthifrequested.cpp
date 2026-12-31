// Removes the call that births a parameter's reference when the reference instruction asks for it, and empties the instruction's inline list.
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    int line;
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    Tuple *inlineList;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static tagSYMBOL *GetCallFeSym(Tuple *);
    static void RemoveEx(Tuple *);
    static Tuple *MakeBlock();
    unsigned char get_isRefPtr();
    static Tuple *FindNext(Tuple *, unsigned char);
    static void Remove(Tuple *, int);
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;
    Tuple *end;
};
struct tagSYMLINK {
    int field_0;
    int field_4;
};
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;
    unsigned char kind;
    unsigned char field_9, field_a, field_b;
    tagSYMLINK *owner;
    int field_10;
    int lifetime;
    Tuple *def;
    char field_1c[0x15];
    unsigned char flags_31;
};
struct BottomUpInformation {
};
struct tagFUNCINFO {
    char field_0[0x50];
    BottomUpInformation bottomUp;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned char flags;
    char field_21[0x13];
    unsigned char storage;
    char field_35[6];
    unsigned bits;
    char field_3f[0x11];
    unsigned callconv : 7;
    unsigned field_50 : 25;
    char field_54[4];
    tagFUNCINFO *info;
};
#pragma pack(pop)
class RefCounting {
    static void RemoveParameterBirthIfRequested(Tuple *);
    static Tuple *FindReturnUserVar(Tuple *, Tuple **, bool);
};
class RefCountingOpt : public RefCounting {
};
// Whether the leaf's kind is one of the kinds in the mask.
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
#include "func.h"
#include "accessors.h"
CHECKED_READ(def)
struct RefState {
    Tuple *list;
    int field_4;
    unsigned flags;
};
void SduRemoveTree(Tuple *);
// @ 0x1008d020 forced 0,1,3,4,5,13,6,7,8,9,11,12,14,15,16,17,19,20,21,22,10,18/2; conv ?FindReturnUserVar@RefCounting@@CIPAVTuple@@PAV2@PAPAV2@_N@Z dead=2; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; reg t355 eax
void RefCounting::RemoveParameterBirthIfRequested(Tuple *instr)
{
    RefState **state = (RefState **)&instr->inlineList;
    Tuple *call = Tuple::FindNext((*state)->list, 0xe);
    Tuple *param = call->src->next->sym->def->src;
    if (In(param->kind, 6) && Read_def(param->sym))
        param = Read_def(param->sym)->src;
    tagSYMBOL *symbol = param->sym->symbol;
    if (symbol->flags & 4)
        return;
    Tuple *assign;
    Tuple *t;
    t = instr;
    do {
        if (!(t->flags & 1) || t->kind != 0xe)
            continue;
        tagSYMBOL *fe = Tuple::GetCallFeSym(t);
        if (!fe)
            continue;
        int storage = fe->storage;
        if (storage != 4 || fe->callconv != storage)
            continue;
        Tuple *var = FindReturnUserVar(t, &assign, false);
        if ((var->kind == 2 || var->kind == 1) && var->sym->owner->field_4 && symbol == var->sym->symbol)
            break;
    } while ((t = t->next) != 0);
    if (assign != t)
        Tuple::Remove(assign, 0);
    SduRemoveTree(t);
    (*state)->flags |= 0x10;
    Tuple *x = (*state)->list;
    Tuple *block;
    if (x->kind == 0x19) {
        block = x;
        x = x->next;
    } else
        block = Tuple::MakeBlock();
    while (x) {
        Tuple *next = x->next;
        Tuple::RemoveEx(x);
        x = next;
    }
    (*state)->list = block;
}
