// build: /O2 /GS /Zc:wchar_t-
// Reading a node's type record from the IL stream and turning it into a type of the compiler (getattr.obj).

struct tagFUNC;
struct tagNODE;

struct tagILMAP {
    unsigned char *cursor;
};

enum TyBaseType { TyPointer = 3, TyStruct5 = 5, TyStruct6 = 6, TyStruct7 = 7 };
enum TyFEAlign { DefaultAlign = 0 };

class TupleType {
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
    friend void do_type(tagFUNC *, tagILMAP *, tagNODE *);
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned BaseType() const { return bits >> 12 & 0x1f; }
};

__forceinline void *__cdecl operator new(unsigned, void *place) { __assume(place != 0); return place; }

// What Init does, in line. The __assume's keep the two halves apart, so that the base is masked twice, as in the original.
static __forceinline unsigned Pack(unsigned base, unsigned short size)
{
    unsigned low = size & 0xfff;
    __assume(low < 0x1000);
    unsigned high = (base & 0x1f) << 12;
    __assume(high != 1);
    return low | high;
}

struct tagNODE {
    unsigned op;
    TupleType type;
    unsigned size;                  // 0x08
    unsigned short flags;           // 0x0c
    unsigned structSize;            // 0x10
    char field_14[0x30 - 0x14];
    unsigned char align;            // 0x30
};

struct TypeBits {
    unsigned size : 12;
    unsigned base : 5;
    unsigned rest : 15;
};

struct Module {
    char field_0[0x354];
    int hasTypeIndex;               // 0x354: the record is followed by a type index
    char field_358[0x398 - 0x358];
    unsigned flags398;              // 2: managed types are kept
};

extern __declspec(thread) Module *tls_850;
extern __declspec(thread) TypeBits tls_dca0, tls_dca4;                  // the pointer and the reference type
extern __declspec(thread) int tls_12404, tls_1240c, tls_12414;          // which kinds of managed types were seen
extern const TupleType g_103e7378, g_103e737c, g_103e7380, g_103e7384, g_103e7388;
extern const TupleType g_103e738c, g_103e7390, g_103e7394, g_103e7398;
extern const unsigned short Expdat_nodeattrib[];

long loread(tagILMAP *);
void tiskip(tagILMAP *);
TupleType ParsePackLength(unsigned long, unsigned short, unsigned short);
__declspec(noreturn) void assert(const unsigned short *, int);

static __forceinline unsigned BaseOf(const TypeBits *t) { unsigned base = t->base; __assume(t != 0); return base; }
static __forceinline int *TypeIndexFlag(Module *m) { int *p = &m->hasTypeIndex; __assume(p != 0); return p; }
static __forceinline int HasTypeIndex() { int *p = TypeIndexFlag(tls_850); __assume(p != 0); return *p; }

static __forceinline unsigned char ReadByte(tagILMAP *map)
{
    unsigned char byte = *map->cursor++;
    return byte;
}

// A number of one, two or three bytes; the first byte says how many.
static __forceinline unsigned ReadPacked(tagILMAP *map)
{
    unsigned char first = ReadByte(map);
    if (!(first & 0x80))
        return first;
    unsigned char second = ReadByte(map);
    unsigned low = first;
    if (!(low & 0x40))
        return (unsigned char)(low & 0x7f) << 8 | second;
    unsigned char third = ReadByte(map);
    unsigned value = (second & 0x7f) << 8;
    value |= low & 0x7f;
    return value << 8 | third;
}

// A number in groups of seven bits, the lowest first.
static __forceinline unsigned ReadGroups(tagILMAP *map)
{
    unsigned value = 0;
    int shift = 0;
    unsigned char group;
    do {
        group = ReadByte(map);
        value |= (group & 0x7f) << shift;
        shift += 7;
    } while (group & 0x80);
    return value;
}

