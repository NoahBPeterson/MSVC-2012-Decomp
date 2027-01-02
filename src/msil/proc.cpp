// build: ltcg /Ob1
// Read a managed procedure into a flow graph.
// TupleType's constructor from base and size is only __inline here.
#define TUPLETYPE_MAKE
#include "module.h"
#include "context.h"
#include "fesymbol.h"
#include "func.h"
#include "symbol.h"
#include "tuple.h"
struct tagCORSIG;
struct COMLINEINFO;
struct tagCOMEHMARKER;
struct MethodInfo { char pad[0x10]; unsigned long token; };
static __forceinline unsigned KindOfSymbol(tagSYMBOL *sym) { unsigned kind = sym->typeInfo & 31; __assume(kind <= 31); return kind; }
static __forceinline short FormalCount(tagSYMBOL *sym) { return (short)sym->formals; }
static __forceinline unsigned long TokenOf(tagSYMBOL *sym) { return ((MethodInfo *)sym->tokens)->token; }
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
struct Options { char pad[0x398]; unsigned char flags; };
enum TyBaseType { TY_INT = 1 };
enum TyFEAlign { TY_DEFAULT = 0 };
static __forceinline unsigned short SizeOfType(const TupleType *type)
{
    unsigned short size = type->bits & 0xfff;
    __assume(size <= 0xfff);
    return size;
}

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> NewMainSsr;
char *getmem(unsigned, unsigned);
void IMetaGetFuncData(tagCILMETASCOPE *, void *, unsigned long, unsigned **, unsigned **,
                      tagCORSIG ***, unsigned **, unsigned **, tagCORSIG ***, unsigned *,
                      unsigned char **, unsigned *, int *, unsigned *, void **, int);
void IMetaExtractDebugInfo(tagCILMETASCOPE *, unsigned long, COMLINEINFO **, unsigned *, char ***, unsigned, int);
unsigned MSILBuildLocalSyms(tagFUNC *, unsigned *, unsigned *, tagCORSIG **, int, int, char **);

void LinResetInfo();
void FgBuildNullFlowGraph(tagFUNC *, Tuple *, Tuple *, int);

