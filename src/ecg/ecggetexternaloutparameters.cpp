// Gives the set of stack parameters that hold a function's external out parameters.
struct tagMOD;
struct tagSYMBOL;
struct tagCALLGRAPHNODE;
class Tuple;
struct tagRICHTYPE;
enum tagMEMPOOL { POOL_FUNC = 8, POOL_WPA = 0x12 };
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    unsigned __int64 bits;
    tagSBV *next;
};
#pragma pack(pop)
struct tagBV {
    union { tagSBV *head; tagBV *nextFree; };
    signed char pool;
};
struct tagSBVNEXTPOS { unsigned state[3]; };
struct TypeModifier {
    unsigned flags;
    TypeModifier *next;
};
struct TypeList {
    tagRICHTYPE *type;
    TypeList *next;
};
struct tagRICHTYPE {
    unsigned long id;
    unsigned kind : 8;
    char field_8[8];
    union { tagRICHTYPE *pointee; TypeModifier *modifiers; TypeList *bases; };
    tagRICHTYPE *base;
    char field_18[0xc];
    unsigned derivedSize;
    tagBV *related;
    tagBV *closure;
};
struct TemporaryCallee {
    TemporaryCallee *next;
    tagCALLGRAPHNODE *node;
    tagSYMBOL *symbol;
};
struct tagVirtualCalleeMapEntry {
    unsigned type;
    unsigned long offset;
    tagSYMBOL *symbol;
    tagSYMBOL *target;
    union { TemporaryCallee *callees; tagSYMBOL *second; };
    unsigned flags;
};
struct CallGraphInfo {
    char field_0[8];
    tagBV *outParams;
};
#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char field_0[0x96];
    CallGraphInfo *info;
    char field_9a[0x19];
    unsigned flags;
    char field_b7[0x18];
    int size;
    char field_d3[0x21];
    unsigned short firstSite, endSite;
    tagVirtualCalleeMapEntry *sites;
    unsigned field_fc;
};
struct tagSYMBOL {
    tagSYMBOL *link;
    const char *name;
    tagMOD *module;
    char field_c[0x1c];
    unsigned long id;
    unsigned field_2c;
    tagRICHTYPE *type;
    unsigned char kind;
    char field_35[6];
    unsigned flags;
    char field_3f[0xd];
    unsigned char field_4c;
    char field_4d[0xb];
    tagCALLGRAPHNODE *node;
};
#pragma pack(pop)
struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[0x17];
    int number;
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind, flags;
    char field_e[6];
    unsigned field_14;
    char field_18[0x10];
    tagSYM *reg;
    Tuple *params;
    char field_30[0x13];
    unsigned char callFlags;
    char field_44[8];
    unsigned short site;
    static Tuple *FindNext(Tuple *, unsigned char);
};
struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    struct Blocks {
        struct Block { char field_0[0x1c]; Tuple *first; } *entry;
    } *blocks;
};
struct TLSSTATE { char field_0[0x114d4]; unsigned field_114d4; };
extern __declspec(thread) TLSSTATE tls_8;
extern const unsigned long RegAttrib[];
unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);
tagBV *FbvCreate(tagMEMPOOL, unsigned long);
void FbvSetBit(tagBV *, unsigned long);
unsigned char FbvIsEmpty(tagBV *);
static __forceinline unsigned ParamCount()
{
    TLSSTATE *state = &tls_8;
    __assume(state != 0);
    return state->field_114d4;
}
// @ 0x10137800 forced 0,1,16,2,14,3,4,5,6,7,8,12,13,15/9,10,11; frame align pad; reg t249 edx; reg s21 edx
tagBV *ECGGetExternalOutParameters(tagFUNC *func)
{
    tagCALLGRAPHNODE *node = func->symbol->node;
    tagBV *result = 0;
    if (node && node->info->outParams) {
        tagBV *bits = FbvCreate(POOL_FUNC, ParamCount() + 1);
        Tuple *entry = Tuple::FindNext(func->blocks->entry->first, 0x17);
        tagSBVNEXTPOS pos;
        for (unsigned long i = SbvNextEx(node->info->outParams, &pos); i != ~0ul; i = SbvNextEx(0, &pos)) {
            unsigned number = 1;
            Tuple *p;
            for (p = entry->params; p; p = p->next)
                if (number++ == i)
                    break;
            if (p && (1 << p->kind & 0x66)) {
                if (p->kind == 1 && p->reg && p->reg->kind == 1 && (RegAttrib[p->reg->number] & 4))
                    continue;
                FbvSetBit(bits, p->field_14 >> 2);
            }
        }
        result = FbvIsEmpty(bits) ? 0 : bits;
    }
    return result;
}
