// build: /Zc:wchar_t-
// The VEX and XOP prefixes of the x64 code generator.
#include "accessors.h"

class TupleType {
public:
    unsigned bits;                                  // bits 12..16: the base type
    static bool EquivType(const TupleType &a, const TupleType &b);
};

struct tagSYM {
    char field_0[0x20];
    unsigned number;                                // 0x20: 0x90..0x15f are the xmm and ymm registers
    char field_24[8];
    unsigned char encoding;                         // 0x2c: the register's number in an instruction
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                                    // 0x04
    unsigned opcode;                                // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;
    unsigned short field_e;
    TupleType type;                                 // 0x10
    int field_14[5];
    tagSYM *reg;                                    // 0x28
    int field_2c;
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
};

extern const long long Opcode_dope[];
extern const TupleType g_103e8184, g_103e8188, g_103e818c;  // the three 256-bit types
void assert(const unsigned short *, int);
int ThreeByteVexNeeded(Tuple *t, unsigned char rex);
int RequiresWbit(Tuple *t);

// The bits of a REX prefix.
enum { REX_B = 1, REX_X = 2, REX_R = 4, REX_W = 8 };

// The second byte of a three-byte prefix.
struct VexMap {
    unsigned char map : 5;
    unsigned char b : 1;
    unsigned char x : 1;
    unsigned char r : 1;
};

// The last byte of either prefix. The top bit is W in a three-byte prefix and the inverted R in a two-byte one.
struct VexLast {
    unsigned char pp : 2;
    unsigned char l : 1;
    unsigned char vvvv : 4;
    unsigned char w : 1;
};

CHECKED_READ(next)
CHECKED_READ(kind)
CHECKED_READ(src)
CHECKED_READ(reg)

static __forceinline int Is256(Tuple *t)
{
    if (TupleType::EquivType(t->type, g_103e8184) || TupleType::EquivType(t->type, g_103e8188) ||
        TupleType::EquivType(t->type, g_103e818c))
        return 1;
    return 0;
}

static __forceinline int AnyIs256(Tuple *t)
{
    if (Is256(t) || (t->dst && Is256(t->dst)) || (t->src && Is256(t->src)))
        return 1;
    return 0;
}

static __forceinline long long Dope(unsigned opcode)
{
    long long dope = Opcode_dope[opcode];
    __assume(opcode < 0x800);
    return dope;
}

static __forceinline bool HasDope(unsigned opcode, long long mask)
{
    __assume(opcode < 0x800);
    return (Opcode_dope[opcode] & mask) != 0;
}

static __forceinline bool HasVexForm(unsigned op)
{
    return op >= 0x41c && op <= 0x431;
}

#define IS_XMM(t) (Read_kind(t) == 1 && Read_reg(t)->number >= 0x90 && Read_reg(t)->number <= 0x15f)

