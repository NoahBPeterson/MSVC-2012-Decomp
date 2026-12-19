// Folds a strcmp intrinsic call when both arguments are string literals.
struct tagFUNC;

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &o) : bits(o.bits) {}
};

#pragma pack(push, 1)
struct tagSTRDATA {
    char pad_00[0x0e];
    char *text;            // 0x0e
};
#pragma pack(pop)

struct tagSTRINFO {
    int field_00;          // 0x00
    tagSTRDATA *data;      // 0x04
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char pad_00[0x37];
    tagSTRINFO *str;       // 0x37
};
#pragma pack(pop)

struct tagSYM {
    char pad_00[0x04];
    tagSYMBOL *symbol;     // 0x04
    char pad_08[0x10];
    class Tuple *value;    // 0x18
};

class Tuple {
public:
    char pad_00[0x04];
    Tuple *next;           // 0x04
    char pad_08[0x04];
    unsigned char kind;    // 0x0c
    char pad_0d[0x03];
    TupleType type;        // 0x10
    char pad_14[0x04];
    Tuple *prev;           // 0x18
    char pad_1c[0x08];
    tagSYM *sym;           // 0x24
    char pad_28[0x08];
    Tuple *src;            // 0x30
    Tuple *dst;            // 0x34
    static Tuple *__fastcall MakeIntConst(TupleType type, __int64 val);
    static Tuple *__fastcall MakeUnary(unsigned long op, TupleType type, Tuple *src, Tuple *aux, void (__fastcall *fn)(Tuple *, Tuple *), Tuple *pos);
    static void __fastcall InsertListAfter(Tuple *a, Tuple *b);
};

int __fastcall RdrArgIsStringLiteral(Tuple *arg, unsigned int flags);
int __fastcall RdrStrcmpValue(char *a, char *b, unsigned int flags);
void __fastcall SduRemoveTree(Tuple *t);

// @ 0x101a9b50 open 83% frame: whole body (206B vs 206B); every call and offset matches except two push ecx slots, kind tested via (1<<kind)&6 bitmask, and cold block placement
Tuple *__fastcall RdrConstStrcmpIntrinsic(tagFUNC *func, Tuple *call, unsigned int flags)
{
    Tuple *arg1 = call->src->sym->value->prev->src;
    Tuple *arg2 = call->src->next->sym->value->prev->src;
    (void)func;
    if (!RdrArgIsStringLiteral(arg1, flags) || !RdrArgIsStringLiteral(arg2, flags))
        return call;
    char *s1 = arg1->sym->symbol->str->data->text;
    char *s2 = arg2->sym->symbol->str->data->text;
    Tuple *val = Tuple::MakeIntConst(call->type, RdrStrcmpValue(s1, s2, flags));
    Tuple *res = Tuple::MakeUnary(0x510, call->type, call->dst, val, Tuple::InsertListAfter, call);
    Tuple *dst = call->dst;
    if ((dst->kind == 1 || dst->kind == 2) && dst->sym->value) {
        res->dst->sym->value = res;
        SduRemoveTree(call);
    }
    return res;
}