static __forceinline void AppendFormal(tagFUNC *func, int index, Tuple *entry, Tuple *&last)
{
    Tuple *arg = Tuple::MakeUserVar(func->args[index]);
    if (KindOfSymbol(func->args[index]) == 12) {
        arg->sym->gcFlags |= 0x40;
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
    out[0] = &tlsContext;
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
    Tuple *t = ((Blocks *)func->blocks)->first->first;
    for (; t; t = t->next)
        if ((t->flags & 1) || t->kind == 0x1a)
            return t;
    return t;
}

// @ 0x101ffbc0 forced frame align on; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; conv ?IMetaGetFuncData@@YIXPAUtagCILMETASCOPE@@PAXKPAPAI2PAPAPAUtagCORSIG@@223PAIPAPAE4PAH4PAPAXH@Z dead=15; conv ?IMetaExtractDebugInfo@@YIXPAUtagCILMETASCOPE@@KPAPAUCOMLINEINFO@@PAIPAPAPADIH@Z dead=6; prio n last; prio func 68; reg func ebx; cjoin exit localSizes; cjoin label localTypes; cjoin a localTypes; slot @37 -24; conv ?MakeIntrinsic@Tuple@@SIPAV1@KVTupleType@@PAV1@1111GP6IX11@Z1@Z dead=0
tagFUNC *MSILReadProc(tagMOD *mod, tagSYMBOL *sym)
{
    int newMain = sym == NewMainSsr.value;
    tlsContext.hasPragma = 0;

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
        IMetaGetFuncData(&mod->scope, (void *)sym->assignedID, TokenOf(sym),
                         &argTypes, &argSizes, &argSigs, &localTypes, &localSizes, &localSigs,
                         &localsCount, &bytes, &count, &initFlag, &markerCount, &eh, 0);
        IMetaExtractDebugInfo(&mod->scope, TokenOf(sym), &lineData, &linesCount, &localNames, localsCount, 0);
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
    tlsContext.tls_dcd0 = func;
    func->symbol = sym;
    func->symtab = (tagSYMTAB *)getmem(0, 0x1000);
    func->e8_14 = init;
    Scope *args, *locals;
    if (mod->flags & 0x1000) {
        Scope *root = (Scope *)getmem(0, sizeof(Scope));
        args = (Scope *)getmem(0, sizeof(Scope));
        locals = (Scope *)getmem(0, sizeof(Scope));
        args->kind = 1;
        locals->kind = 2;
        root->next = args;
        args->next = locals;
        func->scopes = (tagLOCBLK *)root;
    } else {
        args = 0;
        locals = 0;
    }
    if (!newMain) {
        localSize = MSILBuildLocalSyms(func, localTypes, localSizes, localSigs, nLocals, 1, names);
        MSILBuildLocalSyms(func, argTypes, argSizes, argSigs, FormalCount(sym), 0, 0);
    }
    ((unsigned &)tlsContext.tls_dcac) = 1;
    tlsContext.sourceLine = 0;
    tlsContext.line = 0;
    LinResetInfo();
    func->lineBase = 0;
    tlsContext.tls_dcb8 = 0;
    Tuple *first = Tuple::MakeBlock();
    Tuple *end = Tuple::MakeBlock();
    Tuple::InsertListAfter(first, end, 0);
    FgBuildNullFlowGraph(func, first, end, 3);
    Tuple *entry = Tuple::MakeEntry(func);
    Tuple::InsertAfter(first, entry);
    Tuple *exit = Tuple::MakeExit(func);
    Tuple::InsertBefore(end, exit);
    if (FormalCount(sym) > 0) {
        Tuple *last = 0;
        if ((sym->flags & 0x1c) == 12 && !(((Options *)tlsContext.module)->flags & 2)) {
            for (int i = FormalCount(sym) - 1; i >= 0; --i)
                AppendFormal(func, i, entry, last);
        } else {
            for (int i = 0; i < FormalCount(sym); ++i)
                AppendFormal(func, i, entry, last);
        }
        if (args) {
            SymList *list = 0;
            for (int a = 0; a < FormalCount(sym); ++a) {
                SymList *node = (SymList *)getmem(0, sizeof(SymList));
                node->symbol = func->args[a];
                node->next = list;
                list = node;
            }
            args->symbols = list;
        }
    }
    ((TupleType &)tlsContext.pointerType) = g_103fa1ac;
    ((TupleType &)tlsContext.pointerType) = TupleType(TY_INT, SizeOfType(&(TupleType &)tlsContext.pointerType));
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
    beginScope->symbols = (tagSYMLIST *)list;
    Tuple::InsertAfter(entry, beginScope);
    if (locals) {
        beginScope->args = (Tuple *)locals;
        locals->symbols = list;
    }
    Tuple *endScope = Tuple::MakePragma(0x599);
    endScope->symbols = (tagSYMLIST *)list;
    Tuple::InsertBefore(label, endScope);
    endScope->args = (Tuple *)locals;

    if (tlsContext.tls_12400 && init && nLocals) {
        tlsContext.line = 0;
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
                                                     Tuple::MakeIntConst(g_103fa184, SizeOfType(&ty)),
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
        tlsContext.tls_dd00 = 1;
        tlsContext.optimizing = 0;
        tlsContext.tls_dcf8 = 0;
    } else if (!(func->flags3 & 2) && !(func->flags & 0x4800000)) {
        tlsContext.tls_dd00 = 0;
        tlsContext.optimizing = 1;
        tlsContext.tls_dcf8 = 1;
    } else {
        tlsContext.tls_dd00 = 1;
        tlsContext.optimizing = 0;
        tlsContext.tls_dcf8 = 0;
    }
    if (!MSILOptSize.value)
        tlsContext.favorSpeed = 1;
    else
        tlsContext.favorSpeed = 0;
    if (localSize > 40000 || func->bit16)
        tlsContext.tls_dcf8 = 0;
    tlsContext.optimizeG = 1;
    func->bits |= 0x11080;
    if (tlsContext.hasPragma)
        MSILReorderEh(func);
    return func;
}
