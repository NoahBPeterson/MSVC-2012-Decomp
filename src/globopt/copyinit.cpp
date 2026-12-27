// build: ltcg /GS /Zc:wchar_t-
// The initial value of a symbol as a constant or an address, from the front end's list of its initializers.
#include "real_constant.h"


class TupleType {
public:
    unsigned bits;
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};
struct tagSYM;
struct tagFUNC;
class Tuple {
public:
    static Tuple *__fastcall MakeIntConst(TupleType type, __int64 value);
    static Tuple *__fastcall MakeFloatConst(TupleType type, s_realt *value);
    static Tuple *__fastcall MakeDataAddr(unsigned long opcode, tagSYM *sym);
};

#pragma pack(push, 1)
struct tagSSRINIT {
    int kind;                                       // 0x00
    tagSSRINIT *next;                               // 0x04
    union {
        int storage;                                // 0x08, of data
        int symbolId;                               // 0x08, of an address
        int gap;                                    // 0x08
    };
    union {
        struct {
            unsigned short width;                   // 0x0c, of one item
            union {
                char byte;                          // 0x0e
                short word;                         // 0x0e
                long dword;                         // 0x0e
                __int64 qword;                      // 0x0e
                char extended[10];                  // 0x0e
                const char *string;                 // 0x0e
            };
            char pad_18[2];
            int repeat;                             // 0x1a
        };
        struct {
            int addend;                             // 0x0c, of an address
            signed char addressSize;                // 0x10
        };
    };
};
struct tagSYMBOL {
    char pad_0[0x20];
    unsigned flags;                                 // 0x20
    char pad_24[4];
    unsigned id;                                    // 0x28
    char pad_2c[8];
    unsigned char storage;                          // 0x34
    char pad_35[2];
    tagSSRINIT *init;                               // 0x37
    char pad_3b[4];
    unsigned char : 1;
    unsigned char attribute : 3;                         // 0x3f, bits 1 to 3
};
#pragma pack(pop)
struct tagSYM {
    TupleType type;                                 // 0x00
    tagSYMBOL *symbol;                              // 0x04
    unsigned char storage;                          // 0x08
    char pad_9[2];
    unsigned char flags;                            // 0x0b
    tagSYM *root;                                   // 0x0c
    char pad_10[0x14];
    int size;                                       // 0x24
    int offset;                                     // 0x28
};

struct BeSymEntry {
    BeSymEntry *next;
    tagSYMBOL *sym;
    tagSYM *beSym;
};
struct BeSymMap {
    BeSymEntry *buckets[0x400];
};
struct State {
    char pad_0[0x850];
    BeSymMap beSyms;                                // 0x850
    char pad_1850[0xebb8 - 0x1850];
    int field_ebb8;                                 // 0xebb8
};
struct ThreadBlock {
    char pad_0[8];
    State state;
};
__declspec(thread) ThreadBlock tls_0;

static __forceinline State *GetState()
{
    State *state = &tls_0.state;
    __assume(state != 0);
    return state;
}

extern s_realt Flzero;
extern const unsigned long SymAddressOpcode[];
extern "C" void *__cdecl memcpy(void *dst, const void *src, unsigned n);
__declspec(noreturn) void __fastcall assert(const unsigned short *msg, int line);
tagSYMBOL *__fastcall SsrInitSymLookup(tagFUNC *func, tagSYMBOL *symbol, int id);
tagSYM *__fastcall SymMakeUserVar(tagSYMBOL *symbol);
tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset);
tagSYM *__fastcall MscFloatConst(Tuple *t, bool b);

// The backend's symbol for one of the front end. src/p2symtab-accessors/attributes.cpp has the function itself; its
// body stands here because the caller keeps the symbol in ecx across the call, which the compiler only does when it
// knows that the callee leaves ecx alone.
__declspec(noinline) tagSYM *SSGetBESym(tagSYMBOL *sym)
{
    BeSymMap *map = &tls_0.state.beSyms;
    __assume(map != 0);
    BeSymEntry *entry = map->buckets[sym->id & 0x3ff];
    while (entry && entry->sym != sym)
        entry = entry->next;
    return entry ? entry->beSym : 0;
}

// The test of the result, which changes nothing, keeps the compiler from narrowing the comparison to a byte.
static __forceinline int Attribute(const tagSYMBOL *symbol)
{
    int attribute = symbol->attribute;
    if (attribute)
        return attribute;
    return 0;
}

static __forceinline bool IsSize(TupleType type, unsigned short size)
{
    return size == (unsigned short)(type.bits & 0xfff);
}

static __forceinline unsigned BaseType(TupleType type)
{
    return (type.bits >> 12) & 0x1f;
}

static __forceinline bool IsIntegral(TupleType type)
{
    return ((1 << BaseType(type)) & 0x1e) != 0;
}

