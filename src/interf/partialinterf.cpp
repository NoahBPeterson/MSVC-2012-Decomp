// build: ltcg
// Partial overlap of registers, symbol slices and points-at sets.
struct tagBV;
struct tagSYMBOL {
    char pad_0[0x18];
    int offset;
};
struct tagSYM {
    char pad_0[4];
    tagSYMBOL *symbol;
    unsigned char kind, flags;
    char pad_a[2];
    tagSYM *base;
    char pad_10[0x10];
    unsigned number;
    int size;
    int offset;
    int stackOffset;
};
struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYM *sym;
};
struct Overlay {
    int offset, size;
    tagSYMLIST *syms;
    Overlay *next;
};
class Tuple {
public:
    char pad_0[0xc];
    unsigned char kind;
    char pad_d[0x17];
    union {
        tagSYM *sym;
        unsigned pas;
        tagBV *regs;
    };
    union {
        tagSYM *reg;
        unsigned indirPas;
    };
};
struct ThreadState {
    char pad_0[0xebdc];
    int stacked;
    char pad_ebe0[0x11500 - 0xebe0];
    Overlay *overlays;
};
__declspec(thread) ThreadState tls_0;
int __fastcall ItfPasInterf(unsigned, unsigned);
int __fastcall ItfIsMemberOfPas(tagSYM *, unsigned);
int __fastcall ItfStackLocIsMemberOfPas(tagSYM *, unsigned);
unsigned char __fastcall SbvTestBit(tagBV *, unsigned long);
unsigned char __fastcall SbvAnyCommon(tagBV *, tagBV *);

static __forceinline bool StackKind(unsigned char kind)
{
    return kind == 4 || kind == 3 || kind == 5 || kind == 6;
}

static __forceinline int StackOffset(tagSYM *base)
{
    return base->kind == 3 ? base->stackOffset : base->symbol->offset;
}

static __forceinline tagSYMLIST *OverlayedSyms(tagSYM *sym)
{
    tagSYM *base = sym->base;
    int offset = StackOffset(base);
    int size = base->size;
    for (Overlay *p = tls_0.overlays; p; p = p->next) {
        if (offset < p->offset + p->size && p->offset < offset + size) {
            for (tagSYMLIST *s = p->syms; s; s = s->next)
                if (s->sym == base)
                    return p->syms;
        }
    }
    return 0;
}

static __forceinline int StackMember(tagSYM *sym, unsigned pas)
{
    if (ItfIsMemberOfPas(sym, pas))
        return 1;
    if (StackKind(sym->kind)) {
        for (tagSYMLIST *p = OverlayedSyms(sym); p; p = p->next)
            if ((p->sym->flags & 2) && ItfIsMemberOfPas(p->sym, pas))
                return 1;
    }
    return 0;
}

static __forceinline int SameBaseOverlap(tagSYM *x, tagSYM *y)
{
    if (x == y)
        return 1;
    if (x->offset < y->size + y->offset && y->offset < x->size + x->offset)
        return 1;
    return 0;
}

static __forceinline int SymbolOverlap(tagSYM *x, tagSYM *y)
{
    tagSYM *a = x->base;
    tagSYM *b = y->base;
    if (a == b)
        return SameBaseOverlap(x, y);
    if (!tls_0.stacked || !StackKind(x->kind) || !(y->kind == 4 || y->kind == 5 || y->kind == 3 || y->kind == 6))
        return 0;
    int left = x->offset - a->offset + (x->kind == 3 ? a->stackOffset : a->symbol->offset);
    int right = y->offset - b->offset + (y->kind == 3 ? b->stackOffset : b->symbol->offset);
    if (left < right + y->size && right < left + x->size)
        return 1;
    return 0;
}

// @ 0x100ddb70 forced 0,1,2,3,10,11,38,39,37,15,4,5,16,31,32,17,20,117,13,14,12,36,41,42,8,9,6,7,27,28,47,48,29,43,45,46,92,85,86,87,93,88,89,23,24,25,55,56,26,49,57,94,95,112,113,114,115,119,116~,118,19,30,18,33,34,35,65,40,69,70,120,121,58,59,98,99,50,44,90,91,105,106,79,80,81,110,111,96,97,107,21,22,52,53,54,77,72,78,74,75,76,60,61,103,104,84,100,101,102,82,51,62,63,64,66,67,68,108,109,71,73/83; counts entry=12413200 fill L2#1=1240795/525 v@1=2:440000,4:108069,5:12158,6:286203,8:12474,10:38629 v@2=2:62800,4:52698,5:3371,6:68694,8:3891 v@3=2:53690,4:10833,5:3313,6:205301,8:13066 v@4=2:11618,4:3567,5:264,6:21000,8:4972 vflags@1=2 vflags@2=2 vflags@3=2 vflags@4=2; reg _a$1 esi; reg t772 eax; reg t800 eax; prio t819 49; reg _size$1 edi; prio _base$1 77; prio _p$1 8; prio _size$1 1; headmerge L25,L25#1 off; reg t787 edx
int __fastcall ItfPartialInterf(Tuple *a, Tuple *b)
{
    if (a == b)
        return 1;
    switch (a->kind) {
    case 1:
        if (a->reg && a->reg->kind != 2) {
            tagSYM *reg = a->reg;
            if (b->kind == 1 && b->reg) {
                if (reg->base == b->reg->base)
                    return SameBaseOverlap(reg, b->reg);
            } else if (b->kind == 10 && reg->kind == 1) {
                return SbvTestBit(b->regs, reg->base->number);
            }
            return 0;
        }
        // fall through
    case 2: {
        tagSYM *sym = a->sym;
        switch (b->kind) {
        case 1:
            if (b->reg && b->reg->kind != 2)
                return 0;
            // fall through
        case 2:
            return SymbolOverlap(sym, b->sym);
        case 6:
            if (tls_0.stacked)
                return StackMember(sym, b->indirPas);
            return ItfIsMemberOfPas(sym, b->indirPas);
        case 11:
            if (tls_0.stacked)
                return ItfStackLocIsMemberOfPas(sym, b->pas);
            return ItfIsMemberOfPas(sym, b->pas);
        }
        return 0;
    }
    case 6:
        switch (b->kind) {
        case 1:
            if (b->reg && b->reg->kind != 2)
                return 0;
            // fall through
        case 2:
            if (tls_0.stacked)
                return ItfStackLocIsMemberOfPas(b->sym, a->indirPas);
            return ItfIsMemberOfPas(b->sym, a->indirPas);
        case 6:
            return ItfPasInterf(a->indirPas, b->indirPas);
        case 11:
            return ItfPasInterf(a->indirPas, b->pas);
        }
        return 0;
    case 10:
        if (b->kind == 1 && b->reg && b->reg->kind == 1)
            return SbvTestBit(a->regs, b->reg->base->number);
        if (b->kind == 10)
            return SbvAnyCommon(a->regs, b->regs);
        return 0;
    case 11:
        switch (b->kind) {
        case 1:
            if (b->reg && b->reg->kind != 2)
                return 0;
            // fall through
        case 2:
            if (tls_0.stacked)
                return ItfStackLocIsMemberOfPas(b->sym, a->pas);
            return ItfIsMemberOfPas(b->sym, a->pas);
        case 6:
            return ItfPasInterf(a->pas, b->indirPas);
        case 11:
            return ItfPasInterf(a->pas, b->pas);
        }
        return 0;
    }
    return 0;
}
