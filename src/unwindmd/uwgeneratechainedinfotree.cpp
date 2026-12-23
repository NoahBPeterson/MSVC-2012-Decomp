// Makes the tree of chained unwind regions for a function whose register saves were moved into its blocks.
#include "accessors.h"
CHECKED_READ(opcode)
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
    static Tuple *FindPrevInstr(Tuple *);
};
struct tagSYMBOL;
struct tagFUNCLOC {
    Tuple *tuple;
    int field_4;
    int field_8;
    int segment;
    int field_10;
};
struct tagSEGDSCR {
    tagSYMBOL **primary;
    tagSYMBOL *symbol;
    tagFUNCLOC *base;
};
struct tagWRAPRGN;
struct tagWRAPLST {
    tagWRAPLST *next;
    tagWRAPRGN *region;
};
struct tagUWLIST {
    int slots;
    unsigned char offset;
    unsigned char operation : 4;
    unsigned char info : 4;
    unsigned short operand[2];
    unsigned short field_a;
    tagUWLIST *next;
};
struct tagWRAPRGN {
    tagSYMBOL *sym;
    tagSYMBOL *unwindSym;
    tagSEGDSCR *segment;            // 0x08
    int id;
    tagWRAPRGN *parent;             // 0x10
    tagWRAPLST *children;
    tagSYMBOL *field_18;
    tagFUNCLOC *start;              // 0x1c
    tagFUNCLOC *end;                // 0x20
    long saved;
    long mask;                      // 0x28
    unsigned char version : 3;      // 0x2c
    unsigned char flags2 : 5;
    unsigned char prologSize;
    unsigned char slots;
    unsigned char frameRegister : 4;
    unsigned char frameOffset : 4;
    int field_30;
    tagUWLIST *codes;               // 0x34
    unsigned short *flatCodes;
    char field_3c[0x1c];
    unsigned char flags;            // 0x58
};
struct tagBLOCK {
    tagBLOCK *next;
    int field_4;
    void *incoming;
    void *outgoing;
    char field_10[12];
    Tuple *first;
    Tuple *last;
    long generated;
    long killed;
    long liveIn;
    long liveOut;
};
struct tagGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    tagSYMBOL *sym;
    int field_4;
    tagGRAPH *graph;
    char field_c[0xa0];
    long savedRegs;                 // 0xac
    char field_b0[0xc];
    tagWRAPLST *regions;            // 0xbc
};
int UWShouldEmitEpilogUnwind();
tagFUNCLOC *UWGetFuncLoc(Tuple *);
tagSEGDSCR *UWGetSegDesc(int);
tagWRAPRGN *UWShrinkWrapLiveDiff(tagFUNC *, tagBLOCK *, tagWRAPRGN *, long);
tagWRAPRGN *UWShrinkWrapSave(tagFUNC *, tagBLOCK *, tagWRAPRGN *);
tagWRAPRGN *UWShrinkWrapRestore(tagFUNC *, tagBLOCK *, tagWRAPRGN *);
// @ 0x100481f0 forced 0,22,1,2,3,4,5,7,13,15,17,19,21,18,16,23,24,25,14,6,20/8,9,10,11,12; conv ?UWShrinkWrapLiveDiff@@YIPAUtagWRAPRGN@@PAUtagFUNC@@PAUtagBLOCK@@PAU1@J@Z dead=0; frame align pad
void UWGenerateChainedInfoTree(tagFUNC *func)
{
    tagWRAPLST *list = func->regions;
    tagWRAPRGN *region = list->region;
    for (tagBLOCK *block = func->graph->first; block; block = block->next) {
        Tuple *t = block->first;
        if (!(t->flags & 1))
            t = Tuple::FindNextInstrBB(t);
        if (!t)
            continue;
        if (Read_opcode(t) == 0x54e || (Read_opcode(t) == 0x16a && t->field_2c))
            continue;
        tagFUNCLOC *loc = UWGetFuncLoc(t);
        if (UWGetSegDesc(loc->segment) != region->segment) {
            list = list->next;
            if (region->start == loc && !region->children) {
                tagWRAPRGN *parent = region->parent;
                parent->children = parent->children->next;
            } else
                region->end = loc - 1;
            region = list->region;
        }
        if (block->liveIn != region->mask)
            region = UWShrinkWrapLiveDiff(func, block, region, block->liveIn);
        if (block->generated)
            region = UWShrinkWrapSave(func, block, region);
        if (block->killed)
            region = UWShrinkWrapRestore(func, block, region);
        if (UWShouldEmitEpilogUnwind() && !region)
            return;
    }
    if (region)
        region->end = UWGetFuncLoc(Tuple::FindPrevInstr(func->graph->last->last));
}
