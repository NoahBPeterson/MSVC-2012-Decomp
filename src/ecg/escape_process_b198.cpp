// build: ltcg /O2 /EHs-c-
// Escape analysis of one function: finds the values that reach code the analysis cannot see and records the class
// types that get out through them, until nothing changes.
#include "pool.h"

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
struct tagCALLGRAPHNODE;
struct tagBV {
    unsigned __int64 *words;
    unsigned char pool;
};
enum tagMEMPOOL { POOL_FUNC = 8 };
struct tagSYMBOL;
struct tagRICHTYPE {
    unsigned id;
    unsigned char kind;
    char field_5[0xb];
    struct tagSIGNATURE *signature;             // of a function type (kind 6)
};
#pragma pack(push, 1)
struct tagSIGNATURE {
    char field_0;
    tagRICHTYPE *thisClass;
};
struct tagSYMBOL {
    char field_0[0x30];
    tagRICHTYPE *type;
    char field_34[7];
    unsigned field_3b_0 : 15;
    unsigned hasOutParameters : 1;
    unsigned field_3b_16 : 16;
    char field_3f[0x19];
    tagCALLGRAPHNODE *node;
};
#pragma pack(pop)
struct Binding {
    int field_0;
    tagSYMBOL *symbol;
    unsigned char kind;
    unsigned char field_9;
};
struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[3];
    Binding *binding;
    char field_10[0x10];
    int number;
};
// What SSA form knows of one definition.
struct SsaDef {
    char field_0[0x14];
    unsigned number;                            // above two flags
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind, flags;
    char field_e[6];
    unsigned number;                            // of the definition, above two flags
    SsaDef *definition;
    char field_1c[8];
    union {
        tagSYM *sym;
        struct { char field_24; unsigned char field_25; };
    };
    tagSYM *reg;
    char field_2c[4];
    Tuple *src, *dst;                           // an address has its base and its index here
    char field_38[0xb];
    unsigned char callFlags;
    char field_44[8];
    unsigned short site;
    static tagSYMBOL *GetCallFeSym(Tuple *);
    static tagSYM *GetSymRef(Tuple *);
    unsigned char get_kind();
    tagSYM *get_reg();
};
struct tagBLOCK {
    tagBLOCK *next;
    char field_4[0x18];
    Tuple *first, *last;
};
struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    struct { tagBLOCK *first; } *blocks;
};
// The two accessors stand here with their bodies: the link has to see that they leave ecx alone (one of the calls in
// IsTrackedBase relies on it).
__declspec(noinline) unsigned char Tuple::get_kind()
{
    return kind;
}
__declspec(noinline) tagSYM *Tuple::get_reg()
{
    return reg;
}
// The thread's state, as far as this function reads it.
struct ThreadState {
    char field_0[0xdcf4];
    int optimizing;                             // 0xdcf4: the function is optimised
    char field_dcf8[0x114c8 - 0xdcf8];
    int field_114c8;
    char field_114cc[0x114dc - 0x114cc];
    unsigned definitionCount;                   // 0x114dc: how many definitions SSA form has
};
__declspec(thread) ThreadState tls_0;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern const unsigned long RegAttrib[];
extern const unsigned __int64 BIT_masks[];
extern tagBV *g_103e7290, *g_103e7294;          // the types that invade and those that escape, over the whole program
namespace TypeSystem {
int DoTypeOptimizations();
int IsPointerToPointerToVoid(tagRICHTYPE *);
}
tagBV *FbvCreate(tagMEMPOOL, unsigned long);
tagBV *BvAllocPbv(tagMEMPOOL);
void SbvOr(tagBV *, tagBV *);
void SbvFree(tagBV *);
void BvFreePbv(tagBV *);
void FbvSetBit(tagBV *, unsigned long);
unsigned char FbvTestBit(tagBV *, unsigned long);
unsigned char FbvTestAndSetBit(tagBV *, unsigned long);
tagBV *ECGGetExternalOutParameters(tagFUNC *);
int ECGInvasionAnalysisIsInvadingCall(Tuple *, tagBV *);
tagRICHTYPE *ECGGetTupleType(Tuple *);
tagRICHTYPE *ECGInvasionAnalysisGetInvadingTypeClosure(tagRICHTYPE *, tagBV *, int);
int ECGIsCopyInstruction(Tuple *);
void ECGAddExternalOutParameter(tagSYMBOL *, int, tagCALLGRAPHNODE *, unsigned short);