// A constant of the given type from the bytes at `data`.
static __forceinline Tuple *MakeConstant(TupleType type, const void *data, tagSYM *sym)
{
    if (IsIntegral(type))
        return Tuple::MakeIntConst(type, *(const __int64 *)data);
    Tuple *constant;
    s_realt real;
    if (IsSize(type, 4)) {
        real.value = *(const float *)data;
        real.precision = 4;
        constant = Tuple::MakeFloatConst(type, &real);
    } else {
        real.value = *(const double *)data;
        real.precision = 8;
        constant = Tuple::MakeFloatConst(type, &real);
    }
    if (sym->flags & 0x80)
        MscFloatConst(constant, false);
    return constant;
}

static __forceinline unsigned long AddressOpcode(tagSYM *var)
{
    return SymAddressOpcode[var->storage];
}

// The list has the data, addresses and gaps of the whole variable in memory order; `at` is where an item begins. Data
// is a value of 1, 2, 4, 8 or 10 bytes or a string, repeated `repeat` times. Answers 0 when no single item covers
// the symbol. A symbol that is not initialized (storage 1, attribute 6) is 0.
// @ 0x1012d020 forced 0,1,2,3,4,5,6,7,8,9,10,49,50,35,36,37,40,41,42,44,12,13,55,19,20,21,22,57,58,59,60,27,28,29,51,54,16,17,18,11,30,34,32,33,38,39,14,15,23,24,26,25,31,43,52,53/45,46,47,48,56; speed off; reg offset$1 edi; reg data$1 esi; frame align pad; order 15 3 < 2 < 5 < 4; counts entry=10000000 fill L4#1=9980000/20000 L7#1=2197431/7782569 L7#2=7782569/0 L14#1=9960040/19960 L18#1=19900/9930180 L18#2=7743718/2186462 L21#1=15527/7748091 L21#2=7732595/15496 @103=15465 @104=7717130 L16#2=9960/9960 @101=14754 @102=14754 L69#1=3866/3865 L69#2=1933/1932 L71#1=966/966 L71#2=483/483 L72#1=724/725 L78#1=181/181 L29#1=15494/7731824 L30#1=15464/7716360 L30#2=15433/7700927 L32#1=7157332/543595 L36#1=543595/0 L39#1=1087/542508 L8#1=0/0 L99#1=35322/17625645 L117#1=7701/7701 L112#1=7701/7701
Tuple *__fastcall GoptFindCopyInitValue(tagFUNC *func, tagSYM *sym, TupleType type, int needFlag)
{
    tagSYM *root = sym->root;
    tagSYMBOL *symbol = root->symbol;
    if (!symbol)
        return 0;
    int storage = symbol->storage;    // the local keeps the comparison of all 32 bits
    if (storage == 1 && Attribute(symbol) == 6) {
        if (BaseType(type) == 5)
            return Tuple::MakeFloatConst(type, &Flzero);
        if (IsIntegral(type))
            return Tuple::MakeIntConst(type, 0);
        return 0;
    }
    if (!(symbol->flags & 0x480))
        return 0;
    if (!IsIntegral(type) && BaseType(type) != 5)
        return 0;
    if (needFlag && !(sym->flags & 0x80))
        return 0;
    tagSSRINIT *init = symbol->init;
    if (!init || init->kind)
        return 0;
    int offset = sym->offset - root->offset;
    int size = sym->size;
    int at = 0;
    for (init = init->next; init; init = init->next) {
        switch (init->kind) {
        case 1:
            for (int count = init->repeat; count > 0; --count) {
                if (at <= offset && init->width + at >= size + offset) {
                    const char *data;
                    if (init->storage == 6) {
                        // `data` outlives the buffer: the original has the constant's real in the same stack slot.
                        char buffer[8];
                        offset -= at;
                        if (init->width <= offset)
                            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\globopt.c", 0x28de);
                        unsigned left = init->width - offset;
                        if (left >= 8)
                            left = 8;
                        memcpy(buffer, init->string + offset, left);
                        data = buffer;
                    } else {
                        // All the arms come out the same; their tests are still in the original.
                        switch (init->width) {
                        case 1:
                            data = (const char *)&init->byte + (offset - at);
                            break;
                        case 2:
                            data = (const char *)&init->word + (offset - at);
                            break;
                        case 4:
                            data = (const char *)&init->dword + (offset - at);
                            break;
                        case 10:
                            data = init->extended + (offset - at);
                            break;
                        default:
                            data = (const char *)&init->qword + (offset - at);
                            break;
                        }
                    }
                    return MakeConstant(type, data, sym);
                }
                at += init->width;
            }
            break;
        case 2:
            if (at == offset && sym->size == init->addressSize) {
                tagSYMBOL *target = SsrInitSymLookup(func, symbol, init->symbolId);
                if (SSGetBESym(target) || !GetState()->field_ebb8) {
                    if (target->storage == 4)
                        return 0;
                    tagSYM *var = SymMakeUserVar(target);
                    int addend = init->addend;
                    if (addend < 0)
                        return 0;
                    if (addend)
                        var = SymMakeEquiv(var, sym->type, sym->size, addend);
                    return Tuple::MakeDataAddr(AddressOpcode(var), var);
                }
            }
            at += init->addressSize;
            break;
        case 8:
            at += init->gap;
            break;
        case 16:
            at += init->width;
            break;
        default:
            at += init->addressSize;
            break;
        }
    }
    return 0;
}
