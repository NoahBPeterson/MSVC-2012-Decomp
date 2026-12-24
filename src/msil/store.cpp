// build: ltcg /Ob1
// MSIL opcodes that load or store a value: objects, fields and elements.
#include <string.h>
#pragma function(memcpy)

enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };
enum { KIND_SYM = 2, KIND_DATA_ADDR = 3, KIND_INDIR = 6 };
enum TyFEAlign { TYFEA_DEFAULT = 0 };
enum TyBaseType { TYBT_STRUCT = 6, TYBT_BLOCK = 7, TYBT_GCREF = 0xc };
struct tagSYM;
struct tagCORSIG {
    unsigned length;                                  // of the bytes that follow
};
struct tagCILMETASCOPE;
class Tuple;
typedef void (*InsertFn)(Tuple *, Tuple *);

class TupleType {
public:
    unsigned bits;                                    // bits 0..11: the size, bits 12..16: the base type
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }
    unsigned Base() const { return (bits >> 12) & 0x1f; }
    unsigned short Size() const { return (unsigned short)bits & 0xfff; }
    // A value that is moved as a block of Size() bytes.
    __forceinline bool IsBlock() const { return Base() == TYBT_STRUCT || Base() == TYBT_BLOCK; }
private:
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
};

#pragma pack(push, 1)
// What the front end's symbol says of a variable or field.
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;                                   // 0x2000000: has a signature
    char field_24[0x17];
    unsigned type;                                    // bits 0..4: the base type
    char field_3f[0xe];
    unsigned long token;
    char field_51[4];
    tagCORSIG *signature;
    unsigned Base() const
    {
        unsigned base = type & 0x1f;
        __assume(base <= 0x1f);                       // true of five bits; it keeps the callers' compares 32 bits wide
        return base;
    }
};
#pragma pack(pop)
struct SymOwner {
    int field_0;
    tagSYMBOL *symbol;
};
struct tagSYM {
    TupleType type;
    tagSYMBOL *symbol;
    char field_8[2];
    unsigned char gcFlags;
    char field_b;
    SymOwner *owner;
    char field_10[8];
    Tuple *definer;                                   // the instruction that sets a temporary
};
class Tuple {
public:
    virtual ~Tuple() {}
    Tuple *next;
    int opcode;
    unsigned char kind, flags, field_e, condition;
    TupleType type;
    int field_14;
    Tuple *link;                                      // on the reader's stack, the entry below
    int field_1c;
    int field_20;
    tagSYM *sym;
    int field_28;
    int field_2c;
    Tuple *src;
    Tuple *dst;

    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static void Free(Tuple *);
    static void ChangeToExtract(Tuple *);
    static void SetKind(Tuple *, unsigned char);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeSym(unsigned long, TupleType, tagSYM *);
    static Tuple *MakeIndir(unsigned long, TupleType, tagSYM *, long, Tuple *, Tuple *, unsigned, unsigned char);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, InsertFn, Tuple *);
    static Tuple *MakeMbUnary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, InsertFn, Tuple *);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, InsertFn, Tuple *);
    static Tuple *MakeTmpMbUnary(unsigned long, TupleType, Tuple *, Tuple *, InsertFn, Tuple *);
    static Tuple *MakeIntrinsic(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, Tuple *,
                                unsigned short, InsertFn, Tuple *);
    void set_isGcPtrRef(unsigned char);
};

// What the functions here read in the thread's block, seen from the state that starts at +8 there.
struct ModuleFlags {
    char field_0[0x398];
    unsigned char flags;                              // 2: keep the signatures of fields
};
struct ThreadState {
    char field_0[0x848];
    ModuleFlags *module;
    char field_84c[0xdc98 - 0x84c];
    TupleType objectType;                             // the type of an object reference
};
__declspec(thread) unsigned char tls_0[0xdcc0];
static __forceinline ThreadState *GetThreadState()
{
    ThreadState *state = (ThreadState *)(tls_0 + 8);
    __assume(state != 0);                             // keeps the add of 8 apart from the offset
    return state;
}
extern TupleType g_103fa184;

