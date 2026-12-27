// build: ltcg /GS /Oi /Zc:wchar_t-
// interf.obj: the shape of an address expression (register allocation).
#include "tuple.h"
#include "accessors.h"
#include <string.h>

struct tagSYMBOL {
    char pad_0[0x34];
    unsigned char field_34;                          // 0x34
};

struct tagSYM {
    int field_0;                                     // 0x00
    tagSYMBOL *fe;                                   // 0x04
    unsigned char kind;                              // 0x08
    unsigned char flags;                             // 0x09
    unsigned char field_a;                           // 0x0a
    char field_b;                                    // 0x0b
    tagSYM *field_c;                                 // 0x0c
    tagSYM *field_10;                                // 0x10
    int field_14;                                    // 0x14
    Tuple *field_18;                                 // 0x18
    char field_1c[4];                                // 0x1c
    int field_20;                                    // 0x20
    char field_24[0x10];                             // 0x24
    int field_34;                                    // 0x34
    struct SymInfo *field_38;                        // 0x38
};

struct SymInfo {
    int field_0;                                     // 0x00
    int field_4;                                     // 0x04
    void *accesses;                                  // 0x08
    tagSYM *aliases;                                 // 0x0c
};

extern const char g_10003a18[];

__declspec(noreturn) void assert(const unsigned short *, int);
int our_ltoa(long number, char *out, int capacity, int radix);
unsigned SSGetPASIndex(tagSYMBOL *sym);
long ItfManagedGetObjectFieldOffset(Tuple *t);

// Whether the intrinsic only yields the address of an object. The body is here (not inlined) because the
// original was linked with it known: the call keeps no address, so the locals around it share stack slots.
__declspec(noinline) int MscCorObjectAccessIntrin(unsigned short op)
{
    return op == 0xba5 || op == 0xba6;
}

// our_ltoa, inlined: writes the decimal digits and returns their number.
static __forceinline int FormatNumber(long number, char *out, int capacity, int)
{
    int count = 0;
    char digits[32];
    digits[0] = 0;
    char *end = digits + 1;
    unsigned long magnitude = number;
    if (number < 0) {
        if (capacity <= 0)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\common\\error.c", 0x335);
        *out++ = '-';
        --capacity;
        magnitude = -magnitude;
        count = 1;
    }
    do {
        *end++ = g_10003a18[magnitude % 10];
        magnitude /= 10;
    } while (magnitude);
    if (capacity < end - digits)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\common\\error.c", 0x342);
    while ((*out = *--end) != 0) {
        ++out;
        ++count;
    }
    return count;
}

CHECKED_READ(kind)
CHECKED_READ(intrinNum)

// Not 0 for the operand kinds 1 and 2. __assume keeps the whole mask in a register.
static __forceinline unsigned IsRegKind(unsigned char kind)
{
    unsigned m = (1 << kind) & 6;
    __assume(m <= 6);
    return m;
}

// Not 0 for the base types 1 to 4.
static __forceinline unsigned IsScalar(Tuple *t)
{
    return (1 << ((t->type.bits >> 12) & 0x1f)) & 0x1e;
}

static __forceinline unsigned short SizeOf(Tuple *t)
{
    return (unsigned short)t->type.bits & 0xfff;
}

// Appends the letter and the text to buf; false when they do not fit.
static __forceinline int AppendText(char *buf, unsigned *len, char letter, const char *text)
{
    unsigned n = strlen(text);
    if (*len + 1 + n >= 0x1ff)
        return 0;
    buf[(*len)++] = letter;
    memcpy(buf + *len, text, n);
    *len += n;
    return 1;
}

