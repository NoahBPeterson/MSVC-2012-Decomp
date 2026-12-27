// Clear BGI stack marks on the return paths of a function.
struct tagSYMBOL;
struct tagBLOCK;
struct tagFUNC;
struct SymbolLink { SymbolLink *next; tagSYMBOL *symbol; };
struct _tag_NSYMLIST { unsigned count; SymbolLink *head; };
class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};
struct tagSYM { TupleType type; };
enum tagMEMPOOL { POOL_0 };
enum MemoryType { MT_ALLOCA = 3 };
enum PadType { PAD_1 = 1 };
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    char field_c[0x14];
    unsigned short line;
    char field_22[0x12];
    Tuple *dst;

    typedef void (*Insert)(Tuple *, Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *FindPrev(Tuple *, unsigned char);
    static Tuple *MakeSym(unsigned long, TupleType, tagSYM *);
    static Tuple *MakeSymSimple(tagSYM *);
    static Tuple *MakeTmpVar(TupleType);
    static Tuple *MakeLabel(tagSYMBOL *);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeTmpBinary(unsigned long, TupleType, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeTmpCompare(unsigned long, TupleType, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, Insert, Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeBinary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeBranch(unsigned long, unsigned char, Tuple *, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeIndir(unsigned long, TupleType, tagSYM *, long, Tuple *, Tuple *, unsigned, unsigned char);
    static Tuple *MakeIntrinsic(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, Tuple *,
                                unsigned short, Insert, Tuple *);
    static Tuple *MakeSymSet(unsigned);
    static Tuple *AppendDst(Tuple *, Tuple *);
};

struct tagBLOCK {
    int field_0[7];
    Tuple *first, *last;
};
struct Blocks { tagBLOCK *first, *last; };
struct tagFUNC {
    int field_0[2];
    Blocks *blocks;
    char field_c[0x3c];
    int baseLine;
};
struct tagMOD { char field_0[0x398]; unsigned flags; };
struct ThreadState {
    char field_0[0x850];
    tagMOD *volatile module;  // the two mode tests each load the module again
    char field_854[0xdcb0 - 0x854];
    int absoluteLine;
    int field_dcb4[2];
    int line;
    char field_dcc0[0xdcf4 - 0xdcc0];
    int enabled;
};
extern __declspec(thread) ThreadState tls_0;
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> BGIOptTable, FWvmSafe;
extern TupleType g_103e79a4, g_103e79b0;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> g_103e797c;

tagSYM *SSGetBESym(tagSYMBOL *);
tagSYM *SymMakeUserVar(tagSYMBOL *);
tagSYMBOL *newlabel();
void ChangeToAddress(Tuple *);
Tuple *BreakSDSU(Tuple *);
void HandlePogo(Tuple *);
Tuple *AddressOfLocal(tagSYMBOL *, Tuple *);
void ColorMemory(tagFUNC *, Tuple *, Tuple *, int, unsigned __int64, Tuple *, MemoryType);
void ColorMemoryLib(tagFUNC *, Tuple *, Tuple *, int, Tuple *, PadType);
void UncolorStack(tagFUNC *, _tag_NSYMLIST *, _tag_NSYMLIST *, unsigned __int64, Tuple *);

static __forceinline void SetExitLine(tagFUNC *fn, Tuple *where)
{
    tls_0.line = where->line;
    if (where->line)
        tls_0.absoluteLine = fn->baseLine + where->line;
}

// @ 0x101c90b0 forced conv ?ColorMemory@@YIXPAUtagFUNC@@PAVTuple@@1H_K1W4MemoryType@@@Z dead=0; shrinkwrap off
void UncolorAllocaOnExit(tagFUNC *fn, Tuple *address, Tuple *size, int multiple)
{
    if (!address)
        return;
    if (multiple) {
        Tuple *end = fn->blocks->last->last;
        Tuple *next;
        for (Tuple *t = fn->blocks->first->first->next; t != end; t = next) {
            next = t->next;
            if (t->opcode == 0x528) {
                SetExitLine(fn, t);
                ColorMemory(fn, Tuple::Copy(address, POOL_0), Tuple::Copy(size, POOL_0), 0, 0, t, MT_ALLOCA);
            }
        }
    } else {
        Tuple *t = Tuple::FindPrev(fn->blocks->last->last, 0x18);
        SetExitLine(fn, t);
        ColorMemory(fn, Tuple::Copy(address, POOL_0), Tuple::Copy(size, POOL_0), 0, 0, t, MT_ALLOCA);
    }
}

// @ 0x101c91c0 forced conv ?UncolorStack@@YIXPAUtagFUNC@@PAU_tag_NSYMLIST@@1_KPAVTuple@@@Z dead=0,2; frame align pad
void UncolorOnExit(tagFUNC *fn, _tag_NSYMLIST *list, _tag_NSYMLIST *params,
                   unsigned __int64 total, unsigned __int64 size, int multiple)
{
    total += size;
    if (multiple) {
        Tuple *end = fn->blocks->last->last;
        Tuple *next;
        for (Tuple *t = fn->blocks->first->first->next; t != end; t = next) {
            next = t->next;
            if (t->opcode == 0x528) {
                SetExitLine(fn, t);
                UncolorStack(fn, list, params, total, t);
            }
        }
    } else {
        Tuple *t = Tuple::FindPrev(fn->blocks->last->last, 0x18);
        SetExitLine(fn, t);
        UncolorStack(fn, list, params, total, t);
    }
}

// @ 0x101c92d0 forced conv ?MakeIntrinsic@Tuple@@SIPAV1@KVTupleType@@PAV1@1111GP6IX11@Z1@Z dead=0; conv ?ColorMemoryLib@@YIXPAUtagFUNC@@PAVTuple@@1H1W4PadType@@@Z dead=0; reg t772 ecx; reg s1209 edx; reg s1213 ecx; reg t897 edx; reg s1215 esi; reg t928 ecx; reg s1221 ecx; reg t950 eax; reg s1217 edx
void UncolorStack(tagFUNC *, _tag_NSYMLIST *list, _tag_NSYMLIST *, unsigned __int64 total, Tuple *where)
{
    if (!list->count)
        return;
    if ((tls_0.module->flags & 0x78000000) == 0x10000000 ||
        (tls_0.module->flags & 0x78000000) == 0x20000000) {
        Tuple *end = AddressOfLocal(list->head->symbol, where);
        Tuple *base = Tuple::MakeTmpBinary(0x52d, g_103e79a4, end, Tuple::MakeIntConst(g_103e79a4, total),
                                           Tuple::InsertBefore, where)->dst;
        // ColorMemoryLib (0x101c6420) never reads its function argument.
        ColorMemoryLib(0, base, Tuple::MakeIntConst(g_103e79a4, total), 0, where, PAD_1);
        return;
    }

    tagSYM *sym = SSGetBESym(list->head->symbol);
    Tuple *address = Tuple::MakeSym(0x4fc, sym->type, sym);
    ChangeToAddress(address);
    Tuple *index = Tuple::MakeTmpBinary(0x537, g_103e79a4, address, Tuple::MakeIntConst(g_103e79a4, 6),
                                       Tuple::InsertBefore, where);
    Tuple *table = Tuple::MakeTmpVar(g_103e79a4);
    Tuple::MakeUnary(0x510, g_103e79a4, table, Tuple::MakeSymSimple(SymMakeUserVar(g_103e797c.value)),
                     Tuple::InsertBefore, index);
    if (BGIOptTable.value) {
        Tuple *split = BreakSDSU(where);
        where = Tuple::MakeLabel(newlabel());
        Tuple::InsertBefore(split, where);
        Tuple *cmp = Tuple::MakeTmpCompare(0x53d, g_103e79a4, Tuple::MakeIntConst(g_103e79a4, 0),
                                           table, Tuple::InsertBefore, index);
        HandlePogo(Tuple::MakeBranch(0x546, 1, where, cmp->dst, cmp, Tuple::InsertAfter, cmp));
    }

    // Each byte in the table describes eight intervals of eight bytes.
    Tuple *slot = Tuple::MakeTmpVar(g_103e79a4);
    Tuple *ptr = Tuple::MakeBinary(0x52c, g_103e79a4, slot, table, Tuple::Copy(index->dst, POOL_0),
                                   Tuple::InsertAfter, index);
    Tuple *bit = Tuple::MakeTmpBinary(0x537, g_103e79a4, Tuple::Copy(address, POOL_0),
                                      Tuple::MakeIntConst(g_103e79a4, 3), Tuple::InsertAfter, ptr);
    bit = Tuple::MakeTmpBinary(0x531, g_103e79a4, Tuple::Copy(bit->dst, POOL_0),
                               Tuple::MakeIntConst(g_103e79a4, 7), Tuple::InsertAfter, bit);
    Tuple *mask = Tuple::MakeTmpBinary(0x530, g_103e79b0, Tuple::MakeIntConst(g_103e79b0, 0xfe),
                                       Tuple::Copy(bit->dst, POOL_0), Tuple::InsertAfter, bit);
    Tuple *byte = Tuple::MakeIndir(0x4fe, g_103e79b0, 0, 0, Tuple::Copy(ptr->dst, POOL_0), 0, 1, 0xff);
    Tuple *store = Tuple::MakeBinary(0x531, g_103e79b0, byte, Tuple::Copy(byte, POOL_0),
                                     Tuple::Copy(mask->dst, POOL_0), Tuple::InsertAfter, mask);

    unsigned count = unsigned(total >> 6) + 1;
    Tuple *one = Tuple::MakeTmpUnary(0x50d, g_103e79a4, Tuple::MakeIntConst(g_103e79a4, 1), Tuple::InsertBefore, where);
    Tuple *length = Tuple::MakeTmpUnary(0x50d, g_103e79a4, Tuple::MakeIntConst(g_103e79a4, count), Tuple::InsertBefore, where);
    Tuple *zero = Tuple::MakeTmpUnary(0x50d, g_103e79a4, Tuple::MakeIntConst(g_103e79a4, 0), Tuple::InsertBefore, where);
    Tuple *start = Tuple::MakeTmpBinary(0x52d, g_103e79a4, Tuple::Copy(slot, POOL_0),
                                        Tuple::MakeIntConst(g_103e79a4, count), Tuple::InsertAfter, store);
    Tuple *dest = Tuple::MakeTmpUnary(0x50d, g_103e79a4, Tuple::Copy(start->dst, POOL_0), Tuple::InsertBefore, where);
    Tuple *clear = Tuple::MakeIntrinsic(0, g_103e79a4, 0, dest->dst, zero->dst, length->dst, one->dst,
                                        0xad, Tuple::InsertBefore, where);
    if (tls_0.enabled && !FWvmSafe.value)
        Tuple::AppendDst(clear, Tuple::MakeSymSet(1));
}
