// misc.obj: MscCxxGetSDMUSrc; ehexcept.obj: EhGenFunclet; mod.obj: ModMarkSymAsReferenced.
#include "mod.h"
#include "tuple.h"
#include "accessors.h"
CHECKED_READ(field_18)

// The symbol as this code reads it (the offsets of src/include/internal.h, whose field_18 is an int).
struct tagSYM {
    int field_0;
    int field_4;
    union { int field_8; unsigned char byte_8; };
    int field_c;
    int field_10;
    int field_14;
    Tuple *field_18;                    // heads a list of tuples
};

Tuple *__fastcall SduReplicateDeftree(Tuple *def, Tuple *src, Tuple **first, Tuple **last);

// Whether the tuple names a symbol (kinds 1 and 2). By value, so that the mask is an `and`.
static __forceinline int SymMask(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x101a4350 forced 0,9,10,18,19,1,2,3,4,7,8,11,12,13,17,14,15,16/5,6; frame align pad; reg _first$1 edx; order 0 9 < 8
Tuple *__fastcall MscCxxGetSDMUSrc(Tuple *t, Tuple *where)
{
    if (t->kind == 6) {
        Tuple *u = t->src;
        if (!u || (SymMask(u) && u->sym->field_18)) {
            Tuple *v = t->dst;
            if (!v || (SymMask(v) && v->sym->field_18)) {
                Tuple *tmp = Tuple::MakeTmpVar(t->type);
                Tuple::MakeUnary(0x510, t->type, tmp, t, Tuple::InsertBefore, where);
                return tmp;
            }
        }
    }
    if (SymMask(t) && t->sym->field_18) {
        Tuple *first, *last;
        Tuple *src = Read_field_18(t->sym);
        Tuple *def = src->dst;
        Tuple *copy = SduReplicateDeftree(def, src, &first, &last);
        if (((1u << copy->kind) & 6) && copy->sym->byte_8 == 3 && !copy->sym->field_18
            && first == last && first->opcode == 0x510) {
            Tuple::InsertListAfter(src, first, 0);
            return copy;
        }
        Tuple::FreeList(first);
        return 0;
    }
    return t;
}

// ---------------------------------------------------------------------------------------------------
// ehexcept.obj: EhGenFunclet

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled {
public:
    T value;
    __forceinline operator T() const { return value; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

// The thread's block of compiler state (only what this function reads), at offset 0 of the block.
struct EhThreadState {
    char pad_0[0xdcb0];
    int field_dcb0;                     // 0xdcb0
    char pad_dcb4[0xdcbc - 0xdcb4];
    int field_dcbc;                     // 0xdcbc
    char pad_dcc0[0xdcf4 - 0xdcc0];
    int field_dcf4;                     // 0xdcf4
    char pad_dcf8[0xdd00 - 0xdcf8];
    int field_dd00;                     // 0xdd00
    char pad_dd04[0xdd44 - 0xdd04];
    int field_dd44;                     // 0xdd44
    char pad_dd48[0x123f4 - 0xdd48];
    int field_123f4;                    // 0x123f4
};
extern __declspec(thread) EhThreadState tls_0;

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                       // 0x1c
};
struct tagBLOCKS {
    tagBLOCK *head;
};
struct tagFUNC {
    char field_0[8];
    tagBLOCKS *blocks;                  // 0x08
    char field_c[0xe4 - 0xc];
    unsigned field_e4;                  // 0xe4
};

// What t->field_3c points at: two owners, each with a function at 0x30/0x34.
struct EhOwner {
    char field_0[0x30];
    tagFUNC *field_30;
    tagFUNC *field_34;
};
struct EhChain {
    EhOwner *field_0;
    EhOwner *field_4;
};

int __fastcall EhMdGenFunclet(Tuple *t);
void __fastcall MscSetSkipLinenumber(tagFUNC *func);
void __fastcall MscRemoveDeadArguments(tagFUNC *func);
void __fastcall MscConvertVolatileOps(tagFUNC *func);
void __fastcall WvmFuncInit(tagFUNC *func);
void __fastcall WvmCanon(tagFUNC *func);
void __fastcall WvmTypeTmps(tagFUNC *func);
void __fastcall WvmLower(tagFUNC *func);
void __fastcall WvmCalculateStackLevels(tagFUNC *func);
void __fastcall Lower(tagFUNC *func);
void __fastcall EhgColor(tagFUNC *func);
enum FG_MERGE_ENUM { FG_MERGE_0 = 0 };
void __fastcall FgDoLateFlowOpts(tagFUNC *func, FG_MERGE_ENUM merge);
void __fastcall LoFinalLower(tagFUNC *func);

// @ 0x100988b0 forced 0,1,20,2,4,6,7,8,9,10,11,12,19,3,5/13,14,15,16,17,18; frame align pad
int __fastcall EhGenFunclet(Tuple *t)
{
    if (tls_0.field_123f4 == 0) {
        int saved = tls_0.field_dd44;
        int result = EhMdGenFunclet(t);
        tls_0.field_dd44 = saved;
        return result;
    }
    tagFUNC *func;
    if (t->opcode == 0x57e) {
        func = ((EhChain *)t->field_3c)->field_0->field_30;
        MscSetSkipLinenumber(func);
        Tuple::SetLinenumbers(func->blocks->head->first, 0);
    } else {
        tls_0.field_dcb0 = 0;
        tls_0.field_dcbc = 0;
        func = ((EhChain *)t->field_3c)->field_4->field_34;
        if (func->field_e4 & 0x100000)
            return 0;
        func->field_e4 |= 0x100000;
        func = ((EhChain *)t->field_3c)->field_4->field_34;
    }
    if (!NoCodeGenPass)
        MscRemoveDeadArguments(func);
    int saved = tls_0.field_dd44;
    MscConvertVolatileOps(func);
    tls_0.field_dd44 = 1;
    if (tls_0.field_123f4) {
        WvmFuncInit(func);
        WvmCanon(func);
        WvmTypeTmps(func);
        WvmLower(func);
        if (!NoCodeGenPass)
            WvmCalculateStackLevels(func);
        tls_0.field_dd44 = saved;
        return 1;
    } else if (!NoCodeGenPass) {
        int old = tls_0.field_dcf4 && !FWvmSafe;
        tls_0.field_dd00 = 1;
        tls_0.field_dcf4 = 0;
        Lower(func);
        tls_0.field_dd00 = !old;
        tls_0.field_dcf4 = old;
        EhgColor(func);
        FgDoLateFlowOpts(func, FG_MERGE_0);
        LoFinalLower(func);
    }
    tls_0.field_dd44 = saved;
    return 1;
}

// ---------------------------------------------------------------------------------------------------
// mod.obj: ModMarkSymAsReferenced

class ValidateNoWorkerAccess;
struct tagSYMKEYLIST;
struct tagSYMLISTOFKEYS {
    tagSYMLISTOFKEYS *next;              // 0x00
    tagSYMKEYLIST *keys;                // 0x04
    tagSYMBOL *symbol;                  // 0x08
};
extern AccessControlled<tagSYMLISTOFKEYS *, ValidateNoWorkerAccess> InitRefList;

int __fastcall to_be_emitted(tagSYMBOL *sym, int flag);
int __fastcall SSMarkIsInstantiate(tagSYMBOL *sym);
void __fastcall ModMarkExtEntryReferenced(tagSYMBOL *sym, int flag);
void __fastcall ModMarkSymKeyListAsReferenced(tagSYMKEYLIST *keys);
void __fastcall ModMarkWeakEntryReferenced(tagSYMBOL *sym, int flag);

int __fastcall ModMarkSymAsReferenced(tagSYMBOL *sym, int flag);

