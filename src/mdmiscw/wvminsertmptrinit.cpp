// Sets the managed function's locals that hold pointers to zero at its start.
struct s_realt;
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
    union { tagSYM *sym; struct { unsigned char size; unsigned char field_25; }; tagSYMBOL *global; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static Tuple *FindNext(Tuple *, unsigned char);
    static void InsertAfter(Tuple *, Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *FindNextLabelOrInstr(Tuple *);
    static Tuple *MakeFloatConst(TupleType, s_realt *);
    static Tuple *MakeSym(unsigned long, TupleType, tagSYM *);
    void set_isGcPtrRef(unsigned char);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIntConst(TupleType, __int64);
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;
    Tuple *last;
};
struct BlockRange {
    tagBLOCK *first;
    tagBLOCK *last;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[8];
    struct tagMOD *mod;
    char field_c[0xc];
    int offset;
    int field_1c;
    unsigned flags;
    int field_24;
    unsigned key;
    char field_2c[9];
    unsigned char field_35;
    char field_36[0xa];
    unsigned char field_40;
    char field_41[0xc];
    unsigned field_4d;
    char field_51[4];
    struct tagCORSIG *signature;
    char field_59[0x49];
    unsigned long localSignature;
};
#pragma pack(pop)
struct tagCORSIG {
    unsigned length;
    unsigned char bytes[1];
};
struct tagMOD {
    char field_0[0x2f4];
    char scope[0xa0];
    unsigned flags;
};
struct tagSYM {
    TupleType type;
    tagSYMBOL *symbol;
    unsigned char kind;
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    tagSYM *owner;
    char field_10[0x1c];
    unsigned index;
    int field_30;
    tagSYM *next;
    int field_38;
    int field_3c;
    unsigned uses;
    char field_44[0x20];
};
static __forceinline bool IsKind(unsigned char kind, int wanted) { return kind == wanted; }
struct s_realt;
struct tagFUNC {
    int field_0;
    int field_4;
    BlockRange *blocks;
    char field_c[0x3c];
    int field_48;
};
struct SymChunk {
    SymChunk *next;
    tagSYM *end;
    int field_8;
    tagSYM syms[1];
};
struct SymPool {
    char field_0[0x10];
    SymChunk *chunks;
};
extern s_realt g_10304dc0;
int IMetaIsPtrOrByRef(tagCORSIG *);
tagSYM *HshEnterAssign(Tuple *, unsigned char);
struct ThreadState {
    char pad_0[0x850];
    tagMOD * f_850;
    char pad_854[0xd44c];
    unsigned f_dca0;
    char pad_dca4[0xc];
    int f_dcb0;
    char pad_dcb4[0x8];
    int f_dcbc;
    char pad_dcc0[0x3874];
    SymPool * f_11534;
    char pad_11538[0x1308];
    unsigned char * f_12840;
    unsigned f_12844;
    unsigned f_12848;
    unsigned f_1284c;
};
extern __declspec(thread) ThreadState tls_0;
static __forceinline unsigned short LineOf(Tuple *t)
{
    __assume(t != 0);
    return *(unsigned short *)&t->line;
}
// @ 0x100ef2a0 forced 0,1,2,9,10,33,34,35,11,32,12,13,31,14,15,16,17,18,19,20,22,23,24,26,27,28,29,21/3,4,5,6,7,8,25,30; frame align on; reg t538 esi; reg t554 ecx; copyprop L25#6 off; copyprop L25#7 off; reg s655 eax; copyprop L24#6 off
void WvmInsertMPtrInit(tagFUNC *func, int all)
{
    Tuple *entry = Tuple::FindNext(func->blocks->first->first, 0x17);
    tls_0.f_dcbc = LineOf(entry);
    if (LineOf(entry))
        tls_0.f_dcb0 = LineOf(entry) + func->field_48;
    void (*insert)(Tuple *, Tuple *);
    Tuple *where = Tuple::FindNextLabelOrInstr(func->blocks->first->first);
    if (!where) {
        where = Tuple::FindNext(entry, 0x16);
        while (where && where->opcode != 0x598)
            where = Tuple::FindNext(where, 0x16);
        if (!where)
            where = entry;
        insert = Tuple::InsertAfter;
    } else
        insert = Tuple::InsertBefore;
    for (SymChunk *chunk = tls_0.f_11534->chunks; chunk; chunk = chunk->next) {
        for (tagSYM *sym = chunk->syms; sym < chunk->end; sym++) {
            if (IsKind(sym->kind, 0x10) || !sym->owner->symbol)
                continue;
            unsigned base = sym->type.bits >> 12 & 0x1f;
            if (base == 6 || base == 7 || sym->owner != sym)
                continue;
            unsigned char storage = sym->owner->symbol->field_35;
            if (IsKind(storage, 0x26))
                continue;
            if (!IsKind(sym->kind, 4) && !IsKind(sym->kind, 3))
                continue;
            if (!(sym->field_a & 0x40) && !all)
                continue;
            tagCORSIG *signature = sym->symbol->signature;
            if (signature && IMetaIsPtrOrByRef(signature))
                continue;
            Tuple *zero;
            if ((sym->type.bits & 0x1f000) == 0x5000)
                zero = Tuple::MakeFloatConst(sym->type, &g_10304dc0);
            else
                zero = Tuple::MakeIntConst(*(TupleType *)&tls_0.f_dca0, 0);
            Tuple *target = Tuple::MakeSym(0x4fc, sym->type, sym);
            if (sym->field_a & 0x40) {
                zero->set_isGcPtrRef(1);
                target->set_isGcPtrRef(1);
            }
            Tuple *assign = Tuple::MakeUnary(0x510, sym->type, target, zero, insert, where);
            if (all) {
                assign->field_25 = 1;
                HshEnterAssign(assign, 1);
            }
        }
    }
}
