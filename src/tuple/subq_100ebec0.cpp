// build: ltcg /GS /Zc:wchar_t-
// Tuple::GetCallSignature: the types of a call's arguments and result, entered in the table of signatures (tuple.obj).
enum { TYBT_STRUCT = 6, TYBT_BLOCK = 7, TYBT_GCREF = 0xc };                 // base types: 7 is also "no value"
enum { KIND_CALL = 0xe, KIND_INTRINSIC = 0x12, KIND_ENTRY = 0x17 };         // kinds of tuples
class TupleType {
public:
    unsigned bits;                                  // bits 0..11: the size, bits 12..16: the base type
    // __forceinline: the original has all of these in line, and without the word c2 leaves some of them as calls here.
    __forceinline TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    // The address is never null; saying so makes c2 compute the new size on its own instead of folding it into this.
    __forceinline void SetSize(unsigned short size)
    {
        __assume(this != 0);
        bits = (bits & ~0xfff) | (size & 0xfff);
    }
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    __forceinline unsigned short Size() const { return (unsigned short)(bits & 0xfff); }
};
extern TupleType g_103f3874;        // no value
extern TupleType g_103f3880;        // a reference the garbage collector follows

struct tagCALLSIGNATURETYPE {
    TupleType type;
    int size;                       // of a structure
    tagCALLSIGNATURETYPE();
    __forceinline tagCALLSIGNATURETYPE(const TupleType &t, int s) : type(t), size(s) {}
};
struct tagCALLSIGNATURE;
struct tagCILMETASCOPE;
struct tagCORSIG;
class Tuple;

#pragma pack(push, 1)
struct tagMODULE {
    char field_0[0x2f4];
    char scope[1];                  // +0x2f4: a tagCILMETASCOPE
};
struct tagFUNCINFO {
    char field_0[0x10];
    unsigned long signature;        // +0x10
    signed char convention;         // +0x14
};
struct tagSYMBOL {
    char field_0[8];
    tagMODULE *module;              // +0x08
    char field_c[0x14];
    unsigned field_20;              // +0x20
    char field_24[0x17];
    unsigned kind : 5, field_3b_5 : 27;     // +0x3b
    char field_3f[5];
    unsigned long size;             // +0x44
    char field_48[5];
    unsigned long callSignature;    // +0x4d
    char field_51[3];
    tagFUNCINFO *info;              // +0x54
};
#pragma pack(pop)
struct tagSYM {
    char field_0[0xa];
    unsigned char flags;            // 0x40: holds a reference the garbage collector follows
    char field_b[0xd];
    Tuple *definition;              // +0x18
    char field_1c[8];
    int size;                       // +0x24
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind;
    unsigned char flags;
    char field_e[2];
    TupleType type;
    char field_14[8];
    unsigned operandFlags;
    char field_20[4];
    union { tagSYM *sym; tagSYMBOL *symbol; };
    union { tagSYMBOL **symbols; int value; };
    Tuple *parameters;
    Tuple *src;
    Tuple *dst;
    char field_38[4];
    tagSYMBOL *callSite;
    char field_40[8];
    unsigned short intrinNum;

    unsigned char get_kind();
    // As in SetSize: the read stays apart from the comparison, as in the original.
    __forceinline unsigned short get_intrinNum() const
    {
        __assume(this != 0);
        return intrinNum;
    }
    static tagCALLSIGNATURE *EnterCallSignature(unsigned char convention, int count, tagCALLSIGNATURETYPE result,
                                                tagCALLSIGNATURETYPE *args);
    static tagCALLSIGNATURE *GetCallSignature(Tuple *t);
};
// With its body here the compiler knows, as the whole-program link did, which registers the call leaves alone.
__declspec(noinline) unsigned char Tuple::get_kind() { return kind; }
TupleType p2type(unsigned kind, unsigned long size, unsigned short, unsigned short);
void IMetaGetCallSiteInfo(tagCILMETASCOPE *scope, unsigned long token, unsigned *, unsigned *kind, unsigned *size,
                          int *, int *, unsigned **const, unsigned **const, tagCORSIG ***const, int, int *failed);