char *getmem(unsigned, unsigned);
TupleType p2type(unsigned base, unsigned long size, unsigned short, unsigned short);
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);
Tuple *RdrAddCvts(Tuple **, TupleType, Tuple **);
void IMetaGetFieldInfo(tagCILMETASCOPE *, unsigned long, unsigned *, unsigned *, tagCORSIG **, int);
unsigned long IMetaGetFieldTypeDefToken(tagCILMETASCOPE *, unsigned long);
Tuple *MSILMakeSymTupleFromToken(tagCILMETASCOPE *, unsigned long);
Tuple *MSILGenFieldAddress(tagCILMETASCOPE *, Tuple *, Tuple *, Tuple *, int);
Tuple *MSILGenArrayElemAddress(Tuple *, Tuple *, Tuple *, Tuple *);
Tuple *MSILLoadObj(tagCILMETASCOPE *, Tuple *, Tuple *, Tuple *);
Tuple *MSILAddrToIndir(Tuple *, TupleType, unsigned char *, int *, Tuple *);
Tuple *MSILUntangleExprs(Tuple *, Tuple *);

__declspec(noinline) void Tuple::set_isGcPtrRef(unsigned char value)
{
    flags = (unsigned char)((flags & 0x7f) | (value << 7));
}
// ChangeToExtract too leaves ecx alone. Its body is the matched one (0x1015a920, tuple/operands.cpp). SetKind (0x10148220,
// bgi/change_to_address.cpp) constructs the operand again as another class; here it sets the kind alone, which shows
// the link that no variable of the caller changes.
__declspec(noinline) void Tuple::SetKind(Tuple *t, unsigned char kind)
{
    t->kind = kind;
}
__declspec(noinline) void Tuple::ChangeToExtract(Tuple *t)
{
    SetKind(t, t->kind == KIND_DATA_ADDR ? KIND_SYM : KIND_INDIR);
}
// MSILLoweredUnary (0x101ff4a0, helpers.cpp) passes a flag it was given, so the link keeps the argument.
void MarkResult(Tuple *t, int gc)
{
    t->set_isGcPtrRef((unsigned char)gc);
}

// So is a body for IMetaGetFieldInfo (0x101f0120, imeta/all.cpp): it shows the link that the addresses of the results are
// not kept, so a result that has been read gives up its place on the stack. How it finds the signature is left out.
tagCORSIG *FieldSignature(tagCILMETASCOPE *, unsigned long);
__declspec(noinline) void IMetaGetFieldInfo(tagCILMETASCOPE *scope, unsigned long token, unsigned *base, unsigned *size,
                                            tagCORSIG **signature, int)
{
    tagCORSIG *found = FieldSignature(scope, token);
    if (signature)
        *signature = found;
    if (base && size) {
        *base = ((unsigned char *)found)[4];
        *size = found->length;
    }
}

// @ 0x10200d90 forced order 0 7 < 8
Tuple *MSILStoreIndir(Tuple *value, TupleType type, Tuple *where, unsigned char *align, int *isVolatile, int isGcRef)
{
    Tuple *address = value->link;
    Tuple *source = value;
    TupleType valueType = value->type;
    if (valueType.bits != type.bits) {
        Tuple *last = where->link;
        RdrAddCvts(&source, type, &last);
    }
    Tuple *target = MSILAddrToIndir(address, type, align, isVolatile, where);
    if (isGcRef)
        target->set_isGcPtrRef(1);
    Tuple *below = target->link;
    Tuple *store;
    if (!valueType.IsBlock())
        store = Tuple::MakeUnary(0x510, type, target, source, Tuple::InsertBefore, where);
    else
        store = Tuple::MakeMbUnary(0x525, type, target, source, Tuple::MakeIntConst(g_103fa184, type.Size()),
                                   Tuple::InsertBefore, where);
    return MSILUntangleExprs(below, store);
}

