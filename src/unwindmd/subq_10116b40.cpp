// @ 0x10116b40 forced 0,1,4,10,11,28,15,16,17,18,19,20,21,22,23,7,8,9,2,3/5,6,26,27,12,29,13,14,24,25; counts entry=1000 fill; speed off; frame align on; reg t324 eax
// build: ltcg /Ob1
#include "tuple.h"

struct tagSYMBOL;
struct tagSEGDSCR;
struct tagFUNCLOC;
struct tagSYMTAB { int field_0; };

struct tagWRAPRGN {
    void *sym;                  // 0x00
    void *unwindSym;            // 0x04
    tagSEGDSCR *segment;        // 0x08
    int id;                     // 0x0c
    tagWRAPRGN *parent;         // 0x10
    void *children;             // 0x14
    void *field_18;             // 0x18
    tagFUNCLOC *start;          // 0x1c
    tagFUNCLOC *end;            // 0x20
};

struct tagFUNCLOC {
    Tuple *tuple;               // 0x00
    int field_4;                // 0x04
    int field_8;                // 0x08
    int segment;                // 0x0c
    int field_10;               // 0x10
};

struct tagSEGDSCR {
    tagSYMBOL **primary;        // 0x00
    tagSYMBOL *symbol;          // 0x04
    tagFUNCLOC *base;           // 0x08
};

#pragma pack(push, 1)
struct tagSYMBOL {
    int field_0;                // 0x00
    const char *name;           // 0x04
    tagSYMBOL *mod;             // 0x08
    tagSYMBOL *segment;         // 0x0c
    char field_10[0x27];
    Tuple *field_37;            // 0x37
    char field_3b[0xc];
    unsigned char flags;        // 0x47
    char field_48[0x12];
    tagSYMBOL *field_5a;        // 0x5a
};
#pragma pack(pop)

struct tagFUNC {
    tagSYMBOL *sym;             // 0x00
    char field_4[4];
    void *field_8;              // 0x08
};

class ValidateNoWorkerWrite;
template <class V, class Policy> class AccessControlled { public: V value; };
class SymbolEmission {
public:
    static AccessControlled<bool, ValidateNoWorkerWrite> DeferSymbolEmission;
    static void __fastcall AssociateInitSymbol(tagSYMBOL *);
};

enum tagMEMPOOL { MEMPOOL_0 = 0, MEMPOOL_4 = 4 };
enum PutSymFlags { PUTSYM_2 = 2 };

extern tagSYMTAB Symtab0;
// The link of this file alone puts the block at 0xa0, so the padding brings the member to its real offset.
struct ThreadState {
    char field_a0[0xf704 - 0xa0];
    tagSYMTAB *symtab;          // 0xf704
};
extern __declspec(thread) ThreadState tls_a0;

// Kept a call; its body is here because the caller relies on ecx, which it leaves alone.
__declspec(noinline) int __fastcall UWIsSepSeg(tagSEGDSCR *segment)
{
    if (segment->symbol == *segment->primary)
        return 0;
    return (unsigned char)~segment->symbol->flags >> 7;
}
int __fastcall UWGetSegNum(tagSEGDSCR *s);
tagFUNCLOC *__fastcall UWGetFuncLoc(Tuple *t);
tagSYMBOL *__fastcall newnametabwithname(char *name, tagSYMTAB *tab, unsigned, long, unsigned short,
                                         tagMEMPOOL, int, unsigned long, unsigned char, int, int);
void __fastcall RgnMdMakeSymName(tagSYMBOL *, const char *, const char *, int);
void __fastcall SsrChangeAlignment(tagSYMBOL *, unsigned char);
tagSYMBOL *__fastcall putsym(tagSYMTAB *, tagSYMBOL *, PutSymFlags);

static __forceinline tagSYMTAB *CurrentSymtab()
{
    if (SymbolEmission::DeferSymbolEmission.value)
        return &Symtab0;
    return tls_a0.symtab;
}

// The outermost region that `rgn` lies in without leaving its segment.
static __forceinline tagWRAPRGN *OutermostInSegment(tagWRAPRGN *rgn)
{
    while (rgn->parent) {
        if (rgn->parent->segment != rgn->segment)
            return rgn;
        rgn = rgn->parent;
    }
    return rgn;
}

// Makes the .pdata symbol of a region. Regions nested in the same segment share the outermost one's segment and end.
void __fastcall UWBuildPDataRecord(tagFUNC *func, tagWRAPRGN *rgn)
{
    int segnum = 0;
    tagWRAPRGN *outer = OutermostInSegment(rgn);
    if (outer != rgn)
        segnum = rgn->id;
    tagSEGDSCR *seg = outer->segment;
    tagSYMBOL *sym = seg->symbol;
    if (UWIsSepSeg(seg)) {
        rgn->field_18 = sym;
        if (outer == rgn) {
            segnum = UWGetSegNum(seg);
            if (!rgn->start)
                rgn->start = UWGetFuncLoc(Tuple::FindNextInstr(sym->field_37));
        }
    } else {
        rgn->field_18 = sym;
        if (outer == rgn) {
            segnum = 0;
            if (!rgn->start)
                rgn->start = UWGetFuncLoc(Tuple::FindNextInstr(*(Tuple **)(*(char **)func->field_8 + 0x1c)));
        }
    }
    if (!rgn->end)
        outer->end = seg->base;
    tagMEMPOOL pool = SymbolEmission::DeferSymbolEmission.value ? MEMPOOL_4 : MEMPOOL_0;
    tagSYMBOL *newSym = newnametabwithname(0, CurrentSymtab(), 6, 0xc, 4, pool, 4, 0x80, 0, 0, 0);
    RgnMdMakeSymName(newSym, "pdata", func->sym->name, segnum);
    int align = 0;
    for (unsigned m = 2; m != 0; m >>= 1)
        align++;
    SsrChangeAlignment(newSym, (unsigned char)align);
    newSym->segment = sym->segment->field_5a;
    SymbolEmission::AssociateInitSymbol(newSym);
    putsym(CurrentSymtab(), newSym, PUTSYM_2);
    *(void **)rgn = newSym;
}
