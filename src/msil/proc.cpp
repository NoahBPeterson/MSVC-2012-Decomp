// build: ltcg /Ob1
// Read a managed procedure into a flow graph.
struct tagCILMETASCOPE { void *image; };
struct tagMOD {
    char pad[0x2f4];
    tagCILMETASCOPE scope;
    char pad_2f8[0x394 - 0x2f8];
    unsigned flags;                                    // 0x394
};
struct tagCORSIG;
struct COMLINEINFO;
struct tagCOMEHMARKER;
struct MethodInfo { char pad[0x10]; unsigned long token; };
#pragma pack(push, 1)
struct tagSYMBOL {
    char pad[0x20];
    unsigned flags;
    char pad_24[0x17];
    unsigned type;                                     // 0x3b
    char pad_3f[0x15];
    MethodInfo *method;                                // 0x54
    char pad_58[10];
    unsigned short formals;                            // 0x62
    void *field_64;                                    // 0x64
    unsigned Kind() { unsigned kind = type & 31; __assume(kind <= 31); return kind; }
    short FormalCount() { return (short)formals; }
    unsigned long Token() { return method->token; }
};
#pragma pack(pop)
class Tuple;
struct Block { char pad[0x1c]; Tuple *first; };
struct Blocks { Block *first, *last; };
struct SymList { SymList *next; tagSYMBOL *symbol; };
struct Scope {
    unsigned short kind;
    short field_2;
    SymList *symbols;
    int field_8;
    Scope *next;                                       // 0xc
    char pad[8];
};
struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    Blocks *blocks;
    char pad_c[12];
    char *field_18;                                    // 0x18
    int field_1c;
    unsigned flags;
    int field_24;
    Scope *scopes;                                     // 0x28
    char pad_2c[0x1c];
    unsigned lineBase;
    char pad_4c[0x88];
    tagSYMBOL **locals, **args;                        // 0xd4, 0xd8
    char pad_dc[8];
    unsigned flags2;                                   // 0xe4
    union {
        unsigned flags3;
        struct { unsigned : 14; unsigned initLocals : 1, : 1, bit16 : 1; };
    };
    char pad_ec[0x20];
};
struct Options { char pad[0x398]; unsigned char flags; };
enum TyBaseType { TY_INT = 1 };
enum TyFEAlign { TY_DEFAULT = 0 };
class TupleType {
    void Init(TyBaseType, unsigned short, TyFEAlign);
public:
    unsigned bits;
    TupleType() {}
    TupleType(TyBaseType base, unsigned short size) { Init(base, size, TY_DEFAULT); }
    unsigned short Size() const { unsigned short size = bits & 0xfff; __assume(size <= 0xfff); return size; }
    TupleType(const TupleType &t) : bits(t.bits) {}
};
// The thread block from the offset at which the link places this one variable.
struct ProcState {
    char pad[0x850 - 0x240];
    Options *options;
    char pad_854[0xdca0 - 0x854];
    TupleType type;
    int field_dca4, field_dca8;
    unsigned field_dcac, lineBase, field_dcb4, field_dcb8, line;
    char pad_dcc0[0x10];
    tagFUNC *func;
    char pad_dcd4[0x20];
    int field_dcf4, field_dcf8, field_dcfc, field_dd00, field_dd04, field_dd08;
    char pad_dd0c[0x12400 - 0xdd0c];
    int field_12400;
    char pad_12404[0x129b4 - 0x12404];
    int reorderEh;
};
extern __declspec(thread) ProcState tls_240;
class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> NewMainSsr;
char *getmem(unsigned, unsigned);
void IMetaGetFuncData(tagCILMETASCOPE *, void *, unsigned long, unsigned **, unsigned **,
                      tagCORSIG ***, unsigned **, unsigned **, tagCORSIG ***, unsigned *,
                      unsigned char **, unsigned *, int *, unsigned *, void **, int);
void IMetaExtractDebugInfo(tagCILMETASCOPE *, unsigned long, COMLINEINFO **, unsigned *, char ***, unsigned, int);
unsigned MSILBuildLocalSyms(tagFUNC *, unsigned *, unsigned *, tagCORSIG **, int, int, char **);

