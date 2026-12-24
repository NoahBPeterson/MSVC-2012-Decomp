// build: ltcg
// SymMakeEquiv (sym.obj): the symbol for a part of sym's variable with a type, a size and an offset. Finds it, or
// makes it and puts it into the list of the variable's symbols; when the new part reaches beyond the variable's base
// symbol, a larger base symbol is made as well.

enum TyBaseType { TyBlock = 6, TyVector0 = 0xc, TyVector1 = 0xd, TyVector2 = 0xe };
enum TyFEAlign { TyAlignDefault = 0 };

class TupleType {
    void Init(TyBaseType, unsigned short, TyFEAlign);
public:
    union {
        unsigned bits;
        struct { unsigned size : 12, base : 5; };
    };
    TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }
    __forceinline TupleType *Set(TyBaseType base, unsigned short size)
    {
        Init(base, size, TyAlignDefault);
        return this;
    }
    // The size field has 12 bits: a larger block is given the size 0.
    __forceinline TupleType *SetBlock(unsigned long size)
    {
        if (size < 0x1000) {
            Init(TyBlock, (unsigned short)size, TyAlignDefault);
            return this;
        }
        Init(TyBlock, 0, TyAlignDefault);
        return this;
    }
    __forceinline unsigned BaseType() const { return base; }
    __forceinline unsigned short Size() const { return (unsigned short)size; }
};

struct tagSYMBOL {
    char field_0[0x1c];
    long size;                                  // 1c
};

struct tagSYM {
    TupleType type;                             // 00
    tagSYMBOL *symbol;                          // 04
    unsigned char storage, flags_9, flags_a, flags_b;
    tagSYM *base, *nextEquiv;                   // 0c, 10
    char field_14[0x10];
    long size, offset;                          // 24, 28
};

extern "C" __declspec(thread) int tls_dd24;
struct DpContext {
    char field_0[0x5c];
    unsigned long flags;                        // 5c
};

// p2dpc.obj's function, repeated here (src/p2dpc/stubprocessing.cpp has the marker): c2 has to see that the call
// leaves edx alone.
__declspec(noinline) int InDPStubProcessing()
{
    DpContext *context = (DpContext *)tls_dd24;
    if (context && (context->flags & 0x8000000))
        return 1;
    return 0;
}

void ItfChangePasSymEquivBase(tagSYM *, tagSYM *);
void SSSetBESym(tagSYMBOL *, tagSYM *);
unsigned char MscRestrictAlign(TupleType, unsigned char);
tagSYM *SymFindEquiv(tagSYM *, TupleType, unsigned long, long, tagSYM **);
tagSYM *SymNewEquiv(tagSYM *, TupleType, unsigned long, long);
void SymNewBaseEquiv(tagSYM *, tagSYM *, tagSYM *);
void SymChangeAlignment(tagSYM *, unsigned char);
void SymInsertEquivAt(tagSYM *, tagSYM *, tagSYM *);

static __forceinline unsigned short SizeOf(const TupleType &type)
{
    unsigned short bytes = (unsigned short)type.size;
    __assume(&type != 0);
    return bytes;
}

// Written as macros because the original keeps the 16 and the base type for both tests.
#define IS_VECTOR(type) ((type).BaseType() == 0xc && SizeOf(type) <= 16 || (type).BaseType() == 0xd && SizeOf(type) <= 16 \
        || (type).BaseType() == 0xe && SizeOf(type) <= 16)
#define IS_VECTOR_SIZE(size) ((unsigned long)((size) - 1) <= 15 && (size) > 0 && ((size) & (unsigned long)((size) - 1)) == 0)
#define IS_LOCAL(storage) ((storage) == 3 || (storage) == 4 || (storage) == 5 || (storage) == 6)

static __forceinline int IsBlock(const TupleType &type)
{
    return type.BaseType() == 6 || type.BaseType() == 7;
}

static __forceinline int Log2(unsigned value)
{
    int log = 0;
    while (value >>= 1)
        ++log;
    return log;
}

// volatile: the original reads the field twice in a row.
static __forceinline tagSYM *BaseOf(tagSYM *sym)
{
    return *(tagSYM *volatile *)&sym->base;
}

static __forceinline long OffsetOf(tagSYM *sym)
{
    __assume(sym != 0);
    return sym->offset;
}

static __forceinline long EndOf(tagSYM *sym)
{
    return sym->size + OffsetOf(sym);
}

