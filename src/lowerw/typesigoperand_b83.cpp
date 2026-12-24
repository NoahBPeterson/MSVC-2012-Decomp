// build: ltcg
// The type signature of an operand, for code that is compiled to IL (/clr).
#include <string.h>

struct tagMOD;
enum CorElementType { ELEMENT_TYPE_FNPTR = 0x1b };

// A signature: its length, then its bytes.
struct tagCORSIG {
    int length;                // 0x00
    unsigned char data[1];     // 0x04
};

struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags_20;         // 0x20
    char field_24[0x1b];
    unsigned char flags_3f;    // 0x3f
};

class Tuple;

struct tagMETHOD {
    char field_0[0x10];
    unsigned token;            // 0x10
};

struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;         // 0x04
    int field_8;               // 0x08
    tagSYM *field_c;           // 0x0c
    int field_10;              // 0x10
    int field_14;              // 0x14
    Tuple *definition;         // 0x18
    char field_1c[0x38];
    tagMETHOD *method;         // 0x54
};

class Tuple {
public:
    void *vtable;              // 0x00
    Tuple *next;               // 0x04
    unsigned opcode;           // 0x08
    unsigned char kind;        // 0x0c
    unsigned char flags;       // 0x0d
    unsigned char field_e;     // 0x0e
    unsigned char condition;   // 0x0f
    int field_10;              // 0x10
    int field_14;              // 0x14
    Tuple *prev;               // 0x18
    int field_1c;              // 0x1c
    int field_20;              // 0x20
    tagSYM *sym;               // 0x24
    __int64 value;             // 0x28
    Tuple *src;                // 0x30
    Tuple *dst;                // 0x34
    int field_38[4];           // 0x38
    unsigned short intrinsic;  // 0x48
};

struct ThreadState {
    char field_0[0x850];
    tagMOD *module;            // 0x850
};
__declspec(thread) ThreadState tls_0;

char *getmem(unsigned pool, unsigned size);
tagCORSIG *WvmGetTypeSigSrc(Tuple *t);
tagCORSIG *WvmGetTypeSigSymSrc(Tuple *t);
tagCORSIG *WvmGetTypeSigCallSrc(Tuple *t);
tagCORSIG *WvmGetTypeSigIntrinsic(Tuple *t, int flag);
unsigned char *WvmCorsigSkipCMod(tagCORSIG *sig);
tagCORSIG *ModGetCorSig(tagSYMBOL *symbol, int flag);
tagCORSIG *WvmGetAddrOfSig(tagCORSIG *sig, int flag);
tagCORSIG *IMetaGetTypeSigFromToken(tagMOD *mod, unsigned token, int flag, CorElementType type);

// A symbol (kind 1 or 2) with one definition.
static __forceinline int IsSymbol(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    int mask = 1 << kind & 6;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline Tuple *DefinitionOf(tagSYM *sym)
{
    Tuple *definition = sym->definition;
    __assume(sym != 0);
    return definition;
}
#define HAS_DEFINITION(t) (IsSymbol(t) && DefinitionOf((t)->sym))
static __forceinline unsigned HasSignature(tagSYMBOL *symbol)
{
    unsigned bit = symbol->flags_3f >> 5 & 1;
    __assume(symbol != 0);
    return bit;
}

static __forceinline unsigned TokenOf(tagMETHOD *method)
{
    unsigned token = method->token;
    __assume(method != 0);
    return token;
}

// The branch counts in the marker are guessed from the original's block order: native code never gets here, so none
// could be measured. The one-shot loop below stands for leaving the case early without a second return.
// @ 0x100f1c70 forced 0,9,10,11,12,13,14,15,21~,8,18,19,1,2,3,4,5,6,7,20,16,17,24,25,22~/28,29,30,31,32,33,34,35,36,37,26,23,27,38,39,40,41,42,43,44,46,47,48,45; counts entry=1000 fill @5=400 @6=600 @13=100 @14=500 @21=400 @22=100 @29=300 @30=100 @37=50 @38=250 @41=50 @42=200 @45=50 @46=150 @49=100 @50=50 @57=500 @58=0 @61=0 @62=0 @69=0 @70=0 @77=0 @78=0 @81=0 @82=0 @89=0 @90=0 @97=0 @98=0 @105=0 @106=0 @109=0 @110=0 @113=0 @114=0 @121=400 @122=100 @129=400 @130=0 @133=0 @134=0 @141=0 @142=0 @157=400 @158=0 @169=400 @170=0 @173=0 @174=0 @181=0 @182=0 @189=0 @190=0 @193=0 @194=0 @201=0 @202=0 @209=0 @210=0 @217=0 @218=0 @221=200 @222=200 @225=100 @226=100 @229=100 @230=0; speed off; shrinkwrap off
tagCORSIG *WvmGetTypeSigOperand(Tuple *t)
{
    tagCORSIG *sig = 0;
    if (HAS_DEFINITION(t)) {
        Tuple *def = DefinitionOf(t->sym);
        if (def->opcode == 0x545)
            sig = WvmGetTypeSigCallSrc(def);
        else if (def->opcode == 0x553)
            sig = WvmGetTypeSigIntrinsic(def, 1);
        else if (def->opcode == 0x52c || def->opcode == 0x52d || def->opcode == 0x510 || def->opcode == 0x525)
            return WvmGetTypeSigSrc(def);
    } else if (t->kind == 6 && (!t->src || HAS_DEFINITION(t->src)) && (!t->dst || HAS_DEFINITION(t->dst))) {
        Tuple *def = DefinitionOf(t->src->sym);
        if (def->opcode != 0x553 || (def->intrinsic != 0xba7 && def->intrinsic != 0xba5))
            return 0;
        sig = WvmGetTypeSigIntrinsic(def, 0);
    } else if (t->kind == 2) {
        sig = WvmGetTypeSigSymSrc(t);
    } else if (t->kind == 6 && t->flags & 0x80) {
        // The signature of a pointer without the pointer.
        tagCORSIG *pointer = WvmGetTypeSigSymSrc(t->src);
        if (!pointer)
            return 0;
        unsigned char *p = WvmCorsigSkipCMod(pointer);
        int length = pointer->length - (int)p + (int)pointer + 3;
        sig = (tagCORSIG *)getmem(0, length + 4);
        memcpy(sig->data, p + 1, length);
        sig->length = length;
    } else if (t->kind == 4) {
        sig = IMetaGetTypeSigFromToken(tls_0.module, TokenOf(t->sym->method), 1, ELEMENT_TYPE_FNPTR);
    } else if (t->kind == 3) {
        tagSYM *sym = t->sym;
        // A one-byte signature counts only when the symbol is its own field_c; then, and without one, the source has it.
        do {
            if (sym->symbol && HasSignature(sym->symbol)) {
                tagCORSIG *own = ModGetCorSig(sym->symbol, 1);
                if (own->length != 1) {
                    sig = own;
                } else {
                    if (sym != sym->field_c)
                        break;
                    sig = WvmGetTypeSigSymSrc(t);
                    if (!sig)
                        break;
                }
            } else {
                sig = WvmGetTypeSigSymSrc(t);
                if (!sig)
                    break;
            }
            sig = WvmGetAddrOfSig(sig, sym->symbol->flags_20 & 0x1000000);
        } while (0);
    } else if (t->kind == 7 && t->flags & 0x80) {
        if (t->value == 0)
            return 0;
    }
    return sig;
}
