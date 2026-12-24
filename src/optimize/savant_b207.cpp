// Functions for batch 207: OptTryBinPopCvt (optimize.obj), IMetaOpenScope (imeta.obj) and
// WvmGetUnsupportedIntrinsicFromMSIL (mdmiscw.obj). Each object sees its own layout of the shared
// records, so every function declares what it needs here.
// build: /GS

enum TyBaseType { };
enum TyFEAlign { };

class TupleType {
public:
    unsigned bits;                  // bits 0..11: size, 12..16: base type
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    static bool __fastcall EquivType(const TupleType &a, const TupleType &b);
    int IsLessPreciseThan(TupleType other) const;
    TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }
private:
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
};

struct tagSYM;

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                 // 0x10
    int field_14;
    Tuple *prev;                    // 0x18
    void *block;                    // 0x1c
    unsigned short line;            // 0x20
    unsigned short field_22;
    union { tagSYM *sym; int field_24; };                     // 0x24
    union {
        __int64 value;
        struct { tagSYM *reg; int field_2c; };
    };                                                       // 0x28
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    char pad_38[0x10];
    union { unsigned short field_48; unsigned short intrinNum; };  // 0x48
    static void __fastcall DetachInstrMemRefRegs(Tuple *t);
    static __int64 FixIval(__int64 value, TupleType type);
    static Tuple *__fastcall MakeTmpBinary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                           void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *__fastcall AppendSrc(Tuple *t, Tuple *src);
    static Tuple *__fastcall UnlinkSrc(Tuple *t, Tuple *src);
};

struct tagSYM {
    char field_0[0xc];
    tagSYM *base;                   // 0x0c
    int field_10;                   // 0x10
    int field_14;
    Tuple *field_18;                // 0x18
};

extern const unsigned short g_1002a638[];
__declspec(noreturn) void __fastcall assert(const unsigned short *expr, int line);

Tuple *__fastcall OptLiftSrc(Tuple *, Tuple *);
Tuple *__fastcall OptPopCvt(Tuple *, Tuple *, TupleType, Tuple *);
Tuple *__fastcall OptPushShortConvertWayDown(Tuple *, Tuple *);
void __fastcall SymFree(tagSYM *);
tagSYM *__fastcall SymMakeTmpReg(TupleType);
void __fastcall SymSetSyDef(tagSYM *, Tuple *);

static __forceinline int IsOneOf(Tuple *t)
{
    int mask = (1 << t->kind) & 0xffe;
    return mask;
}

static __forceinline int IsSigned(TupleType type)
{
    int isSigned = (type.bits & 0x1f000) == 0x1000;
    return isSigned;
}
static __forceinline int SameSign(TupleType a, TupleType b)
{
    int first = IsSigned(a);
    int second = IsSigned(b);
    return first == second;
}

// The constant s can have the type of the conversion: give it that type. A constant that only fits
// unsigned makes the type unsigned under a right shift of a signed value.
static __forceinline int PopCvtOfConstant(Tuple *instr, Tuple *s, TupleType &type)
{
    TupleType newType = type;
    if (instr->opcode == 0x531 && (instr->type.bits & 0x1f000) == 0x1000
        && Tuple::FixIval(s->value, newType) != s->value)
        newType = TupleType((TyBaseType)2, (unsigned short)(type.bits & 0xfff), (TyFEAlign)0);
    if (Tuple::FixIval(s->value, newType) != s->value)
        return 0;
    s->type = newType;
    type = newType;
    return 1;
}