// Writes the prefix of an AVX or XOP instruction and returns its length.
// @ 0x10250aa0 forced prio out 66
int encodeAVXPrefix(Tuple *t, char *out, unsigned char rex, int w)
{
    VexMap map;
    VexLast last;
    int length;
    int three = ThreeByteVexNeeded(t, rex);
    if (HasDope(t->opcode, 0x100000000LL)) {
        if (HasVexForm(t->opcode))
            *out++ = (char)0xc4;
        else
            *out++ = (char)0x8f;
    } else if (three) {
        *out++ = (char)0xc4;
    } else {
        *out++ = (char)0xc5;
    }
    if (three) {
        length = 3;
        map.r = 1;
        map.x = 1;
        map.b = 1;
        if (HasDope(t->opcode, 0x20000000))
            map.map = 2;
        else if (HasDope(t->opcode, 0x40000000))
            map.map = 3;
        else if (HasDope(t->opcode, 0x10))
            map.map = 1;
        else if (HasDope(t->opcode, 0x200000000LL))
            map.map = 8;
        else if (HasDope(t->opcode, 0x400000000LL))
            map.map = 9;
        else
            map.map = 10;
        if (rex & REX_B)
            map.b = 0;
        if (rex & REX_X)
            map.x = 0;
        if (rex & REX_R)
            map.r = 0;
        *(VexMap *)out = map;
        ++out;
        last.w = 0;
        if (RequiresWbit(t))
            last.w = w;
        else if (rex & REX_W)
            last.w = 1;
    } else {
        length = 2;
        last.w = 1;
        if (rex & REX_R)
            last.w = 0;
    }

    unsigned op = t->opcode;
    Tuple *v;                                       // the operand that goes into vvvv
    if (HasDope(t->opcode, 0x8000000)) {
        switch (op) {
        default:
            if (HasDope(t->opcode, 0x8000000000LL))
                v = t->src->next;
            else
                v = t->src;
            break;
        case 0x44c: case 0x44d: case 0x44e: case 0x44f: case 0x450: case 0x451:
        case 0x452: case 0x453: case 0x454: case 0x455: case 0x456: case 0x457:
            v = t->src;
            if (Read_kind(Read_next(Read_src(t))) == 1)
                v = t->src->next;
            break;
        case 0x3b1: case 0x3b3: case 0x3b4: case 0x3b5: case 0x3b6: case 0x3b7: case 0x3b9: case 0x3ba:
            v = t->src;
            
            if (Read_kind(Read_next(Read_src(t))) == 7 || Read_kind(Read_next(Read_src(t))) == 4 ||
                (Read_kind(Read_next(Read_src(t))) == 3 && Read_next(Read_src(t))->opcode != 0x4fc) ||
                (Read_kind(Read_next(Read_src(t))) == 5 && (Read_next(Read_src(t))->opcode == 0x502 || Read_next(Read_src(t))->opcode == 0x503)))
                v = t->dst;
            break;
        case 0x3b2: case 0x3b8:
        case 0x479: case 0x47a: case 0x47b:
        case 0x47d: case 0x47e: case 0x47f: case 0x480: case 0x481: case 0x482: case 0x483: case 0x484: case 0x485:
            v = t->dst;
            break;
        case 0x4d8: case 0x4d9: case 0x4da: case 0x4db: case 0x4dc: case 0x4dd: case 0x4de: case 0x4df:
            v = t->src->next->next;
            break;
        case 0x476: case 0x4e0: case 0x4e5: case 0x4e6: case 0x4e7:
            v = t->src->next;
            break;
        case 0x4e1:
            v = t->dst->next;
            break;
        }
    } else {
        v = 0;
    }

    switch (op) {
    case 0x414: case 0x415: case 0x416: case 0x417: case 0x41a: case 0x41b: {
        Tuple *dst = t->dst;
        if (!IS_XMM(dst)) {
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\code.c", 0x199);
            __assume(0);
        }
        if ((dst->type.bits & 0x1f000) == 0x5000) {
            v = t->src;
            if (!IS_XMM(v))
                v = dst;
        } else {
            v = dst;
        }
        break;
    }
    case 0x33e: case 0x342: {
        Tuple *dst = t->dst;
        if (IS_XMM(dst) && IS_XMM(Read_src(t))) {
            if ((dst->type.bits & 0x1f000) == 0x5000)
                v = t->src;
            else
                v = dst;
        }
        break;
    }
    }

    if (v)
        last.vvvv = ~v->reg->encoding;
    else
        last.vvvv = 0xf;

    switch (op) {
    case 0x3eb:
        last.l = 0;
        break;
    case 0x4db: case 0x4de:
        last.l = Is256(t->src->next->dst);
        break;
    default:
        last.l = AnyIs256(t);
    }

    long long dope = Dope(op);
    if (dope & 0x100000)
        last.pp = 1;
    else if (dope & 0x8000)
        last.pp = 2;
    else if (dope & 0x200000)
        last.pp = 3;
    else
        last.pp = 0;
    *(VexLast *)out = last;
    return length;
}
