// build: ltcg
// Reuse the home of a parameter when its name matches the defining symbol.
#include <string.h>
#include <ctype.h>
#pragma intrinsic(strlen)

enum { KIND_REG = 1 };
struct tagSYM;
// A class with a copy constructor: the original passes a type to MakeSym as such an object.
class TupleType {
public:
    unsigned bits;
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    char pad_e[2];
    TupleType type;
    char pad_14[0x10];
    tagSYM *sym;
    tagSYM *reg;
    Tuple *parameters;
    Tuple *src, *dst;
    static Tuple *MakeSym(unsigned long op, TupleType type, tagSYM *sym);
};

struct Name {
    void *field_0;
    const char *text;
};
struct tagSYM {
    unsigned type;
    Name *name;
    unsigned char kind;
    unsigned char flags;
    char pad_a[2];
    tagSYM *source;
    char pad_10[0x30];
    int home;
};
struct Definition {
    Definition *next;
    unsigned index;
};
struct tagNCOLLIFETIME {
    tagNCOLLIFETIME *next;
    tagSYM *sym;
    char pad_8[0xc];
    Definition *def;
    char pad_18[0x18];
    Tuple *home;
    char pad_34[0x18];
    unsigned flags;
};
struct Options {
    char pad_0[0x396];
    unsigned char flags;
};
struct tagFUNC {
    char pad_0[0x68];
    void *field_68;
    char pad_6c[0x78];
    unsigned char flags;
};
struct ThreadBlock {
    char pad_0[0x850];
    Options *options;
    char pad_854[0xdccc - 0x854];
    tagFUNC *func;
    char pad_dcd0[0xf654 - 0xdcd0];
    Tuple **tuples;
    char pad_f658[0xf6a4 - 0xf658];
    unsigned entryEnd;
    Tuple *entry;
};
__declspec(thread) ThreadBlock tls_0;
// The original reads the thread state again where one plain access would be read once. Reached through a checked pointer
// (State) a field is a value of its own beside the direct read; which read uses which form was found by comparing the code.
static __forceinline ThreadBlock *State()
{
    ThreadBlock *state = &tls_0;
    __assume(state != 0);
    return state;
}
// Kinds 1 and 2: a register or memory operand.
static __forceinline int IsRegOrMem(Tuple *t)
{
    int mask = 1 << t->kind;
    mask &= 6;
    return mask;
}

// @ 0x10065930 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41; speed off; counts entry=10000000 fill L2#3=9849989/19739 L4#1=19740/9850249 L16#1=37254/3425748 L29#1=12389/6182297 L32#1=6169932/12365 L35#1=113173/6056759 L35#3=813473/3377863; reg def$1 esi; reg t449 ecx; reg t450 edx
int __fastcall NColAttemptToReuseParamHome(tagNCOLLIFETIME *life)
{
    if ((tls_0.options->flags & 1) && (tls_0.func->field_68 || (tls_0.func->flags & 1)))
        return 0;
    if (!life->def || life->def->index > tls_0.entryEnd)
        return 0;
    tagSYM *sym = life->sym;
    if (sym->kind != 4 || !sym->name)
        return 0;
    Tuple *def = State()->tuples[life->def->index];
    if (def->dst->kind != KIND_REG || def->dst->sym != sym ||
        def->src->kind != KIND_REG || !def->src->reg || def->src->reg->kind != 1)
        return 0;

    const char *name = sym->name->text;
    unsigned length; // only set, and only read, when there is a name
    if (name) {
        const char *suffix = name - 1 + strlen(name);
        while (suffix > name && *suffix != '$' && isdigit((unsigned char)*suffix))
            --suffix;
        if (suffix == name)
            return 0;
        if (*suffix != '$')
            return 0;
        length = suffix - name;
    }
    tagSYM *param = 0;
    Tuple *p;
    for (p = tls_0.entry->parameters; p; p = p->next) {
        if (IsRegOrMem(p)) {
            param = p->sym;
            const char *candidate = param->source->name->text;
            if (!candidate) {
                if (!name)
                    break;
            } else if (name && strlen(candidate) == length && !strncmp(candidate, name, length)) {
                break;
            }
        }
    }
    if (!p || (param->flags & 2) || param->home)
        return 0;
    param->home = 2;
    life->home = Tuple::MakeSym(0x4fc, p->type, param);
    life->flags |= 0x80;
    return 1;
}
