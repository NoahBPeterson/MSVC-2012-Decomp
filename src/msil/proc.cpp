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
    short formalCount;                                 // 0x62
    void *field_64;                                    // 0x64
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
        struct { unsigned : 14; unsigned initLocals : 1; };
    };
    char pad_ec[0x20];
};
struct Options { char pad[0x398]; unsigned char flags; };
struct ProcState {
    char pad[0x850];
    Options *options;
    char pad_854[0xdca0 - 0x854];
    unsigned type;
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
extern __declspec(thread) ProcState tls_0;
extern tagSYMBOL *NewMainSsr;
char *getmem(unsigned, unsigned);
void IMetaGetFuncData(tagCILMETASCOPE *, void *, unsigned long, unsigned **, unsigned **,
                      tagCORSIG ***, unsigned **, unsigned **, tagCORSIG ***, unsigned *,
                      unsigned char **, unsigned *, int *, unsigned *, void **, int);
void IMetaExtractDebugInfo(tagCILMETASCOPE *, unsigned long, COMLINEINFO **, unsigned *, char ***, unsigned, int);
unsigned MSILBuildLocalSyms(tagFUNC *, unsigned *, unsigned *, tagCORSIG **, int, int, char **);

enum TyBaseType { TY_INT = 1 };
enum TyFEAlign { TY_DEFAULT = 0 };
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &t) : bits(t.bits) {}
    void Init(TyBaseType, unsigned short, TyFEAlign);
};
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
    if ((func->args[index]->type & 31) == 12) {
        arg->sym->flags |= 0x40;
        arg->set_isGcPtrRef(1);
    }
    arg->flags2 |= 0x40;
    if (last)
        last->next = arg;
    else
        entry->args = arg;
    last = arg;
}

extern TupleType g_103fa1ac;
extern tagSYMBOL *g_103fa164;
tagSYMBOL *funcnewlabel(tagFUNC *);
void MSILBytesToTuples(tagCILMETASCOPE *, tagFUNC *, unsigned char *, unsigned,
                       unsigned long, tagCOMEHMARKER *, COMLINEINFO *, unsigned);

extern TupleType g_103fa180, g_103fa184;
extern s_realt Flzero;
extern int MSILOptSize, MSILOptSpeed;
tagSYM *SSGetBESym(tagSYMBOL *);
void MSILReorderEh(tagFUNC *);

