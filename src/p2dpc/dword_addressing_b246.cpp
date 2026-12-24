// build: ltcg
// Addresses in the shader's memory count bytes; the memory itself is an array of words. This pass finds the pointer
// symbols whose every definition can be given in words and moves the division by four to where a byte address is needed.
#include "tuple.h"

struct tagSYM {
    TupleType type;
    int field_4;
    unsigned char storage;               // 0x8
    tagSYM *base;                        // 0xc
    tagSYM *equiv;                       // 0x10: the next symbol that shares this one's storage
    int field_14;
    Tuple *def;                          // 0x18
    int field_1c;
    unsigned key;
    int size;                            // 0x24
    int offset;                          // 0x28
    char field_2c[0x20];
    unsigned char defined;               // 0x4c
    char field_4d[3];
    unsigned char flags;                 // 0x50
    char field_51[0x13];
};
enum { SYM_DWORD_ADDRESS = 0x10 };       // tagSYM::flags: holds an address that counts words
struct SymbolPage {
    SymbolPage *next;
    tagSYM *end;
    int field_8;
    tagSYM symbols[1];
};
struct tagBESYMTAB {
    char field_0[0x10];
    SymbolPage *pages;
};
struct tagBLOCK_ {
    char field_0[0x1c];
    Tuple *first, *last;
};
struct BlockRange { tagBLOCK_ *first, *last; };
struct tagFUNC {
    char field_0[8];
    BlockRange *blocks;
    char field_c[0x3c];
    unsigned lineBase;                   // 0x48
};
struct ShaderState {
    char field_0[0x5c];
    int dwordAddressing;                 // 0x5c
};
struct TLSSTATE {
    char field_0[0xdcec];
    int enabled;
};
extern __declspec(thread) TLSSTATE tls_8;
extern __declspec(thread) tagBESYMTAB *tls_11534;
extern __declspec(thread) tagFUNC *tls_dccc;
extern __declspec(thread) unsigned tls_dcbc, tls_dcb0;

int IsDPDebugInfoGenerationEnabled();
extern "C" ShaderState *sub_102342d0();
extern "C" Tuple *sub_10234230(Tuple *t, int which);     // the address operand of an intrinsic
extern "C" int sub_10234a20(tagSYM *sym);                // can the symbol hold an address?
extern "C" int sub_102378b0(Tuple *t, Tuple *src);       // makes an operand count words
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);

// Its body stands in sym/setdef.cpp. It is here because the linked caller keeps the tuple in edx over the call.
__declspec(noinline) void SymSetSyDef(tagSYM *sym, Tuple *def)
{
    for (tagSYM *s = sym->base; s; s = s->equiv)
        if (s == sym || (s->offset < sym->size + sym->offset && sym->offset < s->size + s->offset))
            s->def = def;
}

struct IntConst : Tuple {
    __int64 &Value() { return *(__int64 *)&field_28; }
};

static __forceinline int IsStateEnabled()
{
    TLSSTATE *state = &tls_8;
    __assume(state != 0);
    return state->enabled;
}

