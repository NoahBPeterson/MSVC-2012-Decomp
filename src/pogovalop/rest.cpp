// Pogo value-profile optimisation: reading the value counts, choosing the value an instruction is specialised
// for, and the test for that value. The remaining passes are still being reconstructed.
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

enum tagMEMPOOL { PoolZero };
class Tuple;
struct tagSYMBOL;
struct tagCALLGRAPHNODE;
struct tagPOGOVALUEPROBE;
struct casenode_st;

struct tagFUNCSYM {
    char field_0[0x58];
    tagCALLGRAPHNODE *node;                         // 0x58
};

struct tagFUNC {
    tagFUNCSYM *sym;                                // 0x0
    char field_4[0x44];
    unsigned firstLine;                             // 0x48
};

struct tagSYM {
    char field_0[0x18];
    Tuple *def;                                     // 0x18
};

struct tagPGDVALUEPROBERECORD {
    unsigned short field_0;
    unsigned short index;                           // 0x2
    unsigned field_4 : 26;
    unsigned kind : 4;                              // 9: the target of a virtual call
};

// The low bit of the count word says that the values follow the record; else they are read one by one.
union tagPGDVALUECOUNTRECORD {
    unsigned bits;
};

struct tagPGDVALUEDATARECORD {
    __int64 value;
    __int64 count;
};

struct tagPROBEINFO {
    int field_0;
    int field_4;
    unsigned first;                                 // 0x8
    int field_c;
    unsigned *count;                                // 0x10
    __int64 **values;                               // 0x14
    __int64 **counts;                               // 0x18
    __int64 *totals;                                // 0x1c
    unsigned kind;                                  // 0x20
    int field_24;
    unsigned set;                                   // 0x28  which of the two value sets the chosen value is in
    unsigned index;                                 // 0x2c  and where
    __int64 ratio;                                  // 0x30  its share of the total, in 1/100000000
};

class TupleType {
public:
    unsigned bits;
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

typedef void (__fastcall *Insert)(Tuple *, Tuple *);

class Tuple {
public:
    void *vtable;
    Tuple *next;                                    // 0x4
    unsigned long opcode;                           // 0x8
    unsigned char kind;                             // 0xc
    char field_d[3];
    TupleType type;                                 // 0x10
    char field_14[0xc];
    unsigned short line;                            // 0x20
    unsigned short field_22;
    tagSYM *sym;                                    // 0x24
    tagPROBEINFO *probe;                            // 0x28
    int field_2c;
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34

