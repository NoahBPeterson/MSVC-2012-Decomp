// build: /GS /Oi
// interf.obj: aliasing of exception-handling scopes (register allocation).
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

struct tagPAS {
    tagPAS *next;                                    // 0x00
    tagSYM *sym;                                     // 0x04
};

struct PasEntry {
    tagSYM *field_0;                                 // 0x00
    tagPAS *list;                                    // 0x04
    struct tagBV *field_8;                           // 0x08
    char field_c[8];                                 // 0x0c
    tagPAS *field_14;                                // 0x14
};

struct tagUSERSCOPELIST {
    void *syms;                                      // 0x00
    tagUSERSCOPELIST *next;                          // 0x04
};

struct tagBV;

struct ThreadState {
    char pad_0[0xec28];
    PasEntry *pas;                                   // 0xec28
    int field_ec2c;                                  // 0xec2c
    tagSYM *field_ec30;                              // 0xec30
};

extern __declspec(thread) ThreadState tls_0;

void SbvSetBit(tagBV *, unsigned long);
void SymSetAddrTaken(tagSYM *);
tagUSERSCOPELIST *ItfPushNestedLocals(tagUSERSCOPELIST *, Tuple *);
int ItfSymIsInScopes(tagUSERSCOPELIST *, tagSYM *);

// @ 0x1018acd0 open 91% regalloc: with a measured profile (outer loop unrotated, bi@9.0=0:0:0), speed off, t ebx, depth eax, scopes ecx and scopes and last in the lower stack slots, only the reload of last differs: the original loads it after the operand loops and after ItfPushNestedLocals, ours once at the end of the loop
void __fastcall ProcessEhAliasing(Tuple *first, Tuple *last, int, int doSrc, int flag, int doScopes)
{
    tagUSERSCOPELIST *scopes = 0;
    int isLabelEnd = last && last->kind == KIND_LABEL;
    int depth = 0;
    for (Tuple *t = first; t != last; t = t->next) {
        if (isLabelEnd && t->kind == KIND_LABEL) {
            Tuple *p = t->dst;
            while (p && p != last)
                p = p->next;
            if (p == last)
                return;
        }
        if (doScopes) {
            if (t->opcode == 0x598) {
                if (t->field_28) {
                    ++depth;
                    scopes = ItfPushNestedLocals(scopes, t);
                }
            } else if (t->opcode == 0x599) {
                if (t->field_28 && depth > 0) {
                    --depth;
                    scopes = scopes->next;
                }
            }
        }
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        if (doSrc) {
            for (Tuple *s = t->src; s; s = s->next) {
                tagSYM *sym;
                switch (s->kind) {
                case 3: sym = s->sym; break;
                case 5: sym = s->indirectSym; break;
                default: continue;
                }
                if (!sym || sym->kind == 3)
                    continue;
                if (doScopes && ItfSymIsInScopes(scopes, sym))
                    continue;
                if (sym->field_c->fe && sym->field_c->fe->field_34 != 4) {
                    if (sym->field_c->field_10)
                        SymSetAddrTaken(sym);
                    else
                        sym->flags |= 2;
                }
                if (!flag) {
                    char *state = (char *)&tls_0 + 8;
                    __assume(state != 0);
                    SbvSetBit(*(tagBV **)(state + 0xec10), sym->field_c->field_20);
                }
                for (tagSYM *p = sym->field_c; p; p = p->field_10)
                    if (!flag)
                        p->field_a |= 1;
            }
        }
        for (Tuple *d = t->dst; d; d = d->next) {
            tagSYM *sym;
            switch (d->kind) {
            case 2: sym = d->sym; break;
            case 6: sym = d->indirectSym; break;
            default: continue;
            }
            if (!sym || sym->kind == 3)
                continue;
            if (doScopes && ItfSymIsInScopes(scopes, sym))
                continue;
            if (sym->field_c->fe && sym->field_c->fe->field_34 != 4) {
                if (sym->field_c->field_10)
                    SymSetAddrTaken(sym);
                else
                    sym->flags |= 2;
            }
        }
    }
}

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    unsigned __int64 bits;
    tagSBV *next;
};
struct tagSBVNEXTPOS {
    tagSBV *node;
    unsigned __int64 remaining;
};
#pragma pack(pop)

unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);
tagPAS *AddToPas(tagPAS *, tagSYM *, int);
char *getmem(unsigned, unsigned);

// The read is volatile because the original loads the table's address again at every use.
static __forceinline PasEntry *Entries()
{
    return *(PasEntry *volatile *)&tls_0.pas;
}

// The entry at a byte offset: the original adds the offset to the table, not the table to the offset.
static __forceinline PasEntry *EntryAt(unsigned offset)
{
    return (PasEntry *)((char *)Entries() + offset);
}

// AddToPas, inlined: the list with sym in it.
static __forceinline tagPAS *WithSym(tagPAS *old, tagSYM *sym)
{
    if (sym->kind != 10 && sym->kind != 11) {
        for (tagPAS *p = old; p; p = p->next)
            if (p->sym == sym)
                return old;
        tagPAS *added = (tagPAS *)getmem(8, 8);
        added->sym = sym;
        added->next = old;
        return added;
    }
    return old;
}