__declspec(noreturn) void assert(const unsigned short *, int);

// Not 0 for the operand kinds 1 and 2, the symbols. The mask in a local, returned by value, keeps the full-width `and`
// of the original (docs/codegen.md).
static __forceinline int IsSymbol(Tuple *t)
{
    unsigned char kind = t->kind;
    int mask = (1 << kind) & 6;
    return mask;
}
// The tuple that defines a symbol's value. An operand that is a symbol has one; saying so keeps this a read of its own.
static __forceinline Tuple *DefinitionOf(Tuple *t)
{
    __assume(t->sym != 0);
    return t->sym->definition;
}
static __forceinline bool IsStructure(const TupleType &type)
{
    return type.BaseType() == TYBT_BLOCK || type.BaseType() == TYBT_STRUCT;
}

// What the callee sees: no unsigned integers, none smaller than 4 bytes.
static __forceinline void WidenInteger(TupleType &type)
{
    if ((type.bits & 0x1f000) == 0x2000)
        type.bits = (type.bits & ~0x1f000) | 0x1000;
    if ((type.bits & 0x1f000) == 0x1000 && type.Size() < 4)
        type.bits = (type.bits & ~0xfff) | 4;
}

// A structure's size in whole words, unless that would take it over the 4096 bytes a type can say. T: the result's size
// is compared as unsigned, an argument's as signed.
template<class T> static __forceinline void RoundStructure(TupleType &type, T &size)
{
    if (IsStructure(type)) {
        int rounded = (size + 3) & ~3;
        if (size >= 0x1000 || rounded < 0x1000) {
            size = rounded;
            type.SetSize((type.Size() + 3) & ~3);
        }
    }
}