// The switch is p2type(kind, size, 0, 0), written here in full: pointers are the common case and have their own test in front.
// @ 0x1007d490 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,35,36,24,25,26,27,28,29,43,33,34,32,37,38,39,40,50,30,31,41,42,44,45,46,48,49,47,51,52/53,54,55,56,58,57,59,60,61,62,63,64,65,66,67; lines docs/forced/1007d490.txt
void do_type(tagFUNC *, tagILMAP *map, tagNODE *node)
{
    unsigned record = ReadPacked(map);
    char kind = (char)(record & 0xf);

    if (record & 0x1000) {
        if (Expdat_nodeattrib[node->op] & 0x400)
            node->flags |= 0x800;
    }
    if (node->op == 0x27)
        node->flags |= 0x4000;
    if (kind == 12) {
        node->flags |= 0x1000;
        if (tls_850->flags398 & 2)
            tls_12404 = 1;
        else
            kind = 3;
    }
    unsigned long size = record >> 4 & 0x1f;
    if (kind == 6 && !size)
        size = loread(map);
    if (HasTypeIndex()) {
        switch (node->op) {
        case 0x0f: case 0x10: case 0x11: case 0x12: case 0x13: case 0x14: case 0x15: case 0x16: case 0x17:
        case 0x18: case 0x19: case 0x27: case 0x2c: case 0x30: case 0x31: case 0x32: case 0x33: case 0x34:
        case 0x35: case 0x36: case 0x3c: case 0x3e: case 0x40: case 0x41: case 0x55: case 0x5a: case 0x5c:
        case 0x77: case 0x8d: case 0x99: case 0x9a: case 0x9b: case 0xa0: case 0xb9: case 0xbd:
            node->size = ReadGroups(map);
            break;
        default:
            tiskip(map);
            break;
        }
    }
    if (node->op == 0x27)
        return;
    unsigned align = record >> 9 & 7;
    {   // p2type(kind, size, 0, 0)
        unsigned baseKind = kind; unsigned packedSize = size;
        TupleType type = g_103e7378;
        if (baseKind != 3) switch (baseKind) {
        case 0:
            type = g_103e7378;
            break;
        case 1:
            type.bits = (size & 0xfff) | 0x1000;
            break;
        case 2:
            type.bits = (size & 0xfff) | 0x2000;
            break;
        case 3:
        case 11:
        case 12:
            type.bits = Pack(BaseOf(&tls_dca0), size);
            break;
        case 4: {
            TupleType t;
            t.Init((TyBaseType)tls_dca4.base, (unsigned short)size, DefaultAlign);
            type = t;
            break;
        }
        case 5:
        case 10: {
            TupleType t;
            t.Init(TyStruct5, (unsigned short)size, DefaultAlign);
            type = t;
            break;
        }
        case 7:
            if (!size) {
                type = g_103e7394;
            } else {
                TupleType t;
                t.Init(TyStruct6, (unsigned short)size, DefaultAlign);
                type = t;
            }
            break;
        case 6:
            if (size >= 0x1000)
                packedSize = 0;
            type.bits = (packedSize & 0xfff) | TyStruct6 << 12;
            break;
        case 13:
            { TupleType t; type = *new (&t) TupleType(ParsePackLength(size, 0, 0)); }
            break;
        case 14: type = g_103e7398; break;
        case 19: type = g_103e737c; break;
        case 18: type = g_103e7380; break;
        case 17: type = g_103e7384; break;
        case 20: type = g_103e7388; break;
        case 21: type = g_103e7390; break;
        case 22: type = g_103e738c; break;
        default:
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\getattr.c", 0x3e4);
        } else
            type.bits = Pack(BaseOf(&tls_dca0), (unsigned short)size);
        node->type = type;
    }
    node->align = (unsigned char)align;
    if (record & 0x10000) {
        node->flags |= 0x2000;
        tls_1240c = 1;
    }
    if (tls_850->flags398 & 2) {
        if ((kind == 3 || kind == 4) && size != 8)
            tls_12414 = 1;
    }
    if (node->type.BaseType() == 6 || node->type.BaseType() == 7)
        node->structSize = size;
}