// @ 0x10052240 forced 0,1,2,3,4,5,23,24,25,26,27,28,29,6,18,12,13,14,15,10,7,8,9,11,16,17~,19,20,21,22,30,31,32,33,34,35,36,37/38,39,40; counts entry=2838 fill @1=0 @2=84314 @5=0 @6=84314 @11=7550 @12=76764 @13=40131 @14=70451 L6=1011/3077 L8=26502/25420 L12=25420/64677 L13=59959/4718 L14=2377/2341 L19=203/2138 @61=15151 @62=44808 @63=44808 @64=39506 L29=70451/13863 L31#1=13862/1 L31#2=0/1 L31#3=0/1 L41=1250/2838 @105=1827 @106=25056 @107=1011 @108=1827 L44=18196/8687 L45=8687/14671 L46=14585/86; speed off; prio t599 2
void __fastcall ComputeDefAliasesClosure(unsigned first, unsigned last)
{
    unsigned changed;
    unsigned pass = 0;
    do {
        changed = 0;
        for (unsigned i = first; i < last; i++) {
            PasEntry *entry = Entries() + i;
            if (entry->field_8) {
                tagSYM *aliases = entry->field_0->field_38->aliases;
                tagSBVNEXTPOS pos;
                PasEntry *again = Entries() + i;
                for (int bit = SbvNextEx(again->field_8, &pos); bit != -1; bit = SbvNextEx(0, &pos)) {
                    if (bit < (int)first) {
                        if (pass == 0) {
                            tagPAS *old = Entries()[i].list;
                            tagPAS *list = AddToPas(old, tls_0.field_ec30, 8);
                            PasEntry *target = Entries() + i;
                            target->list = list;
                            if (Entries()[i].list != old)
                                changed = 1;
                        }
                    } else {
                        unsigned offset = bit * sizeof(PasEntry);
                        for (tagPAS *p = EntryAt(offset)->list; p; p = p->next) {
                            tagSYM *sym = p->sym;
                            tagPAS *old = Entries()[i].list;
                            tagPAS *list = WithSym(old, sym);
                            Entries()[i].list = list;
                            if (Entries()[i].list != old) {
                                changed = 1;
                                if (p->sym->kind == 14 && aliases && aliases != p->sym->field_c)
                                    p->sym->field_c->field_34 =
                                        (int)AddToPas((tagPAS *)p->sym->field_c->field_34, aliases, 8);
                            }
                        }
                    }
                }
            }
        }
        ++pass;
    } while (changed);
    for (unsigned i = first; i < last; i++) {
        PasEntry *entry = Entries() + i;
        if (entry->field_14)
            for (tagPAS *p = entry->list; p; p = p->next)
                if (p->sym->flags & 2)
                    p->sym->flags |= 4;
    }
}

extern const char g_10003a18[];
extern const unsigned short g_100194a0[];

__declspec(noreturn) void assert(const unsigned short *, int);
int our_ltoa(long number, char *out, int capacity, int unused);
unsigned SSGetPASIndex(tagSYMBOL *sym);
long ItfManagedGetObjectFieldOffset(Tuple *t);
int MscCorObjectAccessIntrin(unsigned short op);

static __forceinline void FormatNumber(long number, char *out, int capacity)
{
    char digits[32];
    digits[0] = 0;
    char *end = digits + 1;
    unsigned long magnitude = number;
    if (number < 0) {
        *out++ = '-';
        --capacity;
        magnitude = -magnitude;
    }
    do {
        *end++ = g_10003a18[magnitude % 10];
        magnitude /= 10;
    } while (magnitude);
    if (capacity < end - digits)
        assert(g_100194a0, 0x342);
    while ((*out = *--end) != 0)
        ++out;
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

// @ 0x10055b00 open 95% frame: with a measured profile, speed off and 9 register and priority lines nearly every instruction is there; the original lets second share its stack slot with the spilled s (frame 0x70, ours 0x74), stores the zeros of first and second with and [m], 0 and holds firstIsConst in esi for the two sums
int __fastcall GetShapeAndOffset(Tuple *t, char *buf, unsigned *len, long *offset, int *shape)
{
    char text[50];

    // Kinds 1 and 2 (a register operand) get a shape of their own; the rest are handled below.
    unsigned isReg = IsRegKind(t->kind);
    if (isReg) {
        tagSYM *sym = t->sym;
        Tuple *def = sym->field_18;
        if (!def) {
            if (!(sym->flags & 8))
                return 0;
            ++*shape;
            FormatNumber(sym->field_38->field_4, text, 0x32);
            return AppendText(buf, len, 'S', text);
        }
        switch (def->opcode) {
        case 0x514:
            if (!IsScalar(def->dst))
                return 0;
            if (!IsScalar(def->src))
                return 0;
            if (((unsigned short)def->dst->type.bits & 0xfff) <
                ((unsigned short)def->src->type.bits & 0xfff))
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
            firstIsConst = 0;
            first = 0;
            if (!GetShapeAndOffset(def->src->sym->field_18->src, buf, len, &first, shape))
                return 0;
            secondIsConst = 1;
            opcode = 0x52c;
        } else {
            Tuple *s = def->src;
            first = 0;
            firstIsConst = Read_kind(s) == 7;
            if (!GetShapeAndOffset(s, buf, len, &first, shape))
                return 0;
            s = s->next;
            second = 0;
            secondIsConst = Read_kind(s) == 7;
            if (!GetShapeAndOffset(s, buf, len, &second, shape))
                return 0;
            opcode = def->opcode;
        }
        if (opcode == 0x52c) {
            *offset = first + second;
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
                    our_ltoa(number, text, 0x32, number);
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
    if (t->kind == 7) {
        *offset = t->field_28;
        return 1;
    }
    if (t->kind == 3) {
        our_ltoa(SSGetPASIndex(t->sym->field_c->fe), text, 0x32, (int)t->sym);
        return AppendText(buf, len, 'A', text);
    }
    return 0;
}
