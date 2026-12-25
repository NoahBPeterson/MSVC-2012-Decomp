// build: ltcg /O2
// The hash value of an operand.
#include "decls.h"

// The compiler's thread block; the members stand at their offsets.
struct ThreadState {
    char field_0[8];
    MEMALLO memory;                                     // 0x8
    char field_3b4[0x1148c - 0x3b4];
    HshEntry **operands;                                // 0x1148c, the operands seen so far, 0xd3 buckets
    SymHshEntry **symbols;                              // 0x11490, the symbols
    char field_11494[0x11498 - 0x11494];
    int limit;                                          // 0x11498, the values there is room for
    int lastOperand;                                    // 0x1149c, the last values given out
    int lastSymbol;                                     // 0x114a0
    char field_114a4[0x114b8 - 0x114a4];
    int renamesParts;                                   // 0x114b8, parts of a symbol are renamed with it
};
__declspec(thread) ThreadState tls_0;                   // defined here, so that the link knows the offsets in it

// Whether nothing but its own name can touch an operand of that kind; the class of the symbol is read again for every test.
static __forceinline bool IsUnaliasedKind(unsigned char kind, Tuple *t)
{
    if (NoCodeGenPass) {
        if (kind == 1)
            return true;
        if (kind == 2 && (t->sym->field_44 & 4))
            return true;
        return false;
    }
    if (kind == 1)
        return true;
    if (kind == 2) {
        if (t->sym->base->field_10)
            return false;
        tagSYM *var = t->sym;
        if ((Read_kind(var) == 4 || Read_kind(var) == 3 || Read_kind(var) == 5 || Read_kind(var) == 6) &&
            (!(var->field_9 & 2) || !(var->field_a & 0x80)))
            return true;
    }
    return false;
}

// getmem (0x10128440), inlined, without the case of a size that needs a block of its own.
static __forceinline char *AllocateRecord(int index, unsigned size)
{
    MEMALLO *m = &tls_0.memory;
    pool_header *h = &m->pools[index];
    size = (size + 7) & ~7u;
    unsigned spareLeft = h->spareLeft;
    if (size <= spareLeft) {
        char *p = h->spare;
        h->spare = p + size;
        h->spareLeft = spareLeft - size;
        return p;
    }
    unsigned left = h->left;
    if (size <= left) {
        char *p = h->next;
        h->next = p + size;
        h->left = left - size;
        return p;
    }
    pool *b = MEMALLO::GetPool();
    if (0xff8 - size >= h->left) {
        // The new block has more room left than the current one: it becomes the current one.
        char *data = (char *)(b + 1);
        b->next = h->blocks;
        h->blocks = b;
        h->spareLeft = h->left;
        h->spare = h->next;
        h->next = data;
        h->left = b->size - size;
        memset(data, 0, b->size & ~3u);
        h->next += size;
        return data;
    }
    char *data = (char *)(b + 1);
    b->next = h->blocks->next;
    h->blocks->next = b;
    h->spareLeft = b->size - size;
    memset(data, 0, b->size & ~3u);
    h->spare = data + size;
    return data;
}

// SsaOptHshRegOrUnaliasedSym (0x101e5ce0), inlined. When parts of a symbol are renamed with it, the base symbol stands for
// them all.
static __forceinline int HshRegOrUnaliasedSym(tagSYM *sym)
{
    unsigned bucket = sym->base->number % 0xd3;
    for (SymHshEntry *seen = tls_0.symbols[bucket]; seen; seen = seen->next) {
        tagSYM *other = seen->sym;
        if (tls_0.renamesParts) {
            if (sym->base->number == other->number && sym->base->kind == other->kind)
                return seen->value;
        } else {
            if (sym->number == other->number && sym->kind == other->kind)
                return seen->value;
        }
    }
    SymHshEntry *entry = (SymHshEntry *)AllocateRecord(MEMPOOL_17, sizeof(SymHshEntry));
    ++tls_0.lastSymbol;
    entry->value = tls_0.lastSymbol;
    entry->sym = tls_0.renamesParts ? sym->base : sym;
    entry->next = tls_0.symbols[bucket];
    tls_0.symbols[bucket] = entry;
    return tls_0.lastSymbol;
}

// The value of an operand that names a symbol others can touch: such operands are kept whole, not their symbols.
static __forceinline int HshAliasedSym(Tuple *t)
{
    unsigned slot = (*(tagSYM *volatile *)&t->sym)->base->number % 0xd3;       // volatile: the loop reads it again
    tagSYM *name = t->sym;
    for (HshEntry *known = tls_0.operands[slot]; known; known = known->next) {
        Tuple *operand = known->tuple;
        if (operand->kind == 2 && name->number == operand->sym->number && name->kind == operand->sym->kind)
            return known->value;
    }
    HshEntry *record = (HshEntry *)getmem(MEMPOOL_17, sizeof(HshEntry));
    ++tls_0.lastOperand;
    record->value = tls_0.lastOperand;
    record->tuple = t;
    record->next = tls_0.operands[slot];
    tls_0.operands[slot] = record;
    return tls_0.lastOperand;
}

// UnaliasedScalarSym with the kind the caller has read.
static __forceinline tagSYM *UnaliasedScalarSymOfKind(unsigned char kind, Tuple *t)
{
    if (kind == 2)
        return t->sym;
    if (kind == 1 && t->reg && t->reg->kind == 2 && GrgIsDummyGlobreg(t->reg))
        return t->sym;
    return t->reg ? t->reg : t->sym;
}

// @ 0x1005d820 forced 0,1,2,3,4,5,6,24,11,12,13,14,15,16,27,36,54,29,30,19,20,21,22,23,7,8,9,10~,25,26,33,34,55,56,40,41,42,43,44,45,46,49,17,18,31,32,50,51,52,53,39,28,35,47,48,37,66,57,59,60,58,61,63,62/64,65,38,67; lines docs/forced/1005d820.txt
int SsaOptHshLeaf(Tuple *t)
{
    int value;
    unsigned char kind = t->kind;
    if (IsUnaliasedKind(t->kind, t))
        value = HshRegOrUnaliasedSym(UnaliasedScalarSymOfKind(kind, t));
    else if (kind == 2)
        value = HshAliasedSym(t);
    else if ((1 << kind) & 0x18)
        value = SsaOptHshSymAddr(t);
    else if (kind == 6)
        value = SsaOptHshIndir(t);
    else if (kind == 5)
        value = SsaOptHshEa(t);
    else
        value = SsaOptHshConst(t);
    if (value >= tls_0.limit)
        SsaIncreaseCurrentVarLimit();
    return value;
}