// @ 0x101ffbc0 open 89% frame: aligned frame, metadata output slots and list iterators differ
tagFUNC *MSILReadProc(tagMOD *mod, tagSYMBOL *sym)
{
    bool newMain = sym == NewMainSsr;
    tls_0.reorderEh = 0;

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
        IMetaGetFuncData(&mod->scope, sym->field_64, sym->method->token,
                         &argTypes, &argSizes, &argSigs, &localTypes, &localSizes, &localSigs,
                         &localsCount, &bytes, &count, &initFlag, &markerCount, &eh, 0);
        nLocals = localsCount;
        IMetaExtractDebugInfo(&mod->scope, sym->method->token, &lineData, &linesCount, &localNames, nLocals, 0);
        markers = eh;
        nMarkers = markerCount;
        init = initFlag;
        names = localNames;
        nLines = linesCount;
        lines = lineData;
    } else {
        init = 0;
        nLocals = nMarkers = localSize = nLines = 0;
        markers = 0;
        names = 0;
        lines = 0;
    }
    tagFUNC *func = (tagFUNC *)getmem(0, sizeof(tagFUNC));
    tls_0.func = func;
    func->symbol = sym;
    func->field_18 = getmem(0, 0x1000);
    func->initLocals = init;
    Scope *args = 0, *locals = 0;
    if (mod->flags & 0x1000) {
        Scope *root = (Scope *)getmem(0, sizeof(Scope));
        args = (Scope *)getmem(0, sizeof(Scope));
        locals = (Scope *)getmem(0, sizeof(Scope));
        args->kind = 1;
        locals->kind = 2;
        root->next = args;
        args->next = locals;
        func->scopes = root;
    }
    if (!newMain) {
        localSize = MSILBuildLocalSyms(func, localTypes, localSizes, localSigs, nLocals, 1, names);
        MSILBuildLocalSyms(func, argTypes, argSizes, argSigs, sym->formalCount, 0, 0);
    }
    tls_0.field_dcac = 1;
    tls_0.lineBase = 0;
    tls_0.line = 0;
    LinResetInfo();
    func->lineBase = 0;
    tls_0.field_dcb8 = 0;
    Tuple *first = Tuple::MakeBlock();
    Tuple *end = Tuple::MakeBlock();
    Tuple::InsertListAfter(first, end, 0);
    FgBuildNullFlowGraph(func, first, end, 3);
    Tuple *entry = Tuple::MakeEntry(func);
    Tuple::InsertAfter(first, entry);
    Tuple *exit = Tuple::MakeExit(func);
    Tuple::InsertBefore(end, exit);
    if (sym->formalCount > 0) {
        Tuple *last = 0;
        if ((sym->flags & 0x1c) == 12 && !(tls_0.options->flags & 2)) {
            for (int i = sym->formalCount - 1; i >= 0; --i)
                AppendFormal(func, i, entry, last);
        } else {
            for (int i = 0; i < sym->formalCount; ++i)
                AppendFormal(func, i, entry, last);
        }
        if (args) {
            SymList *list = 0;
            for (int i = 0; i < sym->formalCount; ++i) {
                SymList *node = (SymList *)getmem(0, sizeof(SymList));
                node->symbol = func->args[i];
                node->next = list;
                list = node;
            }
            args->symbols = list;
        }
    }
    tls_0.type = g_103fa1ac.bits;
    {
        TupleType intType;
        intType.Init(TY_INT, tls_0.type & 0xfff, TY_DEFAULT);
        tls_0.type = intType.bits;
    }
    tagSYMBOL *labelSym = funcnewlabel(func);
    Tuple *label = Tuple::MakeLabel(labelSym);
    Tuple::InsertBefore(exit, label);
    if (!newMain)
        MSILBytesToTuples(&mod->scope, func, bytes, count, nMarkers, (tagCOMEHMARKER *)markers, lines, nLines);
    else
        Tuple::MakeBranch(0x547, 0, Tuple::MakeCodeAddr(0x505, g_103fa164), 0, 0, Tuple::InsertBefore, exit);

    SymList *list = 0;
    unsigned i = 0;
    while (i < nLocals) {
        SymList *node = (SymList *)getmem(0, sizeof(SymList));
        node->next = list;
        node->symbol = func->locals[i++];
        list = node;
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

    if (tls_0.field_12400 && init && nLocals) {
        tls_0.line = 0;
        Tuple *where = func->blocks->first->first;
        while (where && !(where->flags & 1) && where->kind != 0x1a)
            where = where->next;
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
                                                     Tuple::MakeIntConst(g_103fa184, (unsigned short)(ty.bits & 0xfff)),
                                                     Tuple::InsertBefore, where);
                    Tuple::MakeIntrinsic(0, g_103fa180, 0, addr->dst, zero->dst, len->dst, 0, 0xad,
                                         Tuple::InsertBefore, where);
                } else {
                    Tuple *zero;
                    if (kind == 5)
                        zero = Tuple::MakeFloatConst(ty, &Flzero);
                    else
                        zero = Tuple::MakeIntConst(ty, 0);
                    Tuple::MakeUnary(0x510, ty, Tuple::MakeSym(0x4fc, ty, local), zero, Tuple::InsertBefore, where);
                }
            }
        }
    }
    if ((!MSILOptSize && !MSILOptSpeed) || (func->flags3 & 2) || (func->flags2 & 0x4800000)) {
        tls_0.field_dd00 = 1;
        tls_0.field_dcf4 = 0;
        tls_0.field_dcf8 = 0;
    } else {
        tls_0.field_dd00 = 0;
        tls_0.field_dcf4 = 1;
        tls_0.field_dcf8 = 1;
    }
    if (MSILOptSize)
        tls_0.field_dd08 = 0;
    else
        tls_0.field_dd08 = 1;
    if (localSize > 40000 || (func->flags3 & 0x10000))
        tls_0.field_dcf8 = 0;
    tls_0.field_dd04 = 1;
    func->flags |= 0x11080;
    if (tls_0.reorderEh)
        MSILReorderEh(func);
    return func;
}
