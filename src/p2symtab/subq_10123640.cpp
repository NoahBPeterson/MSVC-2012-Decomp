// @ 0x10123640 forced 0,1,17,18,21,22,36,35,53,54,55,57,58,59,19,20,56,23,52,33,34,24,25,26,44,45,39,2,3,4,5,7,9,11,13,14,27,29,49,30,31,32,40,28,41,42,37,43,51,50,46,47,48,6,8,10,12,15,38/16
// SsrMapSectionAttributes (p2symtab.obj): the COFF section name and characteristics of a
// segment symbol, by its section type. GetSegmentType is inlined here.

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: volatile T value; };

struct tagMOD;
struct tagSYMBOL;

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[4];
    char *name;                  // 0x04
    char field_8[0x43];          // 0x08
    unsigned char segmentKind;   // 0x4b
    signed char sectionType;     // 0x4c
    char field_4d[5];            // 0x4d
    unsigned long attributes;    // 0x52
    char field_56[8];            // 0x56
    tagSYMBOL *base;             // 0x5e
    unsigned char association;   // 0x62
};
#pragma pack(pop)

struct tagMOD {
    char field_0[0x2e4];
    tagSYMBOL *text;
};

// The thread block at offset 8: the current module at +0x848.
struct TLSSTATE { char field_0[0x848]; tagMOD *module; };
extern __declspec(thread) TLSSTATE tls_8;
// The compiler state at thread offset 0x850.
struct GLOBALSTATE { char field_0[0x388]; unsigned char flags_388; };
extern __declspec(thread) GLOBALSTATE *tls_850;

extern AccessControlled<const char *, ValidateNoWorkerWrite> ConstName;
extern AccessControlled<const char *, ValidateNoWorkerWrite> BssName;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Data;

tagSYMBOL *GetSymbolSegment(tagSYMBOL *);
int IsSegmentType(const char *, const char *);

static __forceinline tagMOD *Module()
{
    TLSSTATE *state = &tls_8;
    __assume(state != 0);
    return state->module;
}

static __forceinline int SectionType(tagSYMBOL *sym)
{
    signed char type = sym->sectionType;
    __assume(sym != 0);
    return type;
}

int __fastcall SsrMapSectionAttributes(tagSYMBOL *seg, char **pname, unsigned long *pflags)
{
    int type = SectionType(seg);
    const char *name = ".text";
    tagSYMBOL *base;
    unsigned char kind;
    unsigned long fl;

    if (type == 1 || type == 0x1d) {
        tagSYMBOL *sym = GetSymbolSegment(seg);
        if (IsSegmentType(sym->name, ".rdata") || IsSegmentType(sym->name, ".xdata") ||
            IsSegmentType(sym->name, ".const"))
            type = 4;
        else if (IsSegmentType(sym->name, ".text"))
            type = 0;
        else if (IsSegmentType(sym->name, ".drectve"))
            type = 0xa;
        else if (IsSegmentType(sym->name, ".sdata"))
            type = 7;
        else if (IsSegmentType(sym->name, ".srdata"))
            type = 5;
        else if (IsSegmentType(sym->name, ".pdata"))
            type = 0xe;
    }
    kind = seg->segmentKind;
    if (kind == 7 && seg->association != 5 && seg->association != 8)
        base = seg->base;
    else
        base = seg;
    // Every type has a body of its own: with shared ones the compiler reads the jump table through a table of bytes.
    switch (type) {
    case 0x0:
        if (base != Module()->text && (kind != 7 || seg->association != 5))
            name = base->name;
        fl = 0x60000020;
        break;
    case 0x1:
        name = ".data";
        if (base != Data.value)
            name = base->name;
        fl = 0xc0000040;
        break;
    case 0x3:
        name = base->name;
        if (name == BssName.value)
            name = ".bss";
        fl = 0xc0000080;
        break;
    case 0x4:
        name = base->name;
        if (name == ConstName.value)
            name = ".rdata";
        fl = 0x40000040;
        break;
    case 0x5:
        name = base->name;
        fl = 0x40000040;
        break;
    case 0xe:
        name = base->name;
        fl = 0x40000040;
        break;
    case 0x10:
        name = base->name;
        fl = 0x40000040;
        break;
    case 0x18:
        name = base->name;
        fl = 0x40000040;
        break;
    case 0x23:
        name = base->name;
        fl = 0x40000040;
        break;
    case 0x6:
        name = base->name;
        fl = 0xc0000080;
        break;
    case 0x24:
        name = base->name;
        fl = 0xc0000080;
        break;
    case 0x7:
        name = base->name;
        fl = 0xc0000040;
        break;
    case 0x22:
        name = base->name;
        fl = 0xc0000040;
        break;
    case 0x9:
        name = seg->name;
        fl = 0x42000040;
        break;
    case 0xa:
        name = seg->name;
        fl = 0xa00;
        break;
    case 0xb:
        name = base->name;
        if (name == "_TLS")
            name = ".tls$";
        fl = 0xc0000040;
        break;
    case 0x11:
        name = ".xdata$x";
        fl = 0x40000040;
        break;
    case 0x12:
        name = base->name;
        fl = 0x60000020;
        break;
    case 0x1b:
        name = base->name;
        fl = 0x60000020;
        break;
    case 0x20:
        name = base->name;
        fl = 0x60000020;
        break;
    case 0x13:
        name = base->name;
        if (name == "$$SYMBOLS")
            name = ".debug$S";
        fl = 0x42000040;
        break;
    case 0x14:
        name = base->name;
        if (name == "$$TYPES") {
            name = ".debug$P";
            if ((tls_850->flags_388 & 0x20) == 0)
                name = ".debug$T";
        }
        fl = 0x42000040;
        break;
    case 0x19:
        name = seg->name;
        fl = 0x40000040;
        break;
    case 0x1d:
        name = seg->name;
        fl = 0x40000040;
        break;
    case 0x1a:
        name = seg->name;
        fl = 0x200;
        break;
    case 0x1f:
        name = seg->name;
        fl = 0x60000020;
        break;
    default:
        __assume(0);
    }
    if (seg->attributes != 0)
        fl = seg->attributes;
    if (pname != 0)
        *pname = (char *)name;
    if (pflags != 0)
        *pflags = fl;
    return 1;
}
