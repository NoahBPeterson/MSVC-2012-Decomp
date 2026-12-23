// build: ltcg
// Splits blocks at code_seg pragmas that name a segment other than the function's own, drops the others, then rebuilds the flow graph.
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
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static Tuple *FindNextInstrBB(Tuple *);
    static Tuple *FindNextOpcodeBB(Tuple *, unsigned long);
};
struct tagMOD;
struct tagSYMBOL;
struct initil;
#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *link;                // 0x00
    int field_4;
    tagMOD *mod;                    // 0x08
    tagSYMBOL *segment;             // 0x0c
    int field_10;
    int field_14;
    int offset;                     // 0x18
    int size;                       // 0x1c
    unsigned flags;                 // 0x20
    int field_24[4];
    unsigned char storage;          // 0x34
    unsigned char field_35;
    unsigned char field_36;
    initil *init;                   // 0x37
    unsigned bits;                  // 0x3b
    unsigned char field_3f;
    unsigned char field_40;
    unsigned char field_41;
    unsigned char field_42;
    int alignment;                  // 0x43
    char field_47[13];
    tagSYMBOL **field_54;           // 0x54
    struct tagFUNCINFO *info;       // 0x58
    unsigned field_5c;
};
#pragma pack(pop)
struct tagSYMBOL;
struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    int field_8[5];
    Tuple *first;
    Tuple *last;
};
struct tagFLOWGRAPH {
    tagBLOCK *first;
};
struct tagFUNC {
    tagSYMBOL *sym;
    int field_4;
    tagFLOWGRAPH *graph;
};
#include <string.h>
#pragma intrinsic(strlen)
struct ThreadState {
    char pad_0[0x1073c];
    int field_1073c;
};
__declspec(thread) ThreadState tls_0;
Tuple *PogoOptBlockFindCodesegTuple(tagBLOCK *);
char *PogoOptExtractSegName(tagSYMBOL *, int);
tagSYMBOL *extract_base_text_segm(tagSYMBOL *);
tagBLOCK *FgSplitBlock(tagFUNC *, tagBLOCK *, Tuple *);
int PogoOptCanonBlock(tagFUNC *, tagBLOCK *, int);
void PogoOptRemoveCodesegInBB(tagBLOCK *);
void FgBuildFlowGraphMinimal(tagFUNC *, bool);
int FgNumberBlocksHelper(tagFLOWGRAPH *, tagSYMBOL *, int);
// The body from tuple/queries.cpp, here so the linked build sees which registers it uses.
__declspec(noinline) Tuple *Tuple::FindNextOpcodeBB(Tuple *t, unsigned long opcode)
{
    for (t = t->next; t; t = t->next) {
        if (t->opcode == opcode)
            return t;
        if (t->kind == 0x19)
            break;
    }
    return 0;
}
// Invented: a second caller with a variable opcode, so that the build does not fold 0x595 into the body.
__declspec(noinline) Tuple *FindNextOpcodeBBOf(Tuple *t, unsigned long opcode)
{
    return Tuple::FindNextOpcodeBB(t, opcode);
}
// The logic of emit/segments.cpp, without the original's load of 0x62, whose result is never used.
__declspec(noinline) tagSYMBOL *extract_base_text_segm(tagSYMBOL *sym)
{
    if (*((unsigned char *)sym + 0x4b) == 7)
        return *(tagSYMBOL **)((char *)sym + 0x5e);
    return sym;
}
// @ 0x10214af0 forced conv ?FgBuildFlowGraphMinimal@@YIXPAUtagFUNC@@_N@Z dead=1; reg t216 eax
void PogoOptHandleCodesegInFuncEntrance(tagFUNC *func)
{
    int split = 0;
    int seen = 0;
    for (tagBLOCK *b = func->graph->first; b; b = b->next) {
        Tuple *t = PogoOptBlockFindCodesegTuple(b);
        if (t) {
            char *name = PogoOptExtractSegName((tagSYMBOL *)t->field_28, 0);
            if (name) {
                char *base = (char *)extract_base_text_segm(func->sym->segment)->field_4;
                if (strncmp(name, base, strlen(base))) {
                    Tuple *at = Tuple::FindNextOpcodeBB(b->first, 0x595);
                    if (at)
                        FgSplitBlock(func, b, at->next);
                    else if (!seen)
                        FgSplitBlock(func, b, b->first->next);
                    else
                        continue;
                    split = 1;
                    PogoOptCanonBlock(func, b, 1);
                } else
                    PogoOptRemoveCodesegInBB(b);
            } else
                PogoOptRemoveCodesegInBB(b);
        }
        if (!seen && Tuple::FindNextInstrBB(b->first))
            seen = 1;
    }
    if (split) {
        FgBuildFlowGraphMinimal(func, false);
        if (tls_0.field_1073c != 2)
            FgNumberBlocksHelper(func->graph, func->sym, 1);
    }
}
