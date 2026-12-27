// @ 0x1007b220 forced 0,1,15,2,3,4,5,14,6,7,11,12,13/8,9,10; shrinkwrap off; prio _tab$1 first; reg _formal$1 edi; reg _ssa$1 ebx; reg _info$1 eax; reg _f$1 edi
// build: ltcg
// wpatd.obj: the value ranges the call graph recorded for the formals, indexed by SSA name.

struct tagWPARANGEDESC;
struct tagCALLGRAPHNODE;
struct tagSYM;

struct tagWPARANGEPARAMINFO {
    unsigned char param;            // 0x00
    tagWPARANGEDESC *range;         // 0x04
};

struct tagCALLGRAPHNODE {
    char field_0[0x34];
    tagWPARANGEPARAMINFO *ranges;   // 0x34
    char field_38[0x7a];
    unsigned char flags;            // 0xb2
};

struct tagSYMBOL {
    char field_0[0x58];
    tagCALLGRAPHNODE *cg;           // 0x58
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    int type;                       // 0x10
    unsigned field_14;              // 0x14
    Tuple *prev;                    // 0x18
    int field_1c;                   // 0x1c
    int field_20;                   // 0x20
    int field_24;                   // 0x24
    tagSYM *reg;                    // 0x28
    Tuple *parameters;              // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    static Tuple *FindNext(Tuple *t, unsigned char kind);
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *marker;                  // 0x1c
};

struct tagFLOWGRAPH {
    tagBLOCK *first;                // 0x00
};

struct tagFUNC {
    tagSYMBOL *entry;               // 0x00
    Tuple *retSym;                  // 0x04
    tagFLOWGRAPH *fg;               // 0x08
};

struct FuncState {
    char field_30[0x114dc - 0x30];  // the file's own link puts it at 0x30
    int ssaDefOrdinal;              // 0x114dc
};
extern __declspec(thread) FuncState tls_30;

struct tagSYM {
    char field_0[8];
    unsigned char kind;             // 0x08
    char field_9[0x17];
    unsigned number;                // 0x20
};

template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<tagWPARANGEDESC **, ValidateNoWorkerWrite> g_103f9860;         // WpaSSARangeTab
extern const unsigned long RegAttrib[];
char *__fastcall getmem(unsigned pool, unsigned size);

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
// The bodies of these three tell the link which registers they leave alone and that they don't write g_103f9860.value.
__declspec(noinline) tagWPARANGEPARAMINFO *WpaEntryRangeParamInfo(tagSYMBOL *sym)
{
    return sym->cg ? sym->cg->ranges : 0;
}

__declspec(noinline) tagWPARANGEDESC *WpaGetRangeParameterInfo(tagWPARANGEPARAMINFO *ranges, int param)
{
    int i = 0;
    while (ranges[i].param && ranges[i].param != param)
        ++i;
    return ranges[i].range;
}

__declspec(noinline) Tuple *Tuple::FindNext(Tuple *t, unsigned char kind)
{
    t = t->next;
    while (t && t->kind != kind)
        t = t->next;
    return t;
}
// Keeps the kind a parameter of FindNext.
Tuple *NextOfKind(Tuple *t, unsigned char kind) { return Tuple::FindNext(t, kind); }

static __forceinline unsigned char FlagsOf(tagCALLGRAPHNODE *cg)
{
    unsigned char flags = cg->flags;
    __assume(cg != 0);
    return flags;
}

void __fastcall WpaTDPrepareFuncForRangePropAnalysis(tagFUNC *f)
{
    // The table pointer has a local of its own: only the stores into the table can change it.
    tagWPARANGEDESC **tab = (tagWPARANGEDESC **)getmem(0, tls_30.ssaDefOrdinal * 4 + 4);
    g_103f9860.value = tab;
    _ReadWriteBarrier();            // the store stays in front of the read of f->entry
    tagSYMBOL *entry = f->entry;
    tagWPARANGEPARAMINFO *info = WpaEntryRangeParamInfo(entry);
    if (!info || !info->param)
        return;
    if (entry) {
        tagCALLGRAPHNODE *cg = entry->cg;
        if (cg) {
            if (FlagsOf(cg) & 3)
                return;
        }
    }
    Tuple *entryTuple = Tuple::FindNext(f->fg->first->marker, 0x17);
    __assume(entryTuple != 0);
    int pos = f->retSym ? 2 : 1;
    for (Tuple *formal = entryTuple->parameters; formal; formal = formal->next, ++pos) {
        unsigned char kind = formal->kind;
        if (!((1 << kind) & 0x66))
            continue;
        if (kind == 1) {
            tagSYM *reg = formal->reg;
            if (reg && reg->kind == 1 && (RegAttrib[reg->number] & 4))
                continue;
        }
        unsigned ssa = formal->field_14 >> 2;
        if (!ssa)
            continue;
        tab[ssa] = WpaGetRangeParameterInfo(info, pos);
        tab = g_103f9860.value;           // the store may have changed it
    }
}