    static Tuple *__fastcall MakeIntConst(TupleType, __int64);
    static void __fastcall ChangeSDSUtoSDMU(Tuple *);
    static Tuple *__fastcall MakeLabel(tagSYMBOL *);
    static void __fastcall InsertBefore(Tuple *, Tuple *);
    static void __fastcall InsertAfter(Tuple *, Tuple *);
    static Tuple *__fastcall FindNextLabelOrInstr(Tuple *);
    static Tuple *__fastcall MakeTmpCompare(unsigned long, TupleType, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *__fastcall MakeBranch(unsigned long, unsigned char, Tuple *, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *__fastcall Copy(Tuple *, tagMEMPOOL);
    static Tuple *__fastcall ReplaceSrc(Tuple *, Tuple *, Tuple *);
    static void __fastcall RemoveDst(Tuple *, Tuple *);
};

tagPGDVALUEPROBERECORD *__fastcall PogoReadValueProbe(tagPGDVALUEPROBERECORD *probe, tagPGDVALUECOUNTRECORD **count);
tagPGDVALUEDATARECORD *__fastcall PogoPrepReadValueCountAux(tagPGDVALUECOUNTRECORD *count, unsigned int *out);
extern "C" __declspec(dllimport) tagPGDVALUEDATARECORD *__stdcall PogoDbReadValueProbeData(tagPGDVALUEDATARECORD *prev, tagPGDVALUECOUNTRECORD *count);
tagSYMBOL *__fastcall PogoGetVCallSymbol(unsigned int id);
void __fastcall CgAddVirtualCallee(tagCALLGRAPHNODE *node, tagSYMBOL *sym);
char *__fastcall getmem(unsigned pool, unsigned size);
int __fastcall PogoMdShouldOptimizeValueProbe(Tuple *t, __int64 ratio);
Tuple *__fastcall SduTreeRoot(Tuple *);
Tuple *__fastcall SduTreeTop(Tuple *);
void __fastcall SduMoveTreeAfter(Tuple *, Tuple *);
tagSYMBOL *__fastcall newlabel();
unsigned long __fastcall MapOpcode(unsigned long);
Tuple *__fastcall OptInstrExpr(Tuple *);
void __fastcall PogoAnnotateValueBranch(Tuple *branch, __int64 notTaken, __int64 taken);
int __cdecl PogoWriteLog(const char *fmt, ...);

extern int g_103fa270;                              // set once the data sets were read
extern const char g_1003d0a0[];
extern __declspec(thread) tagFUNC *tls_dccc;        // the function being compiled

// The thread's state; part of it is an object of its own at +8.
struct ThreadBlock {
    char field_0[0xdcb0];
    unsigned fileLine;                              // 0xdcb0: line of the tuple at work, from the file's start
    int field_dcb4[2];
    unsigned line;                                  // 0xdcbc: the same line, from the function's
};
extern __declspec(thread) ThreadBlock tls_0;
struct PogoState {
    char pad_0[0xdd00];
    int useValues;                                  // 0xdd00
};
extern __declspec(thread) PogoState tls_8;

static __forceinline PogoState *State(PogoState *state)
{
    __assume(state != 0);
    _ReadWriteBarrier();
    return state;
}

static __forceinline ThreadBlock *Block()
{
    ThreadBlock *block = &tls_0;
    __assume(block != 0);
    return block;
}

static __forceinline unsigned short Read_line(Tuple *t)
{
    unsigned short line = t->line;
    __assume(line <= 0xffff);
    return line;
}

// The log line and the probes made next get the line of t.
static __forceinline void SetLine(tagFUNC *func, Tuple *t)
{
    Block()->line = Read_line(t);
    if (Read_line(t))
        Block()->fileLine = Read_line(t) + func->firstLine;
}

static __forceinline Tuple *DefOf(tagSYM *sym)
{
    __assume(sym != 0);
    return sym->def;
}

static __forceinline unsigned char KindOf(Tuple *t)
{
    __assume(t != 0);
    return t->kind;
}

// The kinds of a set that a tuple's kind is in.
static __forceinline int KindIn(unsigned char kind, int set)
{
    int mask = (1 << kind) & set;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x1021be70 open other: the original prunes redundant value probes from a function
void __fastcall PogoOptimizeValueProbes(tagFUNC *func)
{
    (void)func;
}

// @ 0x1021d6f0 forced speed off; counts entry=0 bi@5.0=0:0:0 bi@41.0=0:0:0 fill
void __fastcall PogoValReadValueCountsEx(tagPROBEINFO **results)
{
    tagPGDVALUEPROBERECORD *probe = 0;
    tagPGDVALUECOUNTRECORD *count;
    tagPGDVALUEDATARECORD *data;
    while ((probe = PogoReadValueProbe(probe, &count)) != 0) {
        tagPROBEINFO *info = results[probe->index];
        if (!info)
            continue;
        unsigned idx = probe->index - info->first;
        unsigned read;
        if (count->bits & 1)
            data = PogoPrepReadValueCountAux(count, &read);
        else
            read = count->bits >> 1;
        unsigned n = read;
        info->count[idx] = n;
        info->kind = probe->kind;
        if (n) {
            info->values[idx] = (__int64 *)getmem(0, n * 8);
            info->counts[idx] = (__int64 *)getmem(0, n * 8);
        }
        unsigned i = 0;
        __int64 total = 0;
        if (!(count->bits & 1)) {
            data = 0;
            unsigned j = 0;
            while ((data = PogoDbReadValueProbeData(data, count)) != 0) {
                info->values[idx][j] = data->value;
                info->counts[idx][j] = data->count;
                j++;
                if (data->count) {
                    total += data->count;
                    if (!g_103fa270 && probe->kind == 9 && data->value) {
                        tagSYMBOL *sym = PogoGetVCallSymbol((unsigned)data->value - 1);
                        if (sym)
                            CgAddVirtualCallee(tls_dccc->sym->node, sym);
                    }
                }
            }
        } else {
            for (; i < n; i++) {
                info->values[idx][i] = data->value;
                info->counts[idx][i] = data->count;
                total += data->count;
                data++;
            }
        }
        info->totals[idx] = total;
    }
}

// @ 0x1021b040 forced conv ?PogoMdShouldOptimizeValueProbe@@YIHPAVTuple@@_J@Z dead=0; order 0 6 < 2; order 0 11 < 3; order 0 7 < 3
void __fastcall PogoAnalyzeValueProbe(tagFUNC *func, Tuple *t)
{
    tagPROBEINFO *info = t->probe;
    t->probe = 0;
    if (!State(&tls_8)->useValues)
        return;
    __int64 best = 0;
    unsigned set, index;
    unsigned i;
    if (t->opcode != 0x52e) {
        for (i = 0; i < info->count[0]; i++) {
            if (info->values[0][i] == 0) {
                best = info->counts[0][i];
                set = 0;
                index = i;
                break;
            }
        }
        for (i = 0; i < info->count[1]; i++) {
            __int64 v = info->values[1][i];
            if (v == 0x7fffffff)
                continue;
            if (v == 0)
                continue;
            __int64 c = info->counts[1][i];
            if (c > best) {
                best = c;
                set = 1;
                index = i;
            }
        }
    } else {
        for (unsigned s = 0; s < 2; s++) {
            for (i = 0; i < info->count[s]; i++) {
                __int64 v = info->values[s][i];
                if (v == 0x7fffffff)
                    continue;
                if (v != 0) {
                    if (v <= 0)
                        continue;
                    if (v & (v - 1))
                        continue;
                }
                __int64 c = info->counts[s][i];
                if (c > best) {
                    best = c;
                    set = s;
                    index = i;
                }
            }
        }
    }
    if (best == 0)
        return;
    __int64 ratio = best * 100000000 / info->totals[set];
    if (ratio == 0)
        return;
    if (!PogoMdShouldOptimizeValueProbe(t, ratio))
        return;
    info->ratio = ratio;
    info->set = set;
    info->index = index;
    t->probe = info;
}

// @ 0x1021b9c0 forced speed off; counts entry=0 fill
void __fastcall PogoInsertValueCheck(tagFUNC *func, Tuple *t, tagPROBEINFO *info, unsigned second,
                                     __int64 value, __int64 count, __int64 total)
{
    Tuple *operand;
    if (second == 0)
        operand = t->src;
    else
        operand = t->src->next;
    Tuple *constant = Tuple::MakeIntConst(operand->type, value);
    if (operand->kind == 7)
        return;
    if (KindIn(t->dst->kind, 6) && DefOf(t->dst->sym)) {
        Tuple *top = SduTreeTop(SduTreeRoot(t));
        Tuple::ChangeSDSUtoSDMU(t);
        SduMoveTreeAfter(top, t);
    }
    for (Tuple *s = t->src; s; s = s->next) {
        if (KindIn(s->kind, 6) && DefOf(s->sym))
            Tuple::ChangeSDSUtoSDMU(DefOf(s->sym));
    }
    SetLine(func, t);

    // if (operand == value) { the copy for that value } else { t }
    Tuple *other = Tuple::MakeLabel(newlabel());
    Tuple::InsertBefore(t, other);
    Tuple *end = Tuple::FindNextLabelOrInstr(t);
    if (KindOf(end) != 0x1a) {
        end = Tuple::MakeLabel(newlabel());
        Tuple::InsertAfter(t, end);
    }
    Tuple *compare = Tuple::MakeTmpCompare(0x53d, operand->type, operand, constant, Tuple::InsertBefore, other);
    Tuple *branch = Tuple::MakeBranch(0x546, 2, other, compare->dst, compare, Tuple::InsertAfter, compare);
    PogoAnnotateValueBranch(branch, total - count, count);
    Tuple *copy = Tuple::Copy(t, PoolZero);
    copy->probe = 0;
    Tuple::InsertAfter(branch, copy);
    Tuple::ReplaceSrc(copy, second ? copy->src->next : copy->src, constant);
    if (t->opcode == 0x536) {
        // a division that gives quotient and remainder: one instruction for each
        copy->opcode = MapOpcode(0x534);
        Tuple::InsertAfter(copy, Tuple::Copy(copy, PoolZero));
        Tuple::RemoveDst(copy, copy->dst->next);
        OptInstrExpr(copy);
        copy = copy->next;
        copy->opcode = MapOpcode(0x535);
        Tuple::RemoveDst(copy, copy->dst);
        Tuple::ReplaceSrc(copy, second ? copy->src->next : copy->src, constant);
    }
    OptInstrExpr(copy);
    Tuple::MakeBranch(0x547, 0, end, 0, 0, Tuple::InsertBefore, other);
    PogoWriteLog(g_1003d0a0, Block()->fileLine, second, value, count, total);
}

// @ 0x1021ad20 open other: the original analyses a virtual-call probe and its target tuple
void __fastcall PogoAnalyzeVCallProbe(tagFUNC *func, Tuple *t)
{
    (void)func; (void)t;
}

// @ 0x1021c270 open other: the original expands all switch probes of a function with an ebp frame
void __fastcall PogoSwExpandSwitches(tagFUNC *func)
{
    (void)func;
}

// @ 0x1021cde0 open other: the original builds a case tree from a templated profile with a 1796-byte body
casenode_st *__fastcall PogoSwUseTemplatedProfileInfo(tagPOGOVALUEPROBE *probe, Tuple *t)
{
    (void)probe; (void)t;
    return 0;
}
