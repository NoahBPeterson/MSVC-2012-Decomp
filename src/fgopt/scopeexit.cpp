// Finds the next place where a jump leaves an exception scope, and the scope it goes to.
#include "block.h"
class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) { bits = other.bits; }
};
class Tuple;
struct tagGRAPHNODE;
struct tagSYMBOL;
struct tagSYM {
    char field_0[8];
    unsigned char storage;
    unsigned char field_9;
    char field_a[2];
    Tuple *uses;
    char field_10[8];
    Tuple *def;
    char field_1c[0x1c];
    unsigned flags;
    int field_3c;
    unsigned defs;
    unsigned refs;
};
class Tuple {
public:
    int field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char marks;
    char field_e[2];
    TupleType type;
    char field_14[4];
    Tuple *prev;
    unsigned flags;
    int field_20;
    tagSYM *sym;
    union {
        __int64 value;
        struct {
            tagSYM *reg;
            int field_2c;
        };
    };
    Tuple *src;
    Tuple *dst;
    int field_38;
    Tuple *loop;
    struct ScopeExit *exits;
    int field_44;
    unsigned short id;
    static Tuple *FindPrev(Tuple *t, unsigned char kind);
};
#pragma pack(push, 1)
struct tagMOD {
    char field_0[0x2f4];
    struct tagCILMETASCOPE *scope;
};
struct tagSYMBOL {
    char field_0[8];
    tagMOD *module;
    char field_c[0x14];
    unsigned flags;
    char field_24[0x10];
    unsigned char kind;
    char field_35;
    unsigned char marks;
    Tuple *def;
    unsigned bits;
    char field_3f[0x19];
    struct Node *node;
    char field_5c[0x42];
    unsigned token;
};
#pragma pack(pop)
struct tagARC {
    char field_0[8];
    tagBLOCK *source;
    tagBLOCK *sink;
};
struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    tagBLOCK **blocks;
};
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
struct ScopeExit {
    int field_0;
    ScopeExit *next;
    int field_8;
    int field_c;
    long from;
    long to;
    Tuple *target;
};
struct tagGRAPHEDGE;
tagGRAPHEDGE *GrFindEdge(tagGRAPHNODE *from, tagGRAPHNODE *to);
// @ 0x101abaa0 forced 0,1,5,7,8,2,9,11,12,14,15,16,10,3,6,13/4; reg _entry$1 ecx; reg t262 eax
Tuple *FgGetNextScopeExit(Tuple **at, long *scope, tagARC **arc, Tuple **exit)
{
    Tuple *t = (*at)->next;
    tagGRAPHNODE *block = (tagGRAPHNODE *)(*at)->reg;
    while (t) {
        if (In(t->kind, 0xa0000)) {
            if (t->opcode == 0x551)
                break;
            if (t->opcode != 0x54d)
                t = Tuple::FindPrev(((tagSYMBOL *)t->src->sym)->def, 0x19);
        }
        if (t->kind == 0x19)
            block = (tagGRAPHNODE *)t->reg;
        t = t->next;
    }
    ScopeExit *entry = t->exits;
    while (entry->from != *scope)
        entry = entry->next;
    *at = entry->target;
    *scope = entry->to;
    if (exit)
        *exit = (Tuple *)entry;
    if (arc)
        *arc = (tagARC *)GrFindEdge(block, (tagGRAPHNODE *)(*at)->reg);
    return t;
}