// @ 0x1004beb0 open 97% layout: everything but one branch agrees with `conv Init dead=3; frame align pad; reg first ecx; reg second eax; reg t546 ecx; reg t547 ecx` and layout 0,1,2,3,8,13,14,19,29,30,36,4,16,17,18,35,9,10,11,12,5,6,7,20,21,22,23,28,15,31,32,33,24,26,27,25/34: when the operand is no conversion (opcode not 0x514) the original goes through the reload of src that the other failures share, ours jumps past it (eax still holds src there). Forcing src, a barrier, __assume and other shapes of the loop do not change it
Tuple *__fastcall OptTryBinPopCvt(Tuple *instr, Tuple *src, TupleType type, Tuple *parent)
{
    for (Tuple *s = instr->src; s; s = s->next) {
        if (s == src)
            continue;
        if (s->kind == 7
            || (s->opcode == 0x514 && !type.IsLessPreciseThan(s->src->type)
                && SameSign(type, s->src->type))) {
            if (s->kind == 7) {
                if (!PopCvtOfConstant(instr, s, type))
                    continue;
            } else {
                if (!(s->opcode == 0x514 && !type.IsLessPreciseThan(s->src->type)))
                    assert(g_1002a638, 0x914);
                Tuple *inner = s->src;
                if (TupleType::EquivType(inner->type, type)) {
                    s = OptLiftSrc(s, instr);
                } else {
                    s->type = type;
                    Tuple *dst = s->dst;
                    SymFree(dst->sym);
                    tagSYM *tmp = SymMakeTmpReg(type);
                    dst->sym = tmp;
                    dst->type = type;
                    if (tmp->base->field_10)
                        SymSetSyDef(tmp, s);
                    else
                        tmp->field_18 = s;
                    s = OptPushShortConvertWayDown(s, instr);
                }
            }
        } else
            continue;
        if (!instr->src->next->next)
            return OptPopCvt(instr, src, type, parent);
        Tuple::UnlinkSrc(instr, s);
        Tuple::UnlinkSrc(instr, src);
        Tuple *t = Tuple::MakeTmpBinary(instr->opcode, instr->type, s, src, 0, 0);
        if (!IsOneOf(t)) {
            Tuple::DetachInstrMemRefRegs(t);
            *(unsigned char *)&t->sym = 2;
        }
        Tuple::AppendSrc(instr, t);
        OptPopCvt(t, src, type, instr);
        return instr;
    }
    return 0;
}

// ---------------------------------------------------------------------------
// IMetaOpenScope: open the metadata of the file being compiled and hook up its
// reader, emitter and assembly import.
// ---------------------------------------------------------------------------

struct _GUID;
struct VARIANT {
    unsigned short vt;
    unsigned short wReserved1, wReserved2, wReserved3;
    union {
        unsigned long ulVal;
        __int64 llVal;
    };
};
enum { VT_UI4 = 0x13 };

class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern int g_103f9990;

struct IMetaUnknown {
    virtual long __stdcall QueryInterface(const _GUID &, void **) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};

// The metadata dispenser: OpenScope at slot 5 and SetOption at slot 6.
struct IMetaDataDispenser : IMetaUnknown {
    virtual long __stdcall slot3() = 0;
    virtual long __stdcall slot4() = 0;
    virtual long __stdcall OpenScope(const unsigned short *path, unsigned reserved, unsigned flags,
                                     const _GUID &iid, void **out) = 0;
    virtual long __stdcall SetOption(const _GUID &option, VARIANT *value) = 0;
};
extern IMetaDataDispenser *g_103fa950;

// The reader of the opened metadata; slot 55 finds an assembly reference by name and
// slot 60 defines one.
struct IMetaReader : IMetaUnknown {
#define VS(n) virtual void __stdcall vf##n() = 0;
    VS(3) VS(4) VS(5) VS(6) VS(7) VS(8) VS(9)
    VS(10) VS(11) VS(12) VS(13) VS(14) VS(15) VS(16) VS(17) VS(18) VS(19)
    VS(20) VS(21) VS(22) VS(23) VS(24) VS(25) VS(26) VS(27) VS(28) VS(29)
    VS(30) VS(31) VS(32) VS(33) VS(34) VS(35) VS(36) VS(37) VS(38) VS(39)
    VS(40) VS(41) VS(42) VS(43) VS(44) VS(45) VS(46) VS(47) VS(48) VS(49)
    VS(50) VS(51) VS(52) VS(53) VS(54)
    virtual long __stdcall FindAssemblyRef(unsigned token, const unsigned short *name,
                                           unsigned *found) = 0;
    VS(56) VS(57) VS(58) VS(59)
    virtual long __stdcall DefineAssemblyRef(unsigned ref, const unsigned short *name,
                                             void *hash, unsigned hashSize) = 0;
#undef VS
};

