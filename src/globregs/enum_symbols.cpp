// Number representatives and their equivalents for the global-register pass.
class TupleType {
public:
    unsigned bits;
    int GetIndex() const;
    __forceinline unsigned BaseType() const { return (bits >> 12) & 31; }
    __forceinline unsigned short Size() const { return (unsigned short)(bits & 0xfff); }
};
enum tagMEMPOOL { MP_9 = 9 };
struct tagBV {
    void *head;
    unsigned char pool;
};
struct tagSBV {
    unsigned base;
    unsigned low;
    unsigned high;
    tagSBV *next;
};
struct Candidate {
    unsigned long index;
    tagBV *members;
    char pad_8[0x10];
};

// The flags on the referenced symbol are an unaligned dword.
#pragma pack(push, 1)
struct tagSYMBOL {
    char pad_0[0x3b];
    unsigned flags;
};
#pragma pack(pop)

struct tagSYM {
    TupleType type;
    tagSYMBOL *symbol;
    unsigned char kind;
    unsigned char flags_9;
    unsigned char flags_a;
    char pad_b;
    tagSYM *representative;
    tagSYM *next;
    char pad_14[4];
    void *field_18;
    char pad_1c[8];
    unsigned size;
    char pad_28[0x10];
    Candidate *info;
    tagSYM *map;
    char pad_40[4];
    unsigned char flags_44;
    char pad_45[0x1f];
};
struct SymChunk {
    SymChunk *next;
    tagSYM *end;
    unsigned field_8;
    tagSYM symbols[1];
};
struct SymTable {
    char pad_0[0x10];
    SymChunk *head;
};
struct ThreadState {
    char pad_0[0xdf28];
    tagBV *field_df28;
    tagBV *field_df2c;
    unsigned char field_df30;
    char pad_df31[0xe0a4 - 0xdf31];
    unsigned field_e0a4;
    char pad_e0a8[0x11534 - 0xe0a8];
    SymTable *field_11534;
    char pad_11538[0x123f4 - 0x11538];
    int field_123f4;
};
__declspec(thread) ThreadState tls_0;                // the thread's block
extern const int g_10002820[];
extern const unsigned __int64 BIT_masks[];
extern const unsigned g_100013b4[];

tagSYM *__fastcall FindMapSym(tagSYM *, tagSYM *);
tagSBV *__fastcall SbvGetOrAddNode(tagBV *, unsigned long);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL);
void __fastcall SbvSetBit(tagBV *, unsigned long);
void __fastcall SbvOr(tagBV *, tagBV *);
char *__fastcall getmem(unsigned pool, unsigned size);

static __forceinline int IsPow2(unsigned value)
{
    return !(value & (value - 1));
}

// The same test as TyMdCanEnReg (0x100e0170).
static __forceinline int CanEnregVector(TupleType type)
{
    unsigned base = type.BaseType();
    if ((base == 6 || base == 7) && type.Size() && type.Size() <= 8 && IsPow2(type.bits & 0xfff) &&
        !tls_0.field_123f4)
        return 1;
    return 0;
}

static __forceinline int CanEnreg(const TupleType &type)
{
    int index = type.GetIndex();
    if (CanEnregVector(type))
        return 1;
    return g_10002820[index];
}

// Base type 5 is floating point.
static __forceinline int IsFloat(const TupleType &type)
{
    return (type.bits & 0x1f000) == 0x5000;
}

static __forceinline void Number(tagSYM *s, unsigned long &next)
{
    s->info = (Candidate *)getmem(15, sizeof(Candidate));
    s->info->index = next++;
}

static __forceinline void Reject(tagSYM *sym)
{
    ++tls_0.field_e0a4;
    for (tagSYM *s = sym; s; s = s->next) {
        s->info = 0;
        s->map = 0;
    }
}

// @ 0x100e01d0 forced 0,1,2,3,4,5,6,11,12,13,14,24,25,16,17,18,19,20,21,22,23,38,39,7,32,40,41,8,9,10,29,30,31,35,36,37,33,34,44,45,46,47,48,15,26,27,28,42,43,58,49,50,51,52,53,54,55,56,57/59,60,61; speed off; shrinkwrap off; reg _base$1 edx; prio _index$1 22; counts entry=5178 fill bi@5.0=0:0:0 @1=5178 @2=28666 @3=1 @4=5177 @5=33844 @6=452160 @9=123413 @10=328747 @13=119681 @14=3732 @25=24876 @26=5926 @29=1 @30=122 @33=1 @34=121 @37=123 @38=99 @39=1 @40=122 @41=199 @42=23 @49=94053 @50=25505 @57=94053 @58=3633 @59=1 @60=94052 @65=1326 @66=96360 @69=93114 @70=3246 @77=93858 @78=2502 @81=93858 @82=0 @105=76118 @106=17740 @125=76743 @126=17310 @129=17063 @130=247; lines docs/forced/100e01d0.txt
int __fastcall EnumerateSymbols(unsigned long next)
{
    tagBV *members = 0;
    tls_0.field_e0a4 = 0;
    for (SymChunk *chunk = tls_0.field_11534->head; chunk; chunk = chunk->next) {
        for (tagSYM *sym = chunk->symbols; sym < chunk->end; ++sym) {
            if (sym->kind == 0x10)
                continue;
            sym->flags_44 &= ~1;
            if (sym->representative != sym)
                continue;

            int collect = 0;
            int keep = 1;                       // 0: the members get no number
            switch (sym->kind) {
            case 3:
                if (sym->field_18)
                    keep = 0;
                else
                    sym->flags_a &= ~2;
                break;
            case 4:
            case 5:
                if (sym->flags_9 & 2)
                    collect = 1;
                break;
            case 7:
            case 8:
                collect = 1;
                break;
            case 10:
                if ((sym->symbol->flags & 0x400) && !(sym->symbol->flags & 0x8000)) {
                    for (tagSYM *s = sym; s; s = s->next) {
                        if (s->size == 4)
                            Number(s, next);
                        else
                            s->info = 0;
                        s->map = 0;
                    }
                    continue;
                }
                keep = 0;
                break;
            default:
                keep = 0;
                break;
            }
            if (!keep) {
                Reject(sym);
                continue;
            }

            for (tagSYM *s = sym; s; s = s->next) {
                s->map = 0;
                if (CanEnreg(s->type)) {
                    tagSYM *map = 0;
                    if (s != sym)
                        map = FindMapSym(s, sym);
                    if (map) {
                        s->map = map;
                        s->info = 0;
                    } else {
                        if (tls_0.field_df30 && (IsFloat(sym->type) || IsFloat(s->type)))
                            SbvSetBit(tls_0.field_df2c, next);
                        if (collect) {
                            if (!members) {
                                members = BvAllocPbv(MP_9);
                                members->pool = 9;
                            }
                            tagSBV *node = SbvGetOrAddNode(members, next);
                            unsigned bit = next & 63;
                            node->low |= (unsigned)BIT_masks[bit];
                            node->high |= g_100013b4[bit * 2];
                        }
                        Number(s, next);
                    }
                } else {
                    s->info = 0;
                }
            }
            if (members) {
                if (!sym->info)
                    sym->info = (Candidate *)getmem(15, sizeof(Candidate));
                sym->info->members = members;
                SbvOr(tls_0.field_df28, members);
                members = 0;
            }
        }
    }
    return next;
}