// The parts of std::list used below, declared by hand (as in ecgescapeanalysiswalkssauses.cpp): the original has these
// calls out of line.
namespace std {
struct _Iterator_base0 { };
template<class _Ty> struct _List_simple_types { typedef _Ty value_type; };
template<class _Ty, class _Alloc> struct _List_base_types {
    typedef _Ty value_type;
    typedef _Alloc _Alty;
};
template<class _Ty> struct _List_node {
    _List_node *_Next, *_Prev;
    _Ty _Myval;
};
template<class _Val_types> class _List_val {
public:
    typedef _List_node<typename _Val_types::value_type> *_Nodeptr;
};
template<class _Mylist, class _Base = _Iterator_base0> class _List_unchecked_const_iterator : public _Base {
public:
    typedef typename _Mylist::_Nodeptr _Nodeptr;
    __forceinline _List_unchecked_const_iterator(_Nodeptr _Pnode) : _Ptr(_Pnode) { }
    _Nodeptr _Ptr;
};
template<bool _Al_has_storage, class _Alloc_types> class _List_alloc {
public:
    _List_alloc(const typename _Alloc_types::_Alty &);
    _List_node<typename _Alloc_types::value_type> *_Myhead;
    unsigned _Mysize;
};
__declspec(noreturn) void __cdecl _Xlength_error(const char *);
template<class _Ty, class _Alloc> class list : public _List_alloc<false, _List_base_types<_Ty, _Alloc> > {
public:
    typedef _List_unchecked_const_iterator<_List_val<_List_simple_types<_Ty> > > _Unchecked_const_iterator;
    // The allocator is empty and nobody reads it, so any address does.
    __forceinline list() : _List_alloc<false, _List_base_types<_Ty, _Alloc> >(*(const _Alloc *)this) { }
    list(const list &);
    __forceinline ~list() { clear(); }
    __forceinline void push_back(const _Ty &_Val) { _Insert(_Unchecked_const_iterator(this->_Myhead), _Val); }
    void clear();
    template<class _Valty> __declspec(noinline)
    _List_node<_Ty> *_Buynode(_List_node<_Ty> *_Next, _List_node<_Ty> *_Prev, _Valty &&_Val)
    {
        _List_node<_Ty> *_Pnode = typename _Alloc::template rebind<_List_node<_Ty> >::other().allocate(1);
        _Pnode->_Next = _Next;
        _Pnode->_Prev = _Prev;
        _Pnode->_Myval = _Val;
        return _Pnode;
    }
    __declspec(noinline) void _Incsize(unsigned _Count)
    {
        if ((unsigned)-1 / sizeof(_Ty) - this->_Mysize - 1 < _Count)
            _Xlength_error("list<T> too long");
        this->_Mysize += _Count;
    }
    // With its body (0x1018a8b0): the link has to see that the address of the value does not stay behind.
    // Only then does `item` below share its stack slot, as in the original.
    template<class _Valty> __declspec(noinline) void _Insert(_Unchecked_const_iterator _Where, _Valty &&_Val)
    {
        _List_node<_Ty> *_Newnode = _Buynode(_Where._Ptr, _Where._Ptr->_Prev, _Val);
        _Incsize(1);
        _Where._Ptr->_Prev = _Newnode;
        _Newnode->_Prev->_Next = _Newnode;
    }
};
} // namespace std

typedef std::list<Tuple *, UTCPoolAllocator<8, Tuple *> > TupleList;
void ECGEscapeAnalysisWalkSSAUses(tagFUNC *, TupleList, tagBV *);

static __forceinline tagBV *NewSet(tagMEMPOOL pool)
{
    tagBV *set = BvAllocPbv(pool);
    set->pool = (unsigned char)pool;
    return set;
}