// The assembly import: slot 4 reads one reference, slot 8 enumerates them and slot 15
// closes the enumeration.
struct IAssemblyImport : IMetaUnknown {
#define VS(n) virtual void __stdcall vf##n() = 0;
    VS(3)
    virtual long __stdcall GetAssemblyRefProps(unsigned token, void **key, unsigned *keySize,
                                               unsigned short *name, unsigned nameSize,
                                               unsigned *flags, void **hash, unsigned *hashSize,
                                               unsigned *flags2, unsigned reserved) = 0;
    VS(5) VS(6) VS(7)
    virtual long __stdcall EnumAssemblyRefs(unsigned *handle, unsigned *tokens, unsigned max,
                                            unsigned *count) = 0;
    VS(9) VS(10) VS(11) VS(12) VS(13) VS(14)
    virtual long __stdcall CloseEnum(unsigned handle) = 0;
#undef VS
};

struct tagCILMETASCOPE {
    char field_0[0x18];
    IMetaReader *metadata;          // 0x18
    IMetaUnknown *emit;             // 0x1c
    IAssemblyImport *assembly;      // 0x20
    char field_24[0xc];
    unsigned char field_30;         // 0x30: bit 0 set: the old metadata format, bit 1: refs defined
};

extern "C" const _GUID _IID_IMetaDataImport;
extern "C" const _GUID _IID_IMetaDataImport2;
extern "C" const _GUID _IID_IMetaDataEmit;
extern "C" const _GUID _IID_IMetaDataEmit2;
extern "C" const _GUID _IID_IMetaDataAssemblyImport;
extern "C" const _GUID _MetaDataSetUpdate;
extern const unsigned short g_1001a7a4[];      // L"mscorlib"
extern const unsigned short g_1001a7b8[];      // L"System.Runtime"
extern const unsigned short *g_1001d4fc[3];    // the security transparent assemblies

void __cdecl fatal(int code, ...);

static __inline int WStrCmp(const unsigned short *a, const unsigned short *b)
{
    while (*a == *b) {
        if (!*a)
            return 0;
        a++, b++;
    }
    return *a < *b ? -1 : 1;
}

// @ 0x1013e0b0 open 82% regalloc: path and the enum handle land in different slots and the inline name compare is not unrolled by two; schedule: the profile moves the retry and the fatal blocks out of line
void __fastcall IMetaOpenScope(tagCILMETASCOPE *scope, char *path, unsigned flags)
{
    unsigned extra = (~scope->field_30) & 1;
    VARIANT value;
    value.vt = VT_UI4;
    value.ulVal = 4;
    if (g_103fa950->SetOption(_MetaDataSetUpdate, &value) < 0)
        fatal(0x161);
    long hr = g_103fa950->OpenScope((unsigned short *)path, flags, extra,
                                    _IID_IMetaDataImport2, (void **)&scope->metadata);
    if (hr < 0) {
        hr = g_103fa950->OpenScope((unsigned short *)path, flags, extra,
                                   _IID_IMetaDataImport, (void **)&scope->metadata);
        if (hr < 0)
            fatal(0x161);
        g_103f9990 = 1;
        if (Ltcg.value)
            fatal(0x17f);
    }
    hr = scope->metadata->QueryInterface(g_103f9990 ? _IID_IMetaDataEmit : _IID_IMetaDataEmit2,
                                         (void **)&scope->emit);
    if (hr < 0)
        fatal(0x161);
    hr = scope->metadata->QueryInterface(_IID_IMetaDataAssemblyImport, (void **)&scope->assembly);
    if (hr < 0)
        fatal(0x161);
    for (unsigned i = 0; i < 0xc; i += 4) {
        if (!scope->assembly)
            continue;
        unsigned e = 0;
        unsigned n, tokens[4];
        do {
            hr = scope->assembly->EnumAssemblyRefs(&e, tokens, 4, &n);
            if (hr < 0 || n == 0) {
                if (e)
                    scope->assembly->CloseEnum(e);
                break;
            }
            unsigned refFlags = 0;
            for (unsigned j = 0; j < n; j++) {
                unsigned short name[0x20];
                if (scope->assembly->GetAssemblyRefProps(tokens[j], 0, 0, name, 0x20, &refFlags,
                                                         0, 0, 0, 0) < 0)
                    continue;
                if (refFlags != 9 || WStrCmp(name, g_1001a7a4) != 0)
                    continue;
                unsigned found;
                if (scope->metadata->FindAssemblyRef(tokens[j], g_1001a7b8, &found) < 0)
                    continue;
                if (scope->metadata->DefineAssemblyRef(found, g_1001d4fc[i], 0, 0) == 0) {
                    scope->assembly->CloseEnum(e);
                    scope->field_30 |= 2;
                    return;
                }
            }
        } while (1);
    }
}