// The mask is kept in a variable, which gives the original's `and`.
static __forceinline int IsSymbol(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline tagSYM *SymOf(Tuple *t)
{
    __assume(t != 0);
    return t->sym;
}

static __forceinline void SetDef(Tuple *leaf, Tuple *def)
{
    if (!SymOf(leaf)->base->equiv)
        SymOf(leaf)->def = def;
    else
        SymSetSyDef(SymOf(leaf), def);
}

static __forceinline unsigned short LineOf(Tuple *t)
{
    __assume(t != 0);
    return t->line;
}

static __forceinline void SetLine(Tuple *t)
{
    tls_dcbc = LineOf(t);
    if (LineOf(t))
        tls_dcb0 = LineOf(t) + tls_dccc->lineBase;
}

static __forceinline int IsDwordAddress(tagSYM *sym)
{
    unsigned char flags = sym->flags;
    int set = (flags >> 4) & 1;
    __assume(sym != 0);
    return set;
}

static __forceinline int IsAddressOperand(Tuple *t, Tuple *src)
{
    if (t->kind == 0x12 && (t->intrinNum == 0xb7c || t->intrinNum == 0xb7d))
        return src == sub_10234230(t, 1) || src == sub_10234230(t, 2);
    return src == sub_10234230(t, 1);
}

// @ 0x10237300 open 95%
void UseDwordAddressingMode(tagFUNC *fn)
{
    if (IsDPDebugInfoGenerationEnabled() && !IsStateEnabled())
        sub_102342d0()->dwordAddressing = 0;
    if (!sub_102342d0()->dwordAddressing)
        return;

    for (SymbolPage *page = tls_11534->pages; page; page = page->next)
        for (tagSYM *sym = page->symbols; sym < page->end; ++sym)
            if (sym->storage != 0x10) {
                sym->flags &= ~SYM_DWORD_ADDRESS;
                if (sym->defined & 3)
                    sym->flags |= SYM_DWORD_ADDRESS;
            }

    // Upwards until nothing changes: mark what a marked result is computed from.
    int first = 1;
    int changed;
    do {
        changed = 0;
        Tuple *stop = fn->blocks->first->first;
        Tuple *prev;
        for (Tuple *t = fn->blocks->last->last->prev; t != stop; t = prev) {
            prev = t->prev;
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            SetLine(t);
            if (first)
                t->field_2c = 0;
            if ((t->kind == 0xc || t->kind == 0x10) && !t->field_2c) {
                Tuple *dst = t->dst;
                if (dst && IsSymbol(dst) && (dst->sym->flags & SYM_DWORD_ADDRESS)) {
                    Tuple *src;
                    Tuple *next;
                    switch ((unsigned)t->opcode) {
                    case 0x50d:
                    case 0x510:
                    case 0x514:
                    case 0x516:
                    case 0x52c:
                    case 0x52d:
                    case 0x552:
                        for (src = t->src; src; src = next) {
                            next = src->next;
                            if (t->opcode != 0x552 || src != t->src)
                                changed |= sub_102378b0(t, src);
                        }
                        t->field_2c = 1;
                        break;
                    case 0x530:
                        src = t->src->next;
                        if (src->kind == 7 && ((IntConst *)src)->Value() >= 2) {
                            Tuple::ReplaceSrc(t, src, Tuple::MakeIntConst(src->type, ((IntConst *)src)->Value() - 2));
                            t->field_2c = 1;
                        }
                        break;
                    case 0x52e:
                        for (src = t->src; src; src = next) {
                            next = src->next;
                            if (src->kind == 7) {
                                if (((IntConst *)src)->Value() == 0) {
                                    t->field_2c = 1;
                                    break;
                                }
                                if (((IntConst *)src)->Value() % 4 == 0) {
                                    Tuple::ReplaceSrc(t, src, Tuple::MakeIntConst(src->type, ((IntConst *)src)->Value() / 4));
                                    t->field_2c = 1;
                                    break;
                                }
                            }
                        }
                        break;
                    }
                    if (!t->field_2c) {
                        // Compute the byte address in a temporary and divide it by four.
                        Tuple *bytes = Tuple::MakeTmpReg(dst->type);
                        Tuple *shift = Tuple::MakeBinary(0x537, dst->type, dst, bytes, Tuple::MakeIntConst(dst->type, 2),
                                                         Tuple::InsertAfter, t);
                        Tuple::ReplaceAndUnlinkDst(t, dst, bytes);
                        if (IsSymbol(dst) && dst->sym->def)
                            SetDef(dst, shift);
                        SetDef(bytes, t);
                        shift->field_2c = 1;
                        bytes->sym->flags &= ~SYM_DWORD_ADDRESS;
                    }
                } else {
                    Tuple *srcs = t->src;
                    for (Tuple *src = srcs; src; src = src->next)
                        if (IsSymbol(src) && (src->sym->flags & SYM_DWORD_ADDRESS)) {
                            if (t->opcode == 0x53d) {
                                Tuple *next;
                                for (src = srcs; src; src = next) {
                                    next = src->next;
                                    changed |= sub_102378b0(t, src);
                                }
                                t->field_2c = 1;
                            }
                            break;
                        }
                }
            } else if (t->opcode == 0x525) {
                Tuple *dst = t->dst;
                if (dst->kind != 6 && t->src->kind != 6) {
                    tagSYM *to = dst->sym;
                    tagSYM *from = t->src->sym;
                    for (tagSYM *part = to->base; part; part = part->equiv)
                        if (sub_10234a20(part) && part->offset >= to->offset
                            && part->size + part->offset <= to->size + to->offset && (part->flags & SYM_DWORD_ADDRESS)) {
                            tagSYM *same = SymMakeEquiv(from, part->type, part->size, part->offset - to->offset);
                            if (!(same->flags & SYM_DWORD_ADDRESS)) {
                                same->flags |= SYM_DWORD_ADDRESS;
                                changed = 1;
                            }
                        }
                }
            }
        }
        first = 0;
    } while (changed);

    // Everything else that reads a marked symbol gets the byte address back.
    Tuple *end = fn->blocks->last->last;
    Tuple *next;
    for (Tuple *t = fn->blocks->first->first->next; t != end; t = next) {
        next = t->next;
        if (!(t->flags & TUPLE_IS_INSTR) || t->opcode == 0x53d || t->opcode == 0x525)
            continue;
        Tuple *dst = t->dst;
        if (dst && dst->kind != KIND_PAS && !(dst->operandFlags & 0x80) && IsSymbol(dst) && IsDwordAddress(dst->sym))
            continue;
        Tuple *nextSrc;
        for (Tuple *src = t->src; src; src = nextSrc) {
            nextSrc = src->next;
            if (!(src->operandFlags & 0x80) && IsSymbol(src) && (src->sym->flags & SYM_DWORD_ADDRESS)
                && !IsAddressOperand(t, src)) {
                Tuple *shift = Tuple::MakeTmpBinary(0x530, src->type, src, Tuple::MakeIntConst(src->type, 2),
                                                    Tuple::InsertBefore, t);
                SetDef(shift->dst, shift);
                Tuple::ReplaceSrc(t, src, shift->dst);
            }
        }
    }
}