// @ 0x100ebec0 forced 0,1,2,3,63,14,15,17,58,18,19,20,41,21,22,23,24,25,26,27,28,29,30,31,32,33,57,38,40,47,48,44,34,45,36,37,54,55,56,6,7,8,9,10,11,12,13,67,69,70,71,72,81,74,75,76,77,78,39,16,59,79,82,73,88,89,90,83,84,85,87,86,5/94,95,96,97,80,98,99,100,4,64,60,61,68,62,101,91,92,93,49,65,66,50,46,35,102,103,42,52,53,43,51; frame align on; speed off; conv ?p2type@@YI?AVTupleType@@IKGG@Z dead=3,4; conv ?EnterCallSignature@Tuple@@SIPAUtagCALLSIGNATURE@@EHUtagCALLSIGNATURETYPE@@PAU3@@Z params; cse L88#9 off; counts entry=1000000 fill v@1=2:880000,6:120000 L12#1=307999/572000 L12#2=5720/566280 L16#1=307445/6274 L21#1=6149/301296 L21#2=6026/295270 L32#1=307445/0 L36#1=15372/292073 L51#1=12000/48000 L55#1=72000/48000 L57#1=68400/3600 L85#1=999999/2030304 L86#1=101515/1928789 L86#2=1832350/96439 L88#1=36647/1795703 L88#2=538710/1256993 L88#3=1219283/37710 L92#1=1794640/0 L94#1=35893/1758747 L94#2=1406998/351749 L100#1=1269744/173147 L105#1=888820/380924 L105#2=114277/266647 L105#3=258647/8000 L107#2=5600/0; lines docs/forced/100ebec0.txt
tagCALLSIGNATURE *Tuple::GetCallSignature(Tuple *t)
{
    tagCALLSIGNATURETYPE args[0x401];
    TupleType resultType;
    unsigned resultSize = 0;
    Tuple *arg;

    switch (t->kind) {
    case KIND_CALL: {
        Tuple *callee = t->src;
        Tuple *value = t->dst;
        arg = callee->next;
        if (value && IsSymbol(value)) {
            resultType = value->type;
            if (IsStructure(resultType))
                resultSize = value->kind == 2 ? value->sym->size : resultType.Size();
        } else if (t->flags & 0x80) {
            resultType = g_103f3880;
        } else {
            tagSYMBOL *symbol = t->callSite;
            unsigned long token;
            if (callee->kind == 4 && !symbol) {
                symbol = callee->symbol;
                token = symbol->info->signature;
            } else {
                token = symbol->callSignature;
            }
            unsigned kind;
            tagCILMETASCOPE *scope = (tagCILMETASCOPE *)symbol->module->scope;
            int failed = 0;
            IMetaGetCallSiteInfo(scope, token, 0, &kind, &resultSize,
                                 0, 0, 0, 0, 0, 0, &failed);
            if (failed) {
                kind = 0xe;
                resultSize = 0;
            }
            if (kind == TYBT_BLOCK) {
                resultType = g_103f3874;
            } else {
                if (IsStructure(t->type) && kind == TYBT_STRUCT && resultSize == 1)
                    resultSize = t->type.Size();
                resultType = p2type(kind, resultSize, 0, 0);
            }
        }
        break;
    }
    case KIND_ENTRY: {
        tagSYMBOL *function = *t->symbols;
        arg = t->parameters;
        if (function->field_20 & 0x200000) {
            signed char convention = function->info->convention;
            if (convention >= 0 && (convention <= 2 || convention == 4))
                arg = arg->next;
        }
        unsigned kind = function->kind;
        if (kind == TYBT_BLOCK) {
            resultType = g_103f3874;
        } else if (kind == TYBT_GCREF) {
            resultType = g_103f3880;
        } else {
            resultType = p2type(kind, function->size, 0, 0);
            if (IsStructure(resultType))
                resultSize = function->size;
        }
        break;
    }
    case KIND_INTRINSIC: {
        Tuple *value = t->dst;
        arg = t->src;
        if (value && IsSymbol(value)) {
            resultType = value->type;
            if (IsStructure(resultType))
                resultSize = value->kind == 2 ? value->sym->size : resultType.Size();
        } else {
            resultType = g_103f3874;
        }
        break;
    }
    default:
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\tuple.c", 0x1958);
    }
    WidenInteger(resultType);
    RoundStructure(resultType, resultSize);

    int count = 0;
    for (; arg; arg = arg->next) {
        if (!IsSymbol(arg) || (arg->operandFlags & 0x80))
            continue;
        if (IsSymbol(arg) && DefinitionOf(arg) && DefinitionOf(arg)->opcode == 0x553)
            continue;
        int size = 0;
        TupleType type;
        if (count >= 0x401)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\tuple.c", 0x19a3);
        if (IsSymbol(arg) && (arg->sym->flags & 0x40)) {
            type = g_103f3880;
        } else {
            type = arg->type;
            if (IsStructure(type))
                size = type.Size();
            if (t->get_kind() == KIND_ENTRY) {
                size = arg->sym->size;
            } else {
                Tuple *definition = DefinitionOf(arg);
                if (definition->opcode == 0x50d && IsSymbol(definition->src) &&
                    DefinitionOf(definition->src)) {
                    Tuple *source = DefinitionOf(definition->src);
                    if (source && source->kind == KIND_INTRINSIC && source->get_intrinNum() == 0xba0)
                        size = source->src->next->sym->definition->src->value;
                }
            }
        }
        WidenInteger(type);
        RoundStructure(type, size);
        args[count].type = type;
        args[count].size = size;
        count++;
    }
    return EnterCallSignature(0, count, tagCALLSIGNATURETYPE(resultType, resultSize), args);
}

// A second array with a constructor, of other sizes. In the whole program ??_H has many callers and gets its arguments
// from each; were the array above the only one in this file, the compiler would fold its size and count into ??_H.
struct Other {
    Other();
    int field_0[3];
};
void UseOthers(Other *);
void MakeOthers()
{
    Other others[7];
    UseOthers(others);
}