// ---------------------------------------------------------------------------
// WvmGetUnsupportedIntrinsicFromMSIL: the flags of an intrinsic that the MSIL
// back end cannot handle.
// ---------------------------------------------------------------------------

// One entry of the intrinsic table (Intrin_attrs), 0x18 bytes.
struct tagINTR_INFO {
    unsigned attrs;                 // 0x00
    unsigned field_4;               // 0x04
    char rest[0x10];
};
extern tagINTR_INFO Intrin_attrs[];

extern AccessControlled<int, ValidateNoWorkerWrite> DeferredDiagnosticPragma;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

struct tagGLOBALSTATE {
    char field_0[0x398];
    unsigned char field_398;
};
extern __declspec(thread) tagGLOBALSTATE *tls_850;

// The attributes of an intrinsic, with the second word handed back.
static __inline unsigned IntrinAttrs(unsigned n, unsigned *extra)
{
    tagINTR_INFO *info = &Intrin_attrs[n];
    *extra = info->field_4;
    return info->attrs;
}

// @ 0x101ad250 open 64% regalloc: the intrinsic classification is computed once and kept in ebx where the original reloads Intrin_attrs at each site; schedule: the FWvmSafe and TLS cases fold into one switch tree
int __fastcall WvmGetUnsupportedIntrinsicFromMSIL(Tuple *t)
{
    int result = 0;
    unsigned n = t->intrinNum;
    unsigned extra;
    unsigned attrs = IntrinAttrs(n, &extra);
    do {
        if (DeferredDiagnosticPragma.value) {
            if (FWvmSafe.value) {
                attrs = IntrinAttrs(n, &extra);
                if (!(attrs & 0x8000000)) {
                    result = 0x40;
                    break;
                }
            }
            if (tls_850->field_398 & 1) {
                attrs = IntrinAttrs(n, &extra);
                if (!(attrs & 0x4000000)) {
                    result = 0x40;
                    break;
                }
            }
            if (!(attrs & 0x10000000)) {
                if (n >= 0xdc && (n <= 0xdd || n == 0x221))
                    result = 0x100;
                else
                    result = 0x40;
            }
        } else {
            attrs = IntrinAttrs(n, &extra);
            if ((attrs & 0x1c000000) || (attrs & 0x4000000)) {
                switch (n) {
                case 0x10: case 0x17: case 0x60: case 0x64: case 0x68: case 0x6a:
                case 0x6e: case 0x72: case 0x7e: case 0x80: case 0x82: case 0x84:
                case 0x86: case 0x87: case 0x88: case 0x89: case 0x8a: case 0x8b:
                case 0xa8: case 0xa9: case 0xaf: case 0xb0:
                case 0xe0: case 0xe1: case 0xe6: case 0xe7: case 0xe8:
                case 0x150: case 0x221: case 0x5fd: case 0xbb2:
                    if (FWvmSafe.value) {
                        result = 0x40;
                        break;
                    }
                    continue;
                case 0xdc: case 0xdd:
                    if (!(tls_850->field_398 & 1))
                        result = 0x100;
                    continue;
                case 0x610:
                    if (!(tls_850->field_398 & 1)) {
                        result = 0x40;
                        break;
                    }
                    continue;
                }
            } else {
                result = 0x40;
            }
        }
        break;
    } while (0);
    if (attrs & 0x40000)
        result |= 0x800;
    if (!DeferredDiagnosticPragma.value) {
        switch (attrs & 0xf) {
        case 1: case 2: case 4:
            result |= 0x40;
            break;
        }
    }
    return result;
}