// @ 0x10055b00 forced 0,1,2,3,4,14,15~,22,23,24,25,26,27,28,11,12,5,6,66,7,8,19,20,21,35,67,31,32,33,34,9,10,55,56,57,59,18,36,39,40,45,46,47,48,49,41,64,42,60,61,62,63,50,51,52,53,54,65~,37,38,43,44~,58~/17,29,30,13,16; speed off; counts entry=10000000 fill L6#1=3098628/6901372 L9#1=3690807/3210565 L88#1=3683425/7382 L96#1=28059/3070569 L100#1=6793/21266 v@1=1:1000,2:50000,4:3000000,6:5000,8:5000,10:5000; conv ?our_ltoa@@YIHJPADHH@Z dead=3; prio _def$1 45; prio _secondIsConst$1 46; prio s811 47; prio _buf$GSCopy$1 48; prio _t$GSCopy$1 49; prio _offset$GSCopy$1 51; reg s811 ebx; reg t624 ecx; reg t608 ecx; reg t548 eax; reg t550 eax; order 14 1 < 2
int __fastcall GetShapeAndOffset(Tuple *t, char *buf, unsigned *len, long *offset, int *shape)
{
    char text[50];

    // Kinds 1 and 2 (a register operand) get a shape of their own; the rest are handled below.
    unsigned isReg = IsRegKind(t->kind);
    if (isReg) {
        tagSYM *sym = t->sym;
        Tuple *def = sym->field_18;
        if (def) {
            switch (def->opcode) {
            case 0x514:
                if (!IsScalar(def->dst) || !IsScalar(def->src) || SizeOf(def->dst) < SizeOf(def->src))
                    return 0;
                return GetShapeAndOffset(def->src, buf, len, offset, shape);
            case 0x553:
                if (!MscCorObjectAccessIntrin(Read_intrinNum(def)))
                    return 0;
                break;
            case 0x52d:
                if (Read_kind(def->src) == 7)
                    return 0;
                break;
            case 0x52c:
            case 0x52e:
                break;
            default:
                return 0;
            }
            long first;
            long second;
            int firstIsConst;
            int secondIsConst;
            int opcode;
            char sign;
            if (def->kind == 0x12) {
                second = ItfManagedGetObjectFieldOffset(def);
                if (second == -1)
                    return 0;
                Tuple *address = def->src->sym->field_18->src;
                firstIsConst = 0;
                first = 0;
                if (!GetShapeAndOffset(address, buf, len, &first, shape))
                    return 0;
                secondIsConst = 1;
                opcode = 0x52c;
            } else {
                first = 0;
                Tuple *s = def->src;
                firstIsConst = Read_kind(s) == 7;
                if (!GetShapeAndOffset(s, buf, len, &first, shape))
                    return 0;
                second = 0;
                s = s->next;
                secondIsConst = Read_kind(s) == 7;
                if (!GetShapeAndOffset(s, buf, len, &second, shape))
                    return 0;
                opcode = def->opcode;
            }
            if (opcode == 0x52c) {
                *offset = second + first;
                if (firstIsConst | secondIsConst)
                    return 1;
                sign = '+';
            } else if (opcode == 0x52d) {
                *offset = first - second;
                if (firstIsConst | secondIsConst)
                    return 1;
                sign = '-';
            } else {
                if (firstIsConst | secondIsConst) {
                    *offset = first * second;
                    if (!(firstIsConst & secondIsConst)) {
                        long number = firstIsConst ? first : second;
                        our_ltoa(number, text, sizeof(text), 10);
                        if (!AppendText(buf, len, 'C', text))
                            return 0;
                    }
                } else if (first | second) {
                    return 0;
                }
                sign = '*';
            }
            if (*len == 0x1ff)
                return 0;
            buf[(*len)++] = sign;
            return 1;
        }
        if (!(sym->flags & 8))
            return 0;
        ++*shape;
        FormatNumber(sym->field_38->field_4, text, sizeof(text), 10);
        if (!AppendText(buf, len, 'S', text))
            return 0;
        return 1;
    }
    if (t->kind == 7) {
        *offset = t->field_28;
        return 1;
    }
    if (t->kind == 3) {
        tagSYM *sym = t->sym;
        our_ltoa(SSGetPASIndex(sym->field_c->fe), text, sizeof(text), 10);
        if (!AppendText(buf, len, 'A', text))
            return 0;
        return 1;
    }
    return 0;
}
