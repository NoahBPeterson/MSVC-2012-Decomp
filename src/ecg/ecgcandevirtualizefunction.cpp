// Finds whether a virtual call site can call only one function, or one of two.
struct tagMOD;
namespace TypeSystem { struct Vftable; }
struct tagSYMBOL;
struct tagCALLGRAPHNODE;
class Tuple;
struct tagRICHTYPE;
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    unsigned __int64 bits;
    tagSBV *next;
};
#pragma pack(pop)
struct tagBV {
    union { tagSBV *head; tagBV *nextFree; };
    signed char pool;
};
struct tagSBVNEXTPOS { unsigned state[3]; };
struct TypeModifier {
    unsigned flags;
    TypeModifier *next;
};
struct TypeList {
    tagRICHTYPE *type;
    TypeList *next;
};
struct tagRICHTYPE {
    unsigned long id;
    unsigned kind : 8;
    char field_8[8];
    union { tagRICHTYPE *pointee; TypeModifier *modifiers; TypeList *bases; };
    tagRICHTYPE *base;
    char field_18[8];
    TypeSystem::Vftable *vftables;
    unsigned derivedSize;
    tagBV *related;
    tagBV *closure;
};
struct TemporaryCallee {
    TemporaryCallee *next;
    tagCALLGRAPHNODE *node;
    tagSYMBOL *symbol;
};
struct tagVirtualCalleeMapEntry {
    unsigned type;
    unsigned long offset;
    tagSYMBOL *symbol;
    tagSYMBOL *target;
    union { TemporaryCallee *callees; tagSYMBOL *second; };
    unsigned flags;
};
struct CallGraphInfo {
    char field_0[8];
    tagBV *outParams;
    tagBV *invadingTypes;
};
#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    int field_0;
    tagSYMBOL *function;
    char field_8[0x8e];
    CallGraphInfo *info;
    char field_9a[0x19];
    unsigned flags;
    char field_b7[0x18];
    int size;
    char field_d3[0x21];
    unsigned short firstSite, endSite;
    tagVirtualCalleeMapEntry *sites;
    unsigned field_fc;
};
struct tagSYMBOL {
    tagSYMBOL *link;
    const char *name;
    tagMOD *module;
    char field_c[0x1c];
    unsigned long id;
    unsigned field_2c;
    tagRICHTYPE *type;
    unsigned char kind;
    char field_35[6];
    unsigned flags;
    char field_3f;
    unsigned long slot;
    char field_44[8];
    unsigned field_4c;
    char field_50[8];
    tagCALLGRAPHNODE *node;
};
#pragma pack(pop)
struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[0x17];
    int number;
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind, flags;
    char field_e[6];
    unsigned field_14;
    char field_18[0x10];
    tagSYM *reg;
    Tuple *params;
    char field_30[0x13];
    unsigned char callFlags;
    char field_44[8];
    unsigned short site;
};
struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    struct Blocks {
        struct Block { char field_0[0x1c]; Tuple *first; } *entry;
    } *blocks;
};
namespace TypeSystem {
tagRICHTYPE *GetTypeWithId(unsigned id);
int TypeIsOpen(tagRICHTYPE *type);
}
tagRICHTYPE *ClassOf(tagSYMBOL *);
// @ 0x1013aa10 forced 0,3,4,5,6,7,19,23,28,29,8,9,10,12,13,14,16,17,15,18,11,24,25,26,1,2,20,21,22,27; frame align pad; reg _several$1 ecx; blockmove L36#1 off; order 0 13 < 15
int ECGCanDevirtualizeFunction(tagCALLGRAPHNODE *const node, unsigned site, tagVirtualCalleeMapEntry &entry,
                               unsigned &count, tagSYMBOL *&only, int &speculative, tagSYMBOL *&first, tagSYMBOL *&second)
{
    only = 0;
    speculative = 0;
    first = 0;
    int open = 0;
    count = 0;
    second = 0;
    tagRICHTYPE *type = TypeSystem::GetTypeWithId(entry.type);
    if (!type && entry.symbol)
        type = ClassOf(entry.symbol);
    if ((entry.flags & 1) || TypeSystem::TypeIsOpen(type)) {
        count++;
        open = 1;
    }
    for (TemporaryCallee *c = node->sites[site - node->firstSite].callees;; c = c->next) {
        if (!c)
            break;
        tagSYMBOL *function = c->node->function;
        if (c->symbol)
            function = c->symbol;
        if (!only) {
            only = function;
            count++;
        } else if (only != function)
            count++;
        if (!first)
            first = function;
        else if (!second)
            second = function;
    }
    int several = count > 1;
    __assume(several <= 1);
    if (open || several) {
        if (count != 2 || !first || !second)
            return 0;
        speculative = 1;
    } else if (!only)
        return 0;
    return 1;
}