// @ 0x10148340 forced 0,1,2,3,4,5,6,9,10,7,8,11,12,13,14,15,16,17,26,27,28,29,30,41,42,77,43,21,22,23,24,25,18,19,20,44,46,47,31,32,33,34,35,36,37,38,39,40,45,50,51,48,49/52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,71,72,73,74,75,76; frame align on; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; counts entry=1000000 L5=10/90 L8=30/70 L12=10/90 L12#2=90/10 L12#3=30/70 L19=20/80 L19#2=10/90 L19#3=10/90 L19#4=90/10 L19#5=1/0 L19#7=1/0 L19#9=1/0 L19#14=50/50 L19#15=1/0 L20=60/40 L22=50/50 L25=70/30 L25#2=30/70 L41=1/0 L41#3=1/0 L41#5=1/0 L46=10/90 L46#2=10/90 L57=60/40 L57#2=90/10 L57#3=30/70 L59=0/1 fill; speed off; reg _equiv$2 edi; reg _sym$1 ebx; reg _start$1 esi; reg _size$1 edi; reg _log$1 ebx; reg _newSize$1 esi; copyprop L44#18 off; unspill _baseOffset$1; reg s916 esi; prio s916 first; reg t746 eax; prio t746 last; prio _base$1 45; slot _made$1$3170 -4; slot _build$2744 -8
tagSYM *SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset)
{
    tagSYM *base = sym->base;
    tagSYM *prev;
    long start = sym->offset + offset;
    if (type.Size() > 0)
        size = type.Size();
    tagSYM *equiv = SymFindEquiv(sym, type, size, start, &prev);
    if (equiv)
        return equiv;
    equiv = SymNewEquiv(sym, type, size, start);
    long baseOffset = base->offset;
    if ((baseOffset > OffsetOf(equiv) || base->size + baseOffset < EndOf(equiv)) && base->base->symbol) {
        long newSize = equiv->size - baseOffset + OffsetOf(equiv);
        if ((!IS_LOCAL(equiv->storage)
             || IS_VECTOR(type)
             && IS_VECTOR_SIZE(newSize)
             || newSize - base->symbol->size <= 4)
            && !(InDPStubProcessing()
                 && (IS_LOCAL(equiv->storage) || equiv->storage == 8))) {
            if (base->size == 0) {
                base->size = newSize;
            } else if (equiv->offset == 0) {
                tagSYM *made = equiv;
                tagSYM *before;
                if (IsBlock(base->type) && !IsBlock(type)) {
                    SymInsertEquivAt(base, prev, equiv);
                    before = equiv;
                    equiv = SymNewEquiv(base, TupleType(TyBlock, (unsigned short)newSize, TyAlignDefault), newSize, 0);
                } else {
                    before = prev;
                }
                ItfChangePasSymEquivBase(base, equiv);
                equiv->symbol = base->symbol;
                SSSetBESym(equiv->symbol, 0);
                SSSetBESym(equiv->symbol, equiv);
                base->symbol = 0;
                SymNewBaseEquiv(equiv, base, before);
                return made;
            } else {
                TupleType build, larger;
                if (IS_VECTOR(type) && IS_VECTOR_SIZE(newSize)) {
                    larger = *build.Set((TyBaseType)type.BaseType(), (unsigned short)newSize);
                } else {
                    larger = *build.SetBlock(newSize);
                }
                if (prev == base && equiv->offset >= 0) {
                    tagSYM *made = SymMakeEquiv(base, larger, newSize, 0);
                    SymInsertEquivAt(BaseOf(made), BaseOf(made), equiv);
                } else {
                    tagSYM *made = SymMakeEquiv(base, larger, newSize, 0);
                    SymInsertEquivAt(made->base, prev, equiv);
                }
                return equiv;
            }
        }
    }
    if (equiv->storage == 3 && equiv->size > base->size && equiv->offset == 0) {
        SymNewBaseEquiv(equiv, base, prev);
        unsigned char log = (unsigned char)(equiv->type.Size() ? Log2(equiv->type.Size() * 2 - 1) : Log2(8)); ++log;
        SymChangeAlignment(equiv, MscRestrictAlign(equiv->type, log));
        return equiv;
    }
    equiv->base = base;
    tagSYM *after = prev;
    equiv->nextEquiv = after->nextEquiv; after->nextEquiv = equiv;
    return equiv;
}

// Invented: a caller with another offset. Without one the link sees only the calls above, and replaces offset by their 0.
tagSYM *SymMakeEquivAt(tagSYM *sym, TupleType type, unsigned long size, long offset)
{
    return SymMakeEquiv(sym, type, size, offset);
}
