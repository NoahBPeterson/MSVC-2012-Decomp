// OpenMP lowering (omp.obj): parallel. The region becomes a function of its own, and the construct a call of the runtime
// that gets the function's address and the variables it shares.
#include "lowering_b241.h"

tagSYMBOL *OtlRecordOutlineEntry(tagSYMBOL *, char *, int);
tagFUNC *OtlMakeOutlineFunction(tagFUNC *, tagSYMBOL *, tagBLKNEST *, Tuple *, int, int);
void OmpReductionDeadAssign(Tuple *, Tuple *);
void WvmHideAddressOfHandleTypes(Tuple *);
void CiEmitM2NandN2Mentries(tagSYMBOL *);
struct OutlinedFunc {
    OutlinedFunc *next;
    FuncInfo *info;
};
extern __declspec(thread) OutlinedFunc *tls_11568; // the outlined functions
extern __declspec(thread) int tls_dcb0;
extern __declspec(thread) int tls_dcbc;            // the current line

static __forceinline unsigned short LineOf(Tuple *t)
{
    unsigned short line = t->line;
    __assume(t != 0);
    return line;
}

// @ 0x101d8710 forced frame align on; conv ?IMetaGetNewCorsigBuilder@@YIPAUtagCORSIGBUILDER@@KH@Z dead=0,1; conv ?MakeIntrinsic@Tuple@@SIPAV1@KVTupleType@@PAV1@1111GP6IX11@Z1@Z dead=0; conv ?OtlMakeOutlineFunction@@YIPAUtagFUNC@@PAU1@PAUtagSYMBOL@@PAUtagBLKNEST@@PAVTuple@@HH@Z dead=4; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; conv ?WvmGetCorsigFromTupleList@@YIKPAUtagCORSIGBUILDER@@PAVTuple@@E@Z dead=2; prio _next$1 last; reg _next$1 eax
Tuple *OmpDoParallel(tagFUNC *func, Tuple *t)
{
    Tuple *leaf = t->src->next->next;
    Tuple *def = leaf->sym->def;
    int flags = def->src->field_28;
    Tuple *where = def->prev;
    Tuple::RemoveSrc(t, leaf);
    Tuple::Remove(def, 0);
    leaf = t->src->next;
    if (!(flags & 0x40)) {
        SduRemoveNoEffectDef(leaf);
        Tuple::RemoveSrc(t, leaf);
    } else {
        Tuple::UnlinkSrc(t, leaf);
        Tuple::AppendSrc(OmpMakeHelperCall(HelperSerialize, Tuple::InsertAfter, leaf->sym->def), leaf);
    }

    Tuple *first = OmpFindNextInstr(t);
    tagBLKNEST *nest = OtlGetBlkNestNode(first);
    Tuple *end = nest->last;
    Tuple *stop = end->next;
    int hasOmp = 0;
    Tuple *next;
    for (Tuple *p = first; p != stop; p = next) {
        unsigned char kind = p->kind;
        next = p->next;
        if (kind == KindIntrinsic) {
            switch (p->intrinNum) {
            case 0x5fd:
                next = OmpDoParallel(func, p);
                break;
            case 0x602:
                next = OmpDoFlush(p);
                break;
            case 0x604:
                OmpReductionDeadAssign(where, p);
                hasOmp = 1;
                break;
            case 0x5fe: case 0x5ff: case 0x600: case 0x601:
            case 0x605: case 0x606: case 0x607:
                hasOmp = 1;
                break;
            }
        } else if (kind == KindPragma) {
            switch (p->opcode) {
            case 0x5a9: case 0x5aa: case 0x5ab: case 0x5ac: case 0x5ad:
                hasOmp = 1;
                break;
            case 0x5af:
                next = OmpDoCopyIn(p, t);
                break;
            }
        }
    }

    Tuple *after = end->next;
    tagSYMBOL *sym = OtlRecordOutlineEntry(func->sym, "omp", 1);
    tagFUNC *outlined = OtlMakeOutlineFunction(func, sym, nest, t, 0, 0);
    outlined->hasOmp = hasOmp;
    if (tls_123f4) {
        tagCORSIGBUILDER *builder = IMetaGetNewCorsigBuilder(0, 0);
        WvmHideAddressOfHandleTypes(t->src->next);
        unsigned long length = WvmGetCorsigFromTupleList(builder, t->src->next, 0);
        t->helper = OmpLibHelper(HelperFork, 0);
        tagSYMBOL *symbol = OmpGetCallSymbolInfo(HelperFork);
        OmpGetLibHelperMetadata(symbol, HelperFork, length, IMetaGetCorsigFromCorsigBuilder(builder, 0));
        CiEmitM2NandN2Mentries(sym);
        FuncInfo *info = sym->info;
        info->field_b2 = 0;
        OutlinedFunc *entry = (OutlinedFunc *)getmem(0, sizeof(OutlinedFunc));
        entry->info = info;
        entry->next = tls_11568;
        tls_11568 = entry;
        Tuple *address = Tuple::MakeUserAddr(sym);
        Tuple *copy = Tuple::MakeTmpUnary(OpUse, address->type, address, Tuple::InsertBefore, t);
        Tuple *reg = Tuple::MakeTmpReg(copy->type);
        Tuple *entryPoint = Tuple::MakeIntrinsic(0, copy->type, reg, copy->dst, 0, 0, 0, 0xbb1,
                                                 Tuple::InsertListAfter, copy);
        Tuple *use = Tuple::MakeTmpUnary(OpUse, reg->type, reg, Tuple::InsertAfter, entryPoint);
        Tuple::InsertSrc2(t, Tuple::UseLeaf(use->dst));
        reg->sym->def = entryPoint;
        Tuple *target = Tuple::MakeSymSimple(SymMakeUserVar(symbol));
        use = Tuple::MakeTmpUnary(OpUse, target->type, target, Tuple::InsertBefore, t);
        Tuple::AppendSrc(t, Tuple::UseLeaf(use->dst));
    } else {
        tls_dcbc = t->line;
        if (LineOf(t))
            tls_dcb0 = LineOf(t) + func->firstLine;
        Tuple *address = Tuple::MakeUserAddr(sym);
        Tuple *use = Tuple::MakeTmpUnary(OpUse, address->type, address, Tuple::InsertBefore, t);
        Tuple::InsertSrc2(t, Tuple::UseLeaf(use->dst));
    }

    int count = 0;
    for (Tuple *arg = t->src; arg && !(arg->leafFlags & 0x80); arg = arg->next)
        count++;
    count -= 2;
    if (tls_123f4)
        count--;
    OmpAddIntConstArg(t, g_103e81dc, count);
    SduMoveTreeBefore(t, t->src->sym->def);
    Tuple::MakeIntrinsic(0, g_103e81e0, 0, 0, 0, 0, 0, 0x218, Tuple::InsertBefore, t);
    Tuple::MakeIntrinsic(0, g_103e81e0, 0, 0, 0, 0, 0, 0x5f9, Tuple::InsertAfter, t);
    return after;
}
