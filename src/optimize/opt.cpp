// Optimisation passes over the instruction list.
// The few declarations this file needs, at the offsets read off the code.
struct tagSYM;
struct tagBLOCK;

class TupleType {
public:
    // The base type is the five bits at 12..16; comparing it as a bit-field gives the xor/test-mask code.
    union {
        unsigned bits;
        struct {
            unsigned low : 12;
            unsigned base : 5;
            unsigned rest : 15;
        };
    };
    static bool __fastcall EquivType(const TupleType &a, const TupleType &b);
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
    Tuple *field_24;
    int field_28;
    int field_2c;
    Tuple *src;
    Tuple *dst;
    static void Free(Tuple *t);
    static Tuple *FindUse(Tuple *t, Tuple **out);
};

// Helpers whose bodies live in the DLL; only their signatures are needed here.
 static Tuple *UnlinkSrcStatic(Tuple *instr, Tuple *leaf);
 static Tuple *InsertAfterLeafStatic(Tuple *instr, Tuple *after, Tuple *leaf);
 Tuple *__fastcall OptLiftSrc(Tuple *instr, Tuple *src);
 Tuple *__fastcall OptLeftWeightTree(Tuple *t);
 Tuple *__fastcall OptRebuildTuples(Tuple *t);
 Tuple *__fastcall OptInsertConvert(Tuple *instr, Tuple *src);
 void __fastcall Init(Tuple *out, unsigned a, unsigned b, unsigned c);
 void __fastcall SymMakeEquiv(Tuple *sym, unsigned a, unsigned b);
 void __fastcall MapOpcode(Tuple *instr, unsigned code);
 void __fastcall ReplaceSrc(Tuple *instr, Tuple *src);
 void __fastcall Remove(Tuple *instr);
 unsigned short __fastcall OptDemotedIntrinsicNum(Tuple *t);
 Tuple *__fastcall OptDoubleConstMakeSingle(Tuple *t);

// The symbol reached through field_24; its low type bits are at +0x24.
struct OptSym {
    TupleType type;
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    unsigned low_type;
};

// An instruction with the demoted-intrinsic field at +0x48.
struct OptInstr {
    int pad[18];
    unsigned short intrinsic;
};

// @ 0x101dd5d0 exact
unsigned short __fastcall OptDemotedIntrinsicNum(Tuple *t)
{
    unsigned short v = ((OptInstr *)t)->intrinsic;
    switch (v) {
    case 0x11: return 0x10;
    case 0x18: return 0x17;
    case 0x5d: return 0xe6;
    case 0x61: return 0x60;
    case 0x65: return 0x64;
    case 0x69: return 0x68;
    case 0x6b: return 0x6a;
    case 0x6f: return 0x6e;
    case 0x73: return 0x72;
    case 0x7f: return 0x7e;
    case 0x81: return 0x80;
    case 0x83: return 0x82;
    case 0x85: return 0x84;
    case 0x87: return 0x86;
    case 0x89: return 0x88;
    case 0x8b: return 0x8a;
    case 0xae: return 0x150;
    case 0xc3: return 0xe7;
    case 0xc4: return 0xe8;
    default: return 0;
    }
}

// OptPopOpr (0x101ddd50) is in optimize/popopr_ltcg.cpp (FindLeafPrev keeps edx: needs ltcg).

// @ 0x101de130 forced shrinkwrap off
void __fastcall OptRemoveLengthenShorten(Tuple *instr, Tuple *src)
{
    if (instr->opcode != 0x514)
        return;
    Tuple *dst = instr->src;
    if (dst->opcode != 0x514)
        return;
    unsigned short a = (unsigned short)(dst->type.bits & 0xfff);
    unsigned short b = (unsigned short)(instr->type.bits & 0xfff);
    if (b >= a)
        return;
    if (!TupleType::EquivType(instr->type, dst->src->type))
        return;
    // Same base type: the differing bits must all be outside the 12..16 field.
    if (instr->type.base != dst->type.base)
        return;
    Tuple *r = OptLiftSrc(instr, src);
    OptLiftSrc(r, src);
}

// @ 0x101de1d0 forced frame align pad; reg t149 eax; reg prev edi
Tuple *__fastcall OptTreeToTuples(Tuple *t)
{
    Tuple *instr = OptRebuildTuples(OptLeftWeightTree(t));
    unsigned mask = (1u << instr->kind) & 0xffe;
    __assume(mask <= 0xffe); // Materialize the mask rather than folding it into test.
    if (mask) {
        Tuple *use = 0;
        Tuple *prev = instr->field_24->prev;
        Tuple *node = instr;
        instr = prev;
        Tuple::FindUse(prev, &use);
        use->field_28 = node->field_28;
        Tuple::Free(node);
    }
    return instr;
}

// @ 0x101dd810 open other: TLS state, EquivType checks and SymMakeEquiv
Tuple *__fastcall OptFoldConvert(Tuple *instr, Tuple *a)
{
    (void)instr; (void)a;
    return 0;
}

// @ 0x101ddb30 open other: large opcode switch with OptRemoveCvt calls
Tuple *__fastcall OptPopFloatConvert(Tuple *instr, Tuple *a, Tuple *b)
{
    (void)instr; (void)a; (void)b;
    return 0;
}

// @ 0x101ddda0 open other: large opcode switch with Init/SymMakeEquiv calls
Tuple *__fastcall OptPopShortenConvert(Tuple *instr, Tuple *a)
{
    (void)instr; (void)a;
    return 0;
}
