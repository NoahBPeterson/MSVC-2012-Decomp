// UWBuildUnwindInfo (unwindmd.obj): makes one unwind region for every code segment of a function.
#include "tuple.h"

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *head;                    // 0x1c
};
struct tagFLOWGRAPH { tagBLOCK *first; };
struct tagREGION;

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x37];
    Tuple *label;                   // 0x37
    char field_3b[0x47 - 0x3b];
    unsigned short startsSegment : 1;   // 0x47
    unsigned short : 6;
    unsigned short ownUnwindInfo : 1;
};
#pragma pack(pop)

struct tagFUNCLOC {
    Tuple *tuple;
    int offset;
    int field_8;
    int segment;
    int extra;
};
struct Boundary {                   // a range of instructions guarded by one __try
    tagFUNCLOC *first, *last;
    tagREGION *region;
    Boundary *next;
};
struct tagWRAPRGN;
struct tagWRAPLST {
    tagWRAPLST *next;
    tagWRAPRGN *region;
};
struct tagFUNC {
    tagSYMBOL *symbol;              // 0x00
    int field_4;
    tagFLOWGRAPH *graph;            // 0x08
    char field_c[0x20];
    tagREGION *region;              // 0x2c
    int field_30;
    Boundary *boundaries;           // 0x34
    char field_38[0xa2 - 0x38];
    unsigned char field_a2;
    char field_a3[0xbc - 0xa3];
    tagWRAPLST *regions;            // 0xbc
};
struct tagSEGDSCR {
    tagFUNC *func;
    tagSYMBOL *symbol;
    tagFUNCLOC *base;
};
struct tagWRAPRGN {
    tagSYMBOL *symbol;
    tagSYMBOL *unwindSymbol;
    tagSEGDSCR *segment;            // 0x08
    int id;                         // 0x0c
    tagWRAPRGN *parent;
    tagWRAPLST *children;
    int field_18;
    tagFUNCLOC *start, *end;        // 0x1c
    long saved, mask;
    unsigned char version : 3;      // 0x2c
    unsigned char handlerFlags : 5;
    unsigned char prologSize;
    unsigned char slots;            // 0x2e
    char field_2f[0x50 - 0x2f];
    int handlerWords;               // 0x50, size of the scope table
    int scopes;                     // 0x54
    unsigned char field_58_0 : 1;   // 0x58
    unsigned char hasScopes : 1;
    unsigned char hasState : 1;
};

// The thread state; only the fields this function touches.
struct ThreadState {
    char field_0[0xdccc];
    tagFUNC *func;                  // 0xdccc
    char field_dcd0[0x119f0 - 0xdcd0];
    tagFUNCLOC *location;           // 0x119f0
    int segments;                   // 0x119f4
    tagSEGDSCR *segment;            // 0x119f8
    char field_119fc[0x200];
    int regions;                    // 0x11bfc
    char field_11c00[0x123f4 - 0x11c00];
    int singleFunction;             // 0x123f4
};
extern __declspec(thread) ThreadState tls_0;

char *getmem(unsigned pool, unsigned size);
unsigned char RgnMdFindChildFlags(tagREGION *, unsigned char);
void RgnMdDetermineEHType(tagFUNC *, unsigned char, int *type, int *state);
void RgnMdFindSEHBoundaries(tagFUNC *);
tagSYMBOL *RgnMdCreateStaticAliasLabel(tagSYMBOL *, tagFUNC *);
int UWBuildUnwindCodes(tagFUNC *, tagWRAPRGN *, tagSEGDSCR *, Tuple *);
tagFUNCLOC *UWGetFuncLoc(Tuple *);

// Tuple::FindNextInstr and UWGetFuncLoc once more: the original has them inline where the profile was hot and calls
// them in its cold part.
static __forceinline Tuple *NextInstr(Tuple *t)
{
    for (t = t->next; t; t = t->next)
        if (t->flags & TUPLE_IS_INSTR)
            break;
    return t;
}
static __forceinline tagFUNCLOC *FuncLoc(Tuple *t)
{
    return t->field_2c == -1 ? 0 : &tls_0.location[t->field_2c];
}
static __forceinline unsigned HasOwnUnwindInfo(tagSYMBOL *s)
{
    unsigned own = s->ownUnwindInfo;
    __assume(s != 0);
    return own;
}

// @ 0x10113c50 open 93% other: x
void UWBuildUnwindInfo(tagFUNC *func)
{
    tagFUNC *saved = tls_0.func;
    if (tls_0.singleFunction)
        return;

    int scopes = 0;
    tagWRAPLST **link = &func->regions;
    int type, state;
    int words;          // not set here when the function has a type: every segment sets it then
    tls_0.func = func;
    unsigned char handlerFlags = RgnMdFindChildFlags(func->region, 0);
    RgnMdDetermineEHType(func, handlerFlags, &type, &state);
    if (type)
        RgnMdFindSEHBoundaries(func);
    else
        words = state ? 2 : 0;

    Tuple *first = func->graph->first->head;
    int more = 0;
    for (int i = 0; i < tls_0.segments; i++) {
        tagSEGDSCR *seg = &tls_0.segment[i];
        if (seg->func != func)
            continue;
        tagWRAPLST *node = (tagWRAPLST *)getmem(0, sizeof(tagWRAPLST));
        node->next = 0;
        tagWRAPRGN *region = (tagWRAPRGN *)getmem(0, sizeof(tagWRAPRGN));
        node->region = region;
        region->handlerFlags = handlerFlags;
        region->segment = seg;
        tagSYMBOL *symbol = seg->symbol;
        if (symbol == seg->func->symbol || HasOwnUnwindInfo(symbol)) {
            if (type) {
                scopes = 0;
                for (Boundary *b = func->boundaries; b; b = b->next)
                    scopes++;
                if (scopes) {
                    words = scopes * 4 + 2;
                } else {
                    words = 0;
                    region->handlerFlags = 0;
                }
            }
            region->handlerWords = words;
            region->scopes = scopes;
            region->hasScopes = type && scopes;
            more = UWBuildUnwindCodes(func, region, seg, first);
            region->start = FuncLoc(NextInstr(seg->func->graph->first->head));
            region->hasState = state;
            region->id = tls_0.regions++;
            if (!region->handlerWords && !region->slots && !func->field_a2)
                continue;
            seg->symbol = RgnMdCreateStaticAliasLabel(seg->symbol, func);
        } else {
            first = symbol->label;
            region->start = UWGetFuncLoc(Tuple::FindNextInstr(first));
            region->id = tls_0.regions++;
            if (more)
                UWBuildUnwindCodes(func, region, seg, first);
            if (!func->regions && !more)
                continue;
        }
        *link = node;
        link = &node->next;
    }
    tls_0.func = saved;
}
