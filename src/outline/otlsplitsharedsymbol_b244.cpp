// build: ltcg /EHs-c-
// Passes a variable that both functions use to the outlined one, by value or by address.
#include "module.h"
#include "fesymbol.h"
#include "tuple.h"
#include "context.h"
#include "symbol.h"
#include "func.h"
#include "block.h"
struct tagFUNC;
struct tagSYMTAB;
struct tagBESYMTAB;
struct tagSYMLIST;
struct tagRICHTYPE;
struct hashtab;
enum tagMEMPOOL { POOL_0 };
struct tagCORSIG { int size; unsigned char data[1]; };


#pragma pack(push, 1)
#pragma pack(pop)

struct DebugScope { int level; tagSYMLIST *symbols; DebugScope *prev; DebugScope *next; };

namespace TypeSystem { tagRICHTYPE *GetType(tagMOD *, unsigned); }
char *getmem(unsigned pool, unsigned size);
char *pstrdup(const char *, tagMEMPOOL);
unsigned long get_hashtab(hashtab *, unsigned long, int *);
tagSYMBOL *newnametab(tagSYMTAB *, unsigned, long, unsigned short, tagMEMPOOL, int, unsigned long, unsigned char);
tagBESYMTAB *SymSwapSymtab(tagBESYMTAB *);
tagSYM *SymMakeUserVar(tagSYMBOL *);
void SymPromoteTmpvar(tagSYM *, int);
void db_to_be_emitted(tagSYMLIST **, tagSYMBOL *);
void WvmCastArgumentFromVoidPtr(Tuple **, tagSYMBOL *, tagSYM *, tagSYM *);
tagCORSIG *WvmGetCorsigFromSymbol(tagSYM *, unsigned char);
tagCORSIG *WvmGetAddrOfSig(tagCORSIG *, int);
int WvmWriteCEEType(unsigned char *, int, TupleType);

extern const TupleType g_103e8208;
extern const TupleType g_103e820c;
extern const TupleType g_103e8210;

// The assumptions in these accessors are needed for the registers; the one in TypesOf also keeps the field's
// offset in a register.
static __forceinline unsigned AddressTaken(tagSYMBOL *symbol)
{
    unsigned taken = symbol->addressTaken;
    __assume(symbol != 0);
    return taken;
}

static __forceinline unsigned AlignmentOf(tagSYMBOL *symbol)
{
    unsigned alignment = symbol->alignmentLog2;
    __assume(symbol != 0);
    return alignment;
}

// The three vector types that have a type of their own.
static __forceinline bool IsNamedVector(const TupleType &type)
{
    return TupleType::EquivType(type, g_103e8210) || TupleType::EquivType(type, g_103e820c)
        || TupleType::EquivType(type, g_103e8208);
}

// A vector of up to 16 bytes: it is kept in an SSE register.
static __forceinline bool IsShortVector(const TupleType &type, unsigned base)
{
    return (base == 0xc && type.size() <= 0x10) || (base == 0xd && type.size() <= 0x10) || (base == 0xe && type.size() <= 0x10);
}

static __forceinline int PointerSize()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return ((TupleType &)state->pointerType).size();
}

static __forceinline CContext *State()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state;
}

static __forceinline hashtab **TypesOf(tagMOD *module)
{
    hashtab **types = &module->addressTypes;
    __assume(types != 0);
    return types;
}