// @ 0x102010a0 forced frame align pad; reg t310 edx
Tuple *MSILStoreSym(Tuple *value, Tuple *target, Tuple *where)
{
    // The promise lets c2 read the link before it stores `value` for RdrAddCvts to change.
    Tuple *__restrict top = value;
    Tuple *below = top->link;
    TupleType type = value->type;
    Tuple::ChangeToExtract(target);
    target->type = target->sym->type;
    if (target->sym->owner->symbol->Base() == TYBT_GCREF) {
        target->set_isGcPtrRef(1);
        target->sym->gcFlags |= 0x40;
    }
    if (type.bits != target->type.bits) {
        type = target->type;
        Tuple *last = where->link;
        RdrAddCvts(&value, type, &last);
    }
    Tuple *store;
    if (!type.IsBlock())
        store = Tuple::MakeUnary(0x510, type, target, value, Tuple::InsertBefore, where);
    else
        store = Tuple::MakeMbUnary(0x525, type, target, value, Tuple::MakeIntConst(g_103fa184, type.Size()),
                                   Tuple::InsertBefore, where);
    return MSILUntangleExprs(below, store);
}

// @ 0x10200e70 forced conv ?MakeIntrinsic@Tuple@@SIPAV1@KVTupleType@@PAV1@1111GP6IX11@Z1@Z dead=0; reg _cls$1 esi
Tuple *MSILStoreObj(Tuple *value, Tuple *cls, Tuple *where)
{
    Tuple *address = value->link;
    Tuple *below = address->link;
    Tuple *first = Tuple::MakeTmpUnary(0x50d, address->type, address, Tuple::InsertBefore, where);
    Tuple *second;
    if (!value->type.IsBlock())
        second = Tuple::MakeTmpUnary(0x50d, value->type, value, Tuple::InsertBefore, where);
    else
        second = Tuple::MakeTmpMbUnary(0x524, value->type, value,
                                       Tuple::MakeIntConst(g_103fa184, value->type.Size()), Tuple::InsertBefore, where);
    Tuple *third = Tuple::MakeTmpUnary(0x50d, cls->type, cls, Tuple::InsertBefore, where)->dst;
    Tuple *store = Tuple::MakeIntrinsic(0x50d, GetThreadState()->objectType, 0, first->dst, second->dst, third, 0,
                                        0x689, Tuple::InsertBefore, where);
    return MSILUntangleExprs(below, store);
}

// @ 0x10200c80 forced conv ?p2type@@YI?AVTupleType@@IKGG@Z dead=3,4
Tuple *MSILStoreField(tagCILMETASCOPE *scope, Tuple *value, Tuple *field, Tuple *where)
{
    Tuple *object = value->link;
    Tuple *below = object->link;
    unsigned long token = field->sym->symbol->token;
    Tuple *address = MSILGenFieldAddress(scope, object, field, where, 1);
    Tuple *last;
    unsigned base, size;
    IMetaGetFieldInfo(scope, token, &base, &size, 0, 0);
    TupleType type;
    type = p2type(base, size, 0, 0);
    if (type.bits != value->type.bits && base != TYBT_STRUCT) {
        last = where->link;
        RdrAddCvts(&value, type, &last);
    }
    if (!type.IsBlock()) {
        Tuple *store = Tuple::MakeUnary(0x510, type, Tuple::MakeIndir(0x4fe, type, 0, 0, address, 0, 0, 0xff), value,
                                        Tuple::InsertBefore, where);
        return MSILUntangleExprs(below, store);
    }
    address->link = below;
    Tuple *source = value;
    source->link = address;
    Tuple *cls = MSILMakeSymTupleFromToken(scope, IMetaGetFieldTypeDefToken(scope, token));
    return MSILStoreObj(source, cls, where);
}

