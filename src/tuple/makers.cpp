// Tuple constructors.
struct tagSYM;
struct tagBV;
struct tagBLOCK;

enum tagMEMPOOL { MP_HEAP = 0 };

class TupleType {
public:
    unsigned bits;                                  // bits 12..16: the base type
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    unsigned short line;
    unsigned short field_22;
    int field_24;
    int field_28;
    int field_2c;
    Tuple *src;
    Tuple *dst;

private:
    static void *__fastcall operator new(unsigned n, tagMEMPOOL pool);

public:
    static Tuple *MakeTextConst(char *text);
    static Tuple *MakePhysRegTmpVar(unsigned long reg, TupleType type);
    static Tuple *MakeSplit(tagBV *bv);
    static Tuple *MakeReg(unsigned long reg, TupleType type, tagSYM *a, tagSYM *b);
};

tagSYM *__fastcall SymMakeTmpVar(TupleType type);
unsigned long __fastcall MapOpcode(unsigned long op);

__declspec(noinline) void * __fastcall Tuple::operator new(unsigned n, tagMEMPOOL pool) { (void)n; (void)pool; return 0; }

extern char g_1002bab4;               // the address of the TextConstTuple vtable
extern char g_1002ba68;               // the address of the SplitPointTuple vtable
extern TupleType g_103f3878;
extern __declspec(thread) char tls_8[];
extern __declspec(thread) unsigned short tls_dcbc;

// @ 0x101e77b0 forced frame align pad
Tuple * __fastcall Tuple::MakeTextConst(char *text)
{
    Tuple *newed = (Tuple *)Tuple::operator new(0x28, MP_HEAP);
    Tuple *t;
    if (newed) {
        t = newed;
        t->kind = 9;
        *(void **)t = (void *)&g_1002bab4;
    } else {
        t = 0;
    }
    t->opcode = MapOpcode(0x4fa);
    unsigned typeBits = g_103f3878.bits;
    t->field_24 = (int)text;
    t->type.bits = typeBits;
    return t;
}

// @ 0x101e76e0 exact
Tuple * __fastcall Tuple::MakePhysRegTmpVar(unsigned long reg, TupleType type)
{
    char *base = tls_8;
    char *element = *(char **)(base + 0x113ec) + reg * 100;
    tagSYM *tmp = SymMakeTmpVar(type);
    return MakeReg(0x4fb, type, tmp, (tagSYM *)element);
}

// @ 0x101e7750 exact
Tuple * __fastcall Tuple::MakeSplit(tagBV *bv)
{
    Tuple *newed = (Tuple *)Tuple::operator new(0x34, MP_HEAP);
    Tuple *t;
    if (newed) {
        t = newed;
        t->kind = 0x1b;
        *(void **)t = (void *)&g_1002ba68;
    } else {
        t = 0;
    }
    t->opcode = MapOpcode(0x594);
    Tuple *result = t;
    t->line = tls_dcbc;
    t->field_28 = (int)bv;
    return result;
}