// @ 0x101dfba0 forced frame align pad; conv ?WvmWriteCEEType@@YIHPAEHVTupleType@@@Z dead=1; reg t1047 ecx; reg t1019 ecx; prio t1019 first
void OtlSplitSharedSymbol(tagSYM *sym, tagFUNC *from, tagFUNC *to, tagBESYMTAB *table, Tuple *call, Tuple *after, int)
{
    tagSYMBOL *symbol = sym->symbol;
    sym->field_39 = 1;
    int managedPtr = tlsContext.managed ? (sym->field_a >> 6) & 1 : 0;
    int byAddress;
    unsigned base;
    if (sym->byAddress || !symbol || sym->owner_sym->next || (base = sym->type.BaseType()) == 6 || base == 7
        || IsNamedVector(sym->type) || IsShortVector(sym->type, base) || managedPtr || sym->size_u != ((TupleType &)tlsContext.pointerType).size() || base == 5)
        byAddress = 1;
    else
        byAddress = 0;
    sym->byAddress = byAddress;
    for (tagSYM *member = sym->next; member; member = member->next) {
        member->field_39 = sym->field_39;
        member->flags3a = sym->flags3a;
        member->byAddress = sym->byAddress;
    }

    unsigned storage;
    int size;
    unsigned char alignment;
    if (byAddress) {
        storage = 3;
        size = PointerSize();
        alignment = 0;
    } else {
        size = symbol->size;
        storage = symbol->storage_3b_0;
        alignment = AddressTaken(symbol) ? AlignmentOf(symbol) + 1 : 0;
    }
    tagSYMBOL *local;
    tagSYMBOL *parameter;
    if (managedPtr) {
        local = newnametab(to->symbols, storage, size, 1, POOL_0, 4, 0x100, alignment);
        parameter = newnametab(to->symbols, storage, size, 3, POOL_0, 4, 0x100, alignment);
        local->field_35_c = 0;
        parameter->field_35_c = 0;
    } else {
        local = newnametab(to->symbols, storage, size, 3, POOL_0, 4, 0x100, alignment);
        parameter = local;
        local->field_35_c = 0;
    }
    local->name = symbol && symbol->name ? pstrdup(symbol->name, POOL_0) : 0;
    if (byAddress && !sym->field_3c_b && !managedPtr)
        local->field_3f |= 1;
    if (symbol && symbol->typeIndex) {
        if (byAddress) {
            if (*TypesOf(State()->module)) {
                int known;
                unsigned long index = get_hashtab(*TypesOf(State()->module), symbol->typeIndex, &known);
                if (known) {
                    local->typeIndex = index;
                    local->type = TypeSystem::GetType(local->module, local->typeIndex);
                }
            }
        } else {
            local->typeIndex = symbol->typeIndex;
            local->type = TypeSystem::GetType(local->module, local->typeIndex);
        }
    }

    tagBESYMTAB *current = SymSwapSymtab(table);
    tagSYM *localSym = SymMakeUserVar(local);
    tagSYM *parameterSym = SymMakeUserVar(parameter);
    tlsContext.symtab = current;
    if (to->scopes)
        db_to_be_emitted(&((DebugScope *)to->scopes)->next->symbols, local);
    tagSYM *member = sym;
    do {
        member->copy = localSym;
        member = member->next;
    } while (member);
    to->symbol->parameterCount++;
    tagSYM *argument = localSym;
    Tuple *entry = Tuple::FindNext(to->graph->head->first, 0x17);
    if (tlsContext.managed && managedPtr) {
        tlsContext.sourceLine = 0;
        tlsContext.line = 0;
        WvmCastArgumentFromVoidPtr(&tlsContext.argumentCasts, parameter, parameterSym, localSym);
        argument = parameterSym;
    }
    Tuple *leaf = Tuple::MakeSymSimple(argument);
    leaf->next = entry->parameters;
    entry->parameters = leaf;
    leaf->operandFlags |= 0x40;
    tlsContext.line = call->line;

    if (tlsContext.managed) {
        tagCORSIG *sig = WvmGetCorsigFromSymbol(sym, byAddress);
        if (!sig) {
            sig = (tagCORSIG *)getmem(0, 5);
            sig->size = WvmWriteCEEType(sig->data, 0, sym->type);
            if (byAddress)
                sig = WvmGetAddrOfSig(sig, 0);
        }
        local->flags |= 0x2000000;
        local->corsig = sig;
    }

    Tuple *value;
    if (byAddress) {
        if (sym->kind == 3) {
            SymPromoteTmpvar(sym, 1);
            if (IsNamedVector(sym->type) || IsShortVector(sym->type, sym->type.BaseType())) {
                tagSYM *m = sym;
                do {
                    m->field_b |= 0x10;
                    m = m->next;
                } while (m);
                sym->owner_sym->symbol->addressTaken = 1;
                from->moreFlags |= 8;
            }
        }
        value = Tuple::MakeDataAddr(0x4fc, sym);
    } else
        value = Tuple::MakeSymSimple(sym);
    Tuple *copy = Tuple::MakeTmpUnary(0x50d, value->type, value, Tuple::InsertBefore, call);
    if (byAddress)
        copy->dst->sym->field_b |= 0x20;
    if (!after)
        Tuple::InsertSrc1(call, Tuple::UseLeaf(copy->dst));
    else
        Tuple::InsertAfterLeaf(call, after, copy->dst);
    copy->dst->sym->field_39 = 1;
}