// @ 0x10200f80 forced conv ?p2type@@YI?AVTupleType@@IKGG@Z dead=3,4; reg _symbol$1 eax
Tuple *MSILStoreStaticField(tagCILMETASCOPE *scope, Tuple *top, Tuple *field, Tuple *where)
{
    Tuple *below = top->link;
    Tuple *value = top;
    tagSYMBOL *symbol = field->sym->owner->symbol;
    Tuple *last;
    unsigned base, size;
    IMetaGetFieldInfo(scope, symbol->token, &base, &size, 0, 0);
    TupleType type;
    type = p2type(base, size, 0, 0);
    if (type.bits != value->type.bits && base != TYBT_STRUCT) {
        last = where->link;
        RdrAddCvts(&value, type, &last);
    }
    Tuple *target;
    if (field->type.bits != type.bits) {
        target = Tuple::MakeSym(0x4fd, type, SymMakeEquiv(field->sym, type, size, 0));
        Tuple::Free(field);
    } else {
        target = field;
    }
    Tuple *store;
    if (!type.IsBlock())
        store = Tuple::MakeUnary(0x510, type, target, value, Tuple::InsertBefore, where);
    else
        store = Tuple::MakeMbUnary(0x525, type, target, value, Tuple::MakeIntConst(g_103fa184, size),
                                   Tuple::InsertBefore, where);
    return MSILUntangleExprs(below, store);
}

// @ 0x10200b40 forced order 0 7 < 6
Tuple *MSILStoreElem(Tuple *top, TupleType type, Tuple *where, int isGcRef)
{
    Tuple *last;
    Tuple *index = top->link;
    Tuple *source = top;
    Tuple *array = index->link;
    Tuple *below = array->link;
    Tuple *address = MSILGenArrayElemAddress(array, index, !isGcRef ? 0 : Tuple::MakeIntConst(g_103fa184, 0xffffffff), where);
    if (type.bits != source->type.bits) {
        last = where->link;
        RdrAddCvts(&source, type, &last);
    }
    Tuple *store;
    if (!type.IsBlock()) {
        store = Tuple::MakeUnary(0x510, type, Tuple::MakeIndir(0x4fe, type, 0, 0, address, 0, 0, 0xff), source,
                                 Tuple::InsertBefore, where);
    } else {
        store = Tuple::MakeMbUnary(0x525, type, Tuple::MakeIndir(0x4fe, type, 0, 0, address, 0, 0, 0xff), source,
                                   Tuple::MakeIntConst(g_103fa184, type.Size()), Tuple::InsertBefore, where);
    }
    if (isGcRef)
        store->dst->set_isGcPtrRef(1);
    return MSILUntangleExprs(below, store);
}

// Gives the field's symbol a copy of its signature, once.
static __forceinline void KeepSignature(Tuple *field, tagCORSIG *signature)
{
    if (GetThreadState()->module->flags & 2) {
        tagSYMBOL *symbol = field->sym->symbol;
        if (!(symbol->flags & 0x2000000)) {
            tagCORSIG *copy = (tagCORSIG *)getmem(4, signature->length + 4);
            memcpy(copy, signature, signature->length + 4);
            symbol->flags |= 0x2000000;
            symbol->signature = copy;
        }
    }
}

// @ 0x101fec70 forced conv ?p2type@@YI?AVTupleType@@IKGG@Z dead=3,4; reg _symbol$1 eax
Tuple *MSILLoadStaticField(tagCILMETASCOPE *scope, Tuple *stack, Tuple *field)
{
    tagSYMBOL *symbol = field->sym->owner->symbol;
    unsigned base, size;
    tagCORSIG *signature;
    IMetaGetFieldInfo(scope, symbol->token, &base, &size, &signature, 0);
    if (base == TYBT_STRUCT)
        size = (size + 3) & ~3;
    TupleType type;
    type = p2type(base, size, 0, 0);
    Tuple *result;
    if (field->type.bits != type.bits) {
        result = Tuple::MakeSym(0x4fd, type, SymMakeEquiv(field->sym, type, size, 0));
        Tuple::Free(field);
    } else {
        result = field;
    }
    if (base == TYBT_GCREF) {
        result->set_isGcPtrRef(1);
        KeepSignature(field, signature);
    }
    result->link = stack;
    return result;
}