// The masks leave the helpers by value, which keeps the original's `and` (docs/codegen.md).
static __forceinline int IsSymbolOperand(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int IsMemoryOperand(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(kind < 32);
    int mask = (1 << kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

// Whether SSA form follows the operand: a variable or memory, but none of the registers it leaves out.
static __forceinline int IsTracked(Tuple *t)
{
    if (!(IsSymbolOperand(t) || IsMemoryOperand(t)))
        return 0;
    if (t->kind == 1 && t->reg && t->reg->kind == 1 && (RegAttrib[t->reg->number] & 4))
        return 0;
    return 1;
}

// The same for the base of an address, where the original calls the accessors.
static __forceinline int IsTrackedBase(Tuple *t)
{
    if (!(IsSymbolOperand(t) || IsMemoryOperand(t)))
        return 0;
    if (t->get_kind() == 1 && t->get_reg() && t->get_reg()->kind == 1 && (RegAttrib[t->reg->number] & 4))
        return 0;
    return 1;
}

static __forceinline unsigned NumberOf(SsaDef *definition)
{
    return definition->number >> 2;
}

static __forceinline unsigned __int64 TestBit(tagBV *set, unsigned bit)
{
    return set->words[bit >> 6] & BIT_masks[bit & 0x3f];
}

// The original reads the callee's operand again for each test. Reading through a reference to the field gives that.
static __forceinline unsigned char KindOf(const Tuple *t)
{
    const unsigned char &kind = t->kind;
    return kind;
}

static __forceinline int KindMask(const Tuple *t, int kinds)
{
    int mask = (1 << KindOf(t)) & kinds;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline SsaDef *DefinitionOf(const Tuple *t)
{
    SsaDef *const &definition = t->definition;
    return definition;
}

// Whether an indirect call goes through a pointer that came from outside.
static __forceinline int IsTargetInvading(Tuple *call, tagBV *invading)
{
    tagSYMBOL *callee = Tuple::GetCallFeSym(call);
    if ((call->callFlags & 2) || callee)
        return 0;
    Tuple *target = call->src;
    if (!(KindMask(target, 6) || KindMask(target, 0x60)))
        return 0;
    if (target->kind == 1 && target->reg && target->reg->kind == 1 && (RegAttrib[target->reg->number] & 4))
        return 0;
    return DefinitionOf(target) && FbvTestBit(invading, NumberOf(DefinitionOf(target)));
}

static __forceinline unsigned HasOutParameters(tagSYMBOL *symbol)
{
    unsigned value = symbol->hasOutParameters;
    __assume(symbol != 0);                      // keeps the shift and mask (docs/codegen.md)
    return value;
}

// The instructions escape analysis looks at.
static __forceinline int IsAnalyzed(Tuple *t)
{
    if (!(t->flags & 1))
        return 0;
    if (t->kind == 0x15 && t->opcode == 0x555)
        return 0;
    int opcode = t->opcode;
    if (opcode != 0x577) {
        if (opcode == 0x547 || opcode == 0x54d || opcode == 0x54e || opcode == 0x54c)
            return 0;
        if (t->kind == 0x14 && opcode != 0x574 && opcode != 0x58f && opcode != 0x583 && opcode != 0x571
            && opcode != 0x56f && opcode != 0x573)
            return 0;
    }
    if (tls_0.field_114c8 && t->field_25 == 0x12)
        return 0;
    return 1;
}

// @ 0x10072860 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,152,153,156,157,158,159,161,165,166,168,171,174,175,180,181,182,37,38,29,30,31,32,33,34,35,160,176,177,178,179,162,163,169,170,28~,46,47,48,49,50,77,78,79,80,81,82,83,84,85,86,87,88,39,40,41,42,43,44,45,51,52,53,54,55,56,70,71,72,73,74,96,97,98,99,111,112,115,116,149,150,117,118,36,69,183,184,185,186,57,58,59,60,61,62,63,64,65,66,67,68,167,154,155,91,92,93,94,95,172,173,119,120,100,101,102,103,104,107,108,109,110,123,124,113,114~,138,121,122,105,106~,125/126,127,128,129,130,131,132,133,75,76,134,135,89,90,136,137,139,140,141,142,143,144,145,146,147,148,151,164; lines docs/forced/10072860.txt
void ECGEscapeAnalysisProcessFunction(tagFUNC *func)
{
    if (!TypeSystem::DoTypeOptimizations() || !tls_0.optimizing || FWvmSafe.value)
        return;

    tagBV *invading = FbvCreate(POOL_FUNC, tls_0.definitionCount + 1);  // definitions whose value invades
    tagBV *invadingTypes = NewSet(POOL_FUNC);
    tagBV *escapingTypes = NewSet(POOL_FUNC);
    tagBV *scratch = NewSet(POOL_FUNC);
    tagBV *thisValues = 0;                                      // definitions that hold `this`
    tagRICHTYPE *thisClass = 0;
    TupleList escaping;

    tagRICHTYPE *type = func->symbol->type;
    if (type && type->kind == 6) {
        thisClass = type->signature->thisClass;
        if (thisClass)
            thisValues = FbvCreate(POOL_FUNC, tls_0.definitionCount + 1);
    }
    tagBV *outParameters = ECGGetExternalOutParameters(func);

    int changed;
    do {
        changed = 0;
        for (tagBLOCK *block = func->blocks->first; block; block = block->next) {
            for (Tuple *t = block->first->next; t != block->last; t = t->next) {
                if (!(t->flags & 1) && t->opcode != 0x577)
                    continue;
                if (!IsAnalyzed(t))
                    continue;

                Tuple *dst = t->dst;
                unsigned number = 0;
                if (t->kind == 0xe) {
                    if (ECGInvasionAnalysisIsInvadingCall(t, scratch) || IsTargetInvading(t, invading)) {
                        if (dst && IsTracked(dst))
                            number = dst->number >> 2;
                        for (Tuple *argument = t->src->next; argument; argument = argument->next) {
                            tagRICHTYPE *argumentType = ECGGetTupleType(argument);
                            if (argumentType)
                                ECGInvasionAnalysisGetInvadingTypeClosure(argumentType, invadingTypes, 0);
                        }
                    }
                    if (outParameters) {
                        tagSYMBOL *callee = Tuple::GetCallFeSym(t);
                        if (callee && HasOutParameters(callee)) {
                            int index = 1;
                            for (Tuple *argument = t->src->next; argument; argument = argument->next, index++) {
                                if (IsTracked(argument) && argument->definition
                                    && FbvTestBit(outParameters, NumberOf(argument->definition)))
                                    ECGAddExternalOutParameter(callee, index, func->symbol->node, t->site);
                            }
                        }
                    }
                }

                if (!dst)
                    continue;
                if (dst->kind == 6) {
                    tagSYM *sym = Tuple::GetSymRef(dst);
                    if (!sym && dst->src && dst->src->kind == 2)
                        sym = dst->src->sym;
                    Tuple *base = dst->src;
                    if (!base)
                        base = dst->dst;
                    if (sym) {
                        Binding *binding = sym->binding;
                        tagSYMBOL *symbol = binding->symbol;
                        if (symbol && binding->kind == 5 && symbol->type
                            && TypeSystem::IsPointerToPointerToVoid(symbol->type)) {
                            // The list takes its value by address. `item` is that copy, set together with `src`.
                            Tuple *item;
                            for (Tuple *src = t->src; (item = src) != 0; src = src->next) {
                                if (base && outParameters && IsTrackedBase(base) && base->definition && IsTracked(src)
                                    && src->definition && FbvTestBit(outParameters, NumberOf(base->definition)))
                                    escaping.push_back(item);
                                if (IsTracked(src) && src->definition && thisClass
                                    && FbvTestBit(thisValues, NumberOf(src->definition)))
                                    break;
                            }
                        }
                    }
                }
                if (!IsTracked(dst))
                    continue;

                if (t->kind != 0xe) {
                    int isCopy = outParameters && ECGIsCopyInstruction(t);
                    for (Tuple *src = t->src; src; src = src->next) {
                        if (!IsTracked(src))
                            continue;
                        if (src->definition) {
                            unsigned used = NumberOf(src->definition);
                            if (TestBit(invading, used))
                                number = dst->number >> 2;
                            if (thisValues && FbvTestBit(thisValues, used))
                                FbvSetBit(thisValues, dst->number >> 2);
                            if (isCopy && FbvTestBit(outParameters, used))
                                FbvSetBit(outParameters, dst->number >> 2);
                        }
                        if (thisClass && src->kind == 2 && src->sym && (src->sym->binding->field_9 & 1))
                            FbvSetBit(thisValues, dst->number >> 2);
                    }
                }
                if (number) {
                    tagRICHTYPE *dstType = ECGGetTupleType(dst);
                    if (dstType)
                        ECGInvasionAnalysisGetInvadingTypeClosure(dstType, invadingTypes, 1);
                    if (!FbvTestAndSetBit(invading, number))
                        changed = 1;
                }
            }
        }
    } while (changed);

    SbvOr(g_103e7290, invadingTypes);
    ECGEscapeAnalysisWalkSSAUses(func, escaping, escapingTypes);
    SbvOr(g_103e7294, escapingTypes);
    SbvFree(escapingTypes);
    SbvFree(invadingTypes);
    SbvFree(scratch);
    BvFreePbv(invading);
    if (thisValues)
        BvFreePbv(thisValues);
}
