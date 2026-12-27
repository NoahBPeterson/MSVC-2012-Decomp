// Replaces an argument that nobody reads by a dummy variable, and removes what computed it.
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    union {
        unsigned bits;
        struct { unsigned short size : 12; };
    };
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
    union { int line; unsigned short lineOffset; };
    union { tagSYM *sym; unsigned char size; };
    union {
        struct {
            union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
            union { int field_2c; tagSYM *indirect; };
        };
        unsigned __int64 value;
    };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static Tuple *FindDef(Tuple *, Tuple *, Tuple **);
    static Tuple *MakeSym(unsigned long, TupleType, tagSYM *);
    static Tuple *ReplaceSrc(Tuple *, Tuple *, Tuple *);
};
struct tagSYMLINK {
    int field_0;
    int field_4;
    int field_8;
    void *field_c;
    int field_10;
};
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    union { tagSYMLINK *owner; tagSYM *first; };
    tagSYM *next;
    int field_14;
    Tuple *def;
    int field_1c;
    int number;
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
    int field_38;
    Tuple *last;
};
// Whether the leaf's kind is one of the kinds in the mask.
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
struct tagSYMTAB;
enum tagMEMPOOL { POOL_0, POOL_1 };
struct tagFUNC { char field_0[0x18]; tagSYMTAB *symtab; };
struct ThreadState { char field_0[0xb918]; tagSYMBOL *placeholder; };
extern __declspec(thread) ThreadState tls_0;
#include "accessors.h"
CHECKED_READ(def)
tagSYMBOL *newnametabwithname(char *, tagSYMTAB *, unsigned, long, unsigned short, tagMEMPOOL, int, unsigned long, unsigned char, int);
tagSYM *SSGetBESym(tagSYMBOL *);
tagSYM *SymMakeUserVar(tagSYMBOL *);
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);
Tuple *SduRemoveNoEffect(Tuple *, int);
static __forceinline unsigned short SizeOf(const TupleType &type) { return *(const unsigned short *)&type.bits & 0xfff; }
// @ 0x1019a320 forced 0,5,10,6,7,9,11,13,1,2,3,12,8/4
void MscRemoveDeadArgument(tagFUNC *func, Tuple *, Tuple *arg)
{
    Tuple *def = arg->sym->def;
    Tuple *src = def->src;
    if (In(src->kind, 6) && src->sym->kind == 3 && !src->sym->def && (src->sym->field_b & 8))
        def = Tuple::FindDef(def, src, &arg);
    for (Tuple *leaf = def->src; leaf; leaf = leaf->next)
        if (In(leaf->kind, 6) && leaf->sym->def)
            SduRemoveNoEffect(Read_def(leaf->sym), 0);
    if (!tls_0.placeholder) {
        tls_0.placeholder = newnametabwithname("deadArgument", func->symtab, 7, 0, 1, POOL_0, 1, 0, 0, 1);
        SymMakeUserVar(tls_0.placeholder);
    }
    tagSYM *sym = SymMakeEquiv(SSGetBESym(tls_0.placeholder), def->type, SizeOf(def->type), 0);
    Tuple::ReplaceSrc(def, def->src, Tuple::MakeSym(0x4fc, def->type, sym));
}