struct tagSYM { TupleType type; char pad[6]; unsigned char flags; };
typedef void (__fastcall *Insert)(Tuple *, Tuple *);
class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind, flags;
    char pad_e[2];
    TupleType type;
    int field_14;
    Tuple *prev;
    unsigned flags2;
    int field_20;
    tagSYM *sym;
    SymList *symbols;
    union { Tuple *args; Scope *scope; };
    Tuple *src, *dst;
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeFloatConst(TupleType, struct s_realt *);
    static Tuple *MakeSym(unsigned long, TupleType, tagSYM *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeDataAddr(unsigned long, tagSYM *);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, Insert, Tuple *);
    static Tuple *MakeIntrinsic(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, Tuple *,
                                unsigned short, Insert, Tuple *);
    static Tuple *MakeLabel(tagSYMBOL *);
    static Tuple *MakeCodeAddr(unsigned long, tagSYMBOL *);
    static Tuple *MakeBranch(unsigned long, unsigned char, Tuple *, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakePragma(unsigned long);
    static Tuple *MakeBlock();
    static void InsertListAfter(Tuple *, Tuple *, Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
    static Tuple *MakeEntry(tagFUNC *);
    static Tuple *MakeExit(tagFUNC *);
    static Tuple *MakeUserVar(tagSYMBOL *);
    void set_isGcPtrRef(unsigned char);
};
void LinResetInfo();
void FgBuildNullFlowGraph(tagFUNC *, Tuple *, Tuple *, int);

static __forceinline void AppendFormal(tagFUNC *func, int index, Tuple *entry, Tuple *&last)
{
    Tuple *arg = Tuple::MakeUserVar(func->args[index]);
    if (func->args[index]->Kind() == 12) {
        arg->sym->flags |= 0x40;
        arg->set_isGcPtrRef(1);
    }
    arg->flags2 |= 0x40;
    if (!last)
        entry->args = arg;
    else
        last->next = arg;
    last = arg;
}

extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> g_103fa164;
tagSYMBOL *funcnewlabel(tagFUNC *);
void MSILBytesToTuples(tagCILMETASCOPE *, tagFUNC *, unsigned char *, unsigned,
                       unsigned long, tagCOMEHMARKER *, COMLINEINFO *, unsigned);

extern TupleType g_103fa180, g_103fa184;
extern s_realt Flzero;
extern AccessControlled<int, ValidateNoWorkerWrite> MSILOptSize, MSILOptSpeed;
tagSYM *SSGetBESym(tagSYMBOL *);
void MSILReorderEh(tagFUNC *);

extern TupleType g_103fa1ac;
// Not a function of the original: it stands in for the other modules, some of which take the address of these
// variables. The link then keeps a store to them before a later access through a pointer, as the original does.
void ShareState(void **out)
{
    out[0] = &tls_240;
    out[1] = &g_103fa1ac;
}

// Stand-ins for the two readers in imeta.obj. The link sees from their bodies that they do not keep the addresses of
// the locals they get, so those share stack slots with later values, and that they ignore their last argument.
__declspec(noinline) void IMetaGetFuncData(tagCILMETASCOPE *scope, void *body, unsigned long token,
        unsigned **argTypes, unsigned **argSizes, tagCORSIG ***argSigs,
        unsigned **localTypes, unsigned **localSizes, tagCORSIG ***localSigs, unsigned *nLocals,
        unsigned char **bytes, unsigned *count, int *init, unsigned *nMarkers, void **markers, int)
{
    char *data = getmem((unsigned)scope->image, token);
    *argTypes = (unsigned *)data;
    *argSizes = (unsigned *)data + 1;
    *argSigs = (tagCORSIG **)data + 2;
    *localTypes = (unsigned *)data + 3;
    *localSizes = (unsigned *)data + 4;
    *localSigs = (tagCORSIG **)data + 5;
    *nLocals = data[0];
    *bytes = (unsigned char *)body;
    *count = data[1];
    *init = data[2];
    *nMarkers = data[3];
    *markers = data + 6;
}
__declspec(noinline) void IMetaExtractDebugInfo(tagCILMETASCOPE *scope, unsigned long token, COMLINEINFO **lines,
                                                unsigned *nLines, char ***names, unsigned nLocals, int)
{
    char *data = getmem((unsigned)scope->image, token);
    *lines = (COMLINEINFO *)data;
    *nLines = data[0];
    *names = (char **)getmem(0, nLocals);
}

static __forceinline Tuple *FirstCode(tagFUNC *func)
{
    Tuple *t = func->blocks->first->first;
    for (; t; t = t->next)
        if ((t->flags & 1) || t->kind == 0x1a)
            return t;
    return t;
}

// @ 0x101ffbc0 forced frame align on; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; conv ?IMetaGetFuncData@@YIXPAUtagCILMETASCOPE@@PAXKPAPAI2PAPAPAUtagCORSIG@@223PAIPAPAE4PAH4PAPAXH@Z dead=15; conv ?IMetaExtractDebugInfo@@YIXPAUtagCILMETASCOPE@@KPAPAUCOMLINEINFO@@PAIPAPAPADIH@Z dead=6; prio n last; prio func 68; reg func ebx; cjoin exit localSizes; cjoin label localTypes; cjoin a localTypes; slot @37 -24; conv ?MakeIntrinsic@Tuple@@SIPAV1@KVTupleType@@PAV1@1111GP6IX11@Z1@Z dead=0
tagFUNC *MSILReadProc(tagMOD *mod, tagSYMBOL *sym)
{
    int newMain = sym == NewMainSsr.value;
    tls_240.reorderEh = 0;

    unsigned *argTypes, *argSizes, *localTypes, *localSizes;
    tagCORSIG **argSigs, **localSigs;
    unsigned char *bytes;
    unsigned count, nLocals, nLines, nMarkers, localSize;
    int init;
    void *markers;
    COMLINEINFO *lines;
    char **names;
    if (!newMain) {
        unsigned localsCount, linesCount, markerCount;
        int initFlag;
        void *eh;
        COMLINEINFO *lineData;
        char **localNames;
        IMetaGetFuncData(&mod->scope, sym->field_64, sym->Token(),
                         &argTypes, &argSizes, &argSigs, &localTypes, &localSizes, &localSigs,
                         &localsCount, &bytes, &count, &initFlag, &markerCount, &eh, 0);
        IMetaExtractDebugInfo(&mod->scope, sym->Token(), &lineData, &linesCount, &localNames, localsCount, 0);
        nLocals = localsCount;
        markers = eh;
        nMarkers = markerCount;
        init = initFlag;
        names = localNames;
        nLines = linesCount;
        lines = lineData;
    } else {
        init = 0;
        nLocals = 0;
        nMarkers = 0;
        markers = 0;
        localSize = 0;
        nLines = 0;
        names = 0;
        lines = 0;
    }
    tagFUNC *func = (tagFUNC *)getmem(0, sizeof(tagFUNC));
    tls_240.func = func;
    func->symbol = sym;
    func->field_18 = getmem(0, 0x1000);
    func->initLocals = init;
    Scope *args, *locals;
    if (mod->flags & 0x1000) {
        Scope *root = (Scope *)getmem(0, sizeof(Scope));
        args = (Scope *)getmem(0, sizeof(Scope));
        locals = (Scope *)getmem(0, sizeof(Scope));
        args->kind = 1;
        locals->kind = 2;
        root->next = args;
        args->next = locals;
        func->scopes = root;
    } else {
        args = 0;
        locals = 0;
    }
    if (!newMain) {
        localSize = MSILBuildLocalSyms(func, localTypes, localSizes, localSigs, nLocals, 1, names);
        MSILBuildLocalSyms(func, argTypes, argSizes, argSigs, sym->FormalCount(), 0, 0);
    }
    tls_240.field_dcac = 1;
    tls_240.lineBase = 0;
    tls_240.line = 0;
    LinResetInfo();
    func->lineBase = 0;
    tls_240.field_dcb8 = 0;
    Tuple *first = Tuple::MakeBlock();
    Tuple *end = Tuple::MakeBlock();
    Tuple::InsertListAfter(first, end, 0);
    FgBuildNullFlowGraph(func, first, end, 3);
    Tuple *entry = Tuple::MakeEntry(func);
    Tuple::InsertAfter(first, entry);
    Tuple *exit = Tuple::MakeExit(func);
    Tuple::InsertBefore(end, exit);
    if (sym->FormalCount() > 0) {
        Tuple *last = 0;
        if ((sym->flags & 0x1c) == 12 && !(tls_240.options->flags & 2)) {
            for (int i = sym->FormalCount() - 1; i >= 0; --i)
                AppendFormal(func, i, entry, last);
        } else {
            for (int i = 0; i < sym->FormalCount(); ++i)
                AppendFormal(func, i, entry, last);
        }
        if (args) {
            SymList *list = 0;
            for (int a = 0; a < sym->FormalCount(); ++a) {
                SymList *node = (SymList *)getmem(0, sizeof(SymList));
                node->symbol = func->args[a];
                node->next = list;
                list = node;
            }
            args->symbols = list;
        }
    }
    tls_240.type = g_103fa1ac;
    tls_240.type = TupleType(TY_INT, tls_240.type.Size());
    tagSYMBOL *labelSym = funcnewlabel(func);
    Tuple *label = Tuple::MakeLabel(labelSym);
    Tuple::InsertBefore(exit, label);
    if (!newMain)
        MSILBytesToTuples(&mod->scope, func, bytes, count, nMarkers, (tagCOMEHMARKER *)markers, lines, nLines);
    else
        Tuple::MakeBranch(0x547, 0, Tuple::MakeCodeAddr(0x505, g_103fa164.value), 0, 0, Tuple::InsertBefore, exit);

    SymList *list = 0;
    for (unsigned n = 0; n < nLocals; ++n) {
        SymList *item = (SymList *)getmem(0, sizeof(SymList));
        item->symbol = func->locals[n];
        item->next = list;
        list = item;
    }
    Tuple *beginScope = Tuple::MakePragma(0x598);
    beginScope->symbols = list;
    Tuple::InsertAfter(entry, beginScope);
    if (locals) {
        beginScope->scope = locals;
        locals->symbols = list;
    }
    Tuple *endScope = Tuple::MakePragma(0x599);
    endScope->symbols = list;
    Tuple::InsertBefore(label, endScope);
    endScope->scope = locals;

    if (tls_240.field_12400 && init && nLocals) {
        tls_240.line = 0;
        Tuple *where = FirstCode(func);
        if (where) {
            for (unsigned i = 0; i < nLocals; ++i) {
                tagSYM *local = SSGetBESym(func->locals[i]);
                if (!local)
                    continue;
                TupleType ty = local->type;
                unsigned kind = (ty.bits >> 12) & 31;
                if (kind == 6 || kind == 7) {
                    Tuple *addr = Tuple::MakeTmpUnary(0x50d, g_103fa184, Tuple::MakeDataAddr(0x4fc, local),
                                                      Tuple::InsertBefore, where);
                    Tuple *zero = Tuple::MakeTmpUnary(0x50d, g_103fa184, Tuple::MakeIntConst(g_103fa184, 0),
                                                      Tuple::InsertBefore, where);
                    Tuple *len = Tuple::MakeTmpUnary(0x50d, g_103fa184,
                                                     Tuple::MakeIntConst(g_103fa184, ty.Size()),
                                                     Tuple::InsertBefore, where);
                    Tuple::MakeIntrinsic(0, g_103fa180, 0, addr->dst, zero->dst, len->dst, 0, 0xad,
                                         Tuple::InsertBefore, where);
                } else {
                    Tuple *zero;
                    if (kind != 5)
                        zero = Tuple::MakeIntConst(ty, 0);
                    else
                        zero = Tuple::MakeFloatConst(ty, &Flzero);
                    Tuple::MakeUnary(0x510, ty, Tuple::MakeSym(0x4fc, ty, local), zero, Tuple::InsertBefore, where);
                }
            }
        }
    }
    if (!MSILOptSize.value && !MSILOptSpeed.value) {
        tls_240.field_dd00 = 1;
        tls_240.field_dcf4 = 0;
        tls_240.field_dcf8 = 0;
    } else if (!(func->flags3 & 2) && !(func->flags2 & 0x4800000)) {
        tls_240.field_dd00 = 0;
        tls_240.field_dcf4 = 1;
        tls_240.field_dcf8 = 1;
    } else {
        tls_240.field_dd00 = 1;
        tls_240.field_dcf4 = 0;
        tls_240.field_dcf8 = 0;
    }
    if (!MSILOptSize.value)
        tls_240.field_dd08 = 1;
    else
        tls_240.field_dd08 = 0;
    if (localSize > 40000 || func->bit16)
        tls_240.field_dcf8 = 0;
    tls_240.field_dd04 = 1;
    func->flags |= 0x11080;
    if (tls_240.reorderEh)
        MSILReorderEh(func);
    return func;
}
