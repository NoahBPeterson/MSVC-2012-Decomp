// build: /GS
// Tuple::GetCallSignature: the types of a call's arguments and result, entered in the table of signatures (tuple.obj).
class TupleType {
public:
    unsigned bits;                                  // bits 0..11: the size, bits 12..16: the base type
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    unsigned short Size() const { return (unsigned short)(bits & 0xfff); }
};
extern TupleType g_103f3874;        // no value
extern TupleType g_103f3880;        // a reference the garbage collector follows

struct tagCALLSIGNATURETYPE {
    TupleType type;
    int size;                       // of a structure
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
    static tagCALLSIGNATURE *EnterCallSignature(unsigned char convention, int count, tagCALLSIGNATURETYPE result,
                                                tagCALLSIGNATURETYPE *args);
    static tagCALLSIGNATURE *GetCallSignature(Tuple *t);
};
TupleType p2type(unsigned kind, unsigned long size, unsigned short, unsigned short);
void IMetaGetCallSiteInfo(tagCILMETASCOPE *scope, unsigned long token, unsigned *, unsigned *kind, unsigned *size,
                          int *, int *, unsigned **const, unsigned **const, tagCORSIG ***const, int, int *failed);
__declspec(noreturn) void assert(const unsigned short *, int);
extern const unsigned short g_1002ba08[];

// The mask in a local, returned by value, keeps the full-width `and` of the original (docs/codegen.md).
static __forceinline int IsSymbol(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline bool IsStructure(const TupleType &type) { return type.BaseType() == 6 || type.BaseType() == 7; }

// What the callee sees: no unsigned integers, none smaller than 4 bytes.
static __forceinline void WidenInteger(TupleType &type)
{
    if ((type.bits & 0x1f000) == 0x2000)
        type.bits = (type.bits & ~0x1f000) | 0x1000;
    if ((type.bits & 0x1f000) == 0x1000 && type.Size() < 4)
        type.bits = (type.bits & ~0xfff) | 4;
}

// A structure's size in whole words, unless that would take it over the 4096 bytes a type can say.
template<class T> static __forceinline void RoundStructure(TupleType &type, int &size)
{
    if (IsStructure(type)) {
        int rounded = (size + 3) & ~3;
        if ((T)size >= 0x1000 || rounded < 0x1000) {
            size = rounded;
            type.bits ^= ((((type.bits & 0xfff) + 3) & 0xfffc) ^ type.bits) & 0xfff;
        }
    }
}

// @ 0x100ebec0 open 81% layout: whole; block order, registers and the counts of the profile are left
tagCALLSIGNATURE *Tuple::GetCallSignature(Tuple *t)
{
    tagCALLSIGNATURETYPE args[0x401];
    tagCALLSIGNATURETYPE result;
    Tuple *arg;
    result.size = 0;

    if (t->kind == 0xe) {
        Tuple *callee = t->src;
        Tuple *value = t->dst;
        arg = callee->next;
        if (value && IsSymbol(value)) {
            result.type = value->type;
            if (IsStructure(result.type))
                result.size = value->kind == 2 ? value->sym->size : result.type.Size();
        } else if (t->flags & 0x80) {
            result.type = g_103f3880;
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
            int failed = 0;
            IMetaGetCallSiteInfo((tagCILMETASCOPE *)symbol->module->scope, token, 0, &kind, (unsigned *)&result.size,
                                 0, 0, 0, 0, 0, 0, &failed);
            if (failed) {
                kind = 0xe;
                result.size = 0;
            }
            if (kind == 7) {
                result.type = g_103f3874;
            } else {
                if (IsStructure(t->type) && kind == 6 && result.size == 1)
                    result.size = t->type.Size();
                result.type = p2type(kind, result.size, 0, 0);
            }
        }
    } else if (t->kind == 0x17) {
        tagSYMBOL *function = *t->symbols;
        arg = t->parameters;
        if (function->field_20 & 0x200000) {
            signed char convention = function->info->convention;
            if (convention >= 0 && (convention <= 2 || convention == 4))
                arg = arg->next;
        }
        unsigned kind = function->kind;
        if (kind == 7) {
            result.type = g_103f3874;
        } else if (kind == 0xc) {
            result.type = g_103f3880;
        } else {
            result.type = p2type(kind, function->size, 0, 0);
            if (IsStructure(result.type))
                result.size = function->size;
        }
    } else if (t->kind == 0x12) {
        Tuple *value = t->dst;
        arg = t->src;
        if (value && IsSymbol(value)) {
            result.type = value->type;
            if (IsStructure(result.type))
                result.size = value->kind == 2 ? value->sym->size : result.type.Size();
        } else {
            result.type = g_103f3874;
        }
    } else {
        assert(g_1002ba08, 0x1958);
    }
    WidenInteger(result.type);
    RoundStructure<unsigned>(result.type, result.size);

    int count = 0;
    for (; arg; arg = arg->next) {
        if (!IsSymbol(arg) || (arg->operandFlags & 0x80))
            continue;
        if (IsSymbol(arg) && arg->sym->definition && arg->sym->definition->opcode == 0x553)
            continue;
        int size = 0;
        TupleType type;
        if (count >= 0x401)
            assert(g_1002ba08, 0x19a3);
        if (IsSymbol(arg) && (arg->sym->flags & 0x40)) {
            type = g_103f3880;
        } else {
            type = arg->type;
            if (IsStructure(type)) {
                size = type.Size();
                if (t->get_kind() == 0x17) {
                    size = arg->sym->size;
                } else {
                    Tuple *definition = arg->sym->definition;
                    if (definition->opcode == 0x50d && IsSymbol(definition->src) &&
                        definition->src->sym->definition) {
                        Tuple *source = definition->src->sym->definition;
                        if (source && source->kind == 0x12 && source->intrinNum == 0xba0)
                            size = source->src->next->sym->definition->src->value;
                    }
                }
            }
        }
        WidenInteger(type);
        RoundStructure<int>(type, size);
        args[count].type = type;
        args[count].size = size;
        count++;
    }
    return EnterCallSignature(0, count, result, args);
}
