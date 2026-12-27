// Enters the memory references of an instruction in the hash table again.
// Whether the leaf's kind is one of the kinds in the mask.
#include "context.h"
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
struct tagSYM;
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
    union { tagBLOCK *block; unsigned leafFlags; };
    unsigned short line;
    unsigned short field_22;
    union { tagSYM *sym; struct { unsigned char size; unsigned char state; }; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; union { tagSYM *indirect; int offset; }; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static void Free(Tuple *);
    static Tuple *MakeIntConst(TupleType, __int64);
};
struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[3];
    tagSYM *owner;
    tagSYM *next;
    char field_14[4];
    Tuple *def;
    Tuple *use;
    unsigned number;
    int size;
    int offset;
    char field_2c[0x10];
    struct KILL *kills;
    char field_40[8];
    int field_48;
};

struct KILL { KILL *next; int field_4; tagSYM *sym; };
class IndirMap { public: void AddIndir(Tuple *); };
extern TupleType g_103e7930;
tagSYM *HshEnter(unsigned long, TupleType, Tuple *, Tuple *);
void HshInsertKill(tagSYM *, tagSYM *);
void HshAddToKillList(tagSYM *, tagSYM *);
static __forceinline tagSYM *EnterReference(Tuple *leaf)
{
    TupleType type = leaf->type;
    Tuple *offset = Tuple::MakeIntConst(g_103e7930, (unsigned)leaf->field_28);
    tagSYM *sym = HshEnter(0x4fe, type, leaf->src, offset);
    if (!(offset->leafFlags & 0x40))
        Tuple::Free(offset);
    return sym;
}
static __forceinline void AddToKillList(tagSYM *base, tagSYM *sym)
{
    for (KILL *kill = base->kills; kill; kill = kill->next)
        if (kill->sym == sym)
            return;
    HshInsertKill(base, sym);
}
static __forceinline CContext *State()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state;
}
// @ 0x100cf160 forced 0,1,2,12,13,14,15,20,21,22,3,5,6,9,7,8,10,11,4,16,18,19,17; frame align pad
void GoptRehashMemRefs(Tuple *t)
{
    for (Tuple *leaf = t->src; leaf; leaf = leaf->next)
        if (In(leaf->kind, 0x60)) {
            tagSYM *sym = EnterReference(leaf);
            if (leaf->sym != sym) {
                leaf->sym = sym;
                AddToKillList(leaf->src->sym, sym);
                State()->tls_eac4->AddIndir(leaf);
            }
        }
    for (Tuple *leaf = t->dst; leaf; leaf = leaf->next)
        if (In(leaf->kind, 0x60)) {
            tagSYM *sym = EnterReference(leaf);
            if (leaf->sym != sym) {
                leaf->sym = sym;
                HshAddToKillList(leaf->src->sym, sym);
                tlsContext.tls_eac4->AddIndir(leaf);
            }
        }
}