// @ 0x101fe770 forced frame align pad; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; reg s426 esi; reg t334 eax; prio t348 first
Tuple *MSILLoadElem(Tuple *index, TupleType type, Tuple *where, int isGcRef)
{
    Tuple *value;
    Tuple *array = index->link;
    Tuple *below = array->link;
    Tuple *address = MSILGenArrayElemAddress(array, index,
                                             !isGcRef ? 0 : Tuple::MakeIntConst(g_103fa184, 0xffffffff), where);
    Tuple *load;
    if (!type.IsBlock()) {
        load = Tuple::MakeTmpUnary(0x510, type, Tuple::MakeIndir(0x4fe, type, 0, 0, address, 0, 0, 0xff),
                                   Tuple::InsertBefore, where);
    } else {
        load = Tuple::MakeTmpMbUnary(0x525, type, Tuple::MakeIndir(0x4fe, type, 0, 0, address, 0, 0, 0xff),
                                     Tuple::MakeIntConst(g_103fa184, type.Size()), Tuple::InsertBefore, where);
    }
    if (isGcRef)
        load->src->set_isGcPtrRef(1);
    Tuple *result = Tuple::Copy(load->dst, MEMPOOL_DEFAULT);
    value = result;
    if (type.Size() < 4) {
        Tuple *last = where->link;
        RdrAddCvts(&value, TupleType((TyBaseType)type.Base(), 4, TYFEA_DEFAULT), &last);
        result = Tuple::Copy(value, MEMPOOL_DEFAULT);
    }
    result->link = below;
    return result;
}

// @ 0x101fe8f0 forced conv ?p2type@@YI?AVTupleType@@IKGG@Z dead=3,4; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; conv ?MSILGenFieldAddress@@YIPAVTuple@@PAUtagCILMETASCOPE@@PAV1@11H@Z dead=0; reg _symbol$1#1 ecx
Tuple *MSILLoadField(tagCILMETASCOPE *scope, Tuple *object, Tuple *field, Tuple *where)
{
    Tuple *below = object->link;
    unsigned long token = field->sym->symbol->token;
    Tuple *address = MSILGenFieldAddress(scope, object, field, where, 1);
    Tuple *value;
    unsigned base, size;
    tagCORSIG *signature;
    IMetaGetFieldInfo(scope, token, &base, &size, &signature, 0);
    if (base == TYBT_STRUCT)
        size = (size + 3) & ~3;
    TupleType type;
    type = p2type(base, size, 0, 0);
    if (!type.IsBlock()) {
        Tuple *load = Tuple::MakeTmpUnary(0x510, type, Tuple::MakeIndir(0x4fe, type, 0, 0, address, 0, 0, 0xff),
                                          Tuple::InsertBefore, where);
        if (base == TYBT_GCREF) {
            load->dst->set_isGcPtrRef(1);
            load->dst->sym->gcFlags |= 0x40;
            KeepSignature(field, signature);
        }
        Tuple *result = Tuple::Copy(load->dst, MEMPOOL_DEFAULT);
        value = result;
        if (type.Size() < 4) {
            Tuple *last = where->link;
            RdrAddCvts(&value, TupleType((TyBaseType)type.Base(), 4, TYFEA_DEFAULT), &last);
            result = Tuple::Copy(value, MEMPOOL_DEFAULT);
        }
        result->link = below;
        return result;
    }
    address->link = below;
    Tuple *cls = MSILMakeSymTupleFromToken(scope, IMetaGetFieldTypeDefToken(scope, token));
    return MSILLoadObj(scope, address, cls, where);
}
