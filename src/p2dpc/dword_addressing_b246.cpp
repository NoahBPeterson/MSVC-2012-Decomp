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
struct ThreadState {
    char field_8[0xdcb0 - 0x8];
    unsigned sourceLine;                 // 0xdcb0
    char field_dcb4[0xdcbc - 0xdcb4];
    unsigned line;                       // 0xdcbc: of the current instruction, counted from the function's first
    char field_dcc0[0xdccc - 0xdcc0];
    tagFUNC *func;                       // 0xdccc
    char field_dcd0[0xdcf4 - 0xdcd0];
    int enabled;                         // 0xdcf4
    char field_dcf8[0x11534 - 0xdcf8];
    tagBESYMTAB *symbols;                // 0x11534
};
// The thread's block, defined here so that this file's own link gives the state its real place, 8 bytes in.
struct ThreadBlock { char field_0[8]; ThreadState state; };
__declspec(thread) ThreadBlock tls_0;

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
    ThreadState *state = &tls_0.state;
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

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
static __forceinline unsigned short LineOf(Tuple *t)
{
    unsigned short line = t->line;
    __assume(t != 0);
    return line;
}

static __forceinline void SetLine(Tuple *t)
{
    tls_0.state.line = LineOf(t);
    _ReadWriteBarrier();
    if (LineOf(t))
        tls_0.state.sourceLine = t->line + tls_0.state.func->lineBase;
}

static __forceinline int IsDwordAddress(tagSYM *sym)
{
    unsigned set = (sym->flags >> 4) & 1;
    __assume(sym != 0);
    return set;
}

static __forceinline int IsAddressOperand(Tuple *t, Tuple *src)
{
    if (t->kind != 0x12)
        return 0;
    if (t->intrinNum == 0xb7c || t->intrinNum == 0xb7d)
        return src == sub_10234230(t, 1) || src == sub_10234230(t, 2);
    if (src == sub_10234230(t, 1))
        return 1;
    return 0;
}

static __forceinline int ReadsDwordAddress(Tuple *t)
{
    for (Tuple *src = t->src; src; src = src->next)
        if (IsSymbol(src) && (src->sym->flags & SYM_DWORD_ADDRESS))
            return 1;
    return 0;
}

// @ 0x10237300 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,92,93,94,95,96,97,98,99,100,101,102,103,104,105,106,107,108,109,110,111,112,115,116,117,66,67,68,69,70,71,72,73,74,75,76,77,78,79,80,81,82,83,84,85,86,87,88,89,90,91,113,114,118,119,120,121,122,123,124; reg page edx; reg sym ecx; reg t1304 bl; reg first esi; reg t1400 ebx; recalc k0#1 off; reg target ebx; reg source ecx
void UseDwordAddressingMode(tagFUNC *fn)
{
    if (IsDPDebugInfoGenerationEnabled() && !IsStateEnabled())
        sub_102342d0()->dwordAddressing = 0;
    if (!sub_102342d0()->dwordAddressing)
        return;

    for (SymbolPage *page = tls_0.state.symbols->pages; page; page = page->next)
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
                Tuple *volatile kept = dst;   // the original reloads it from the stack for the shift
                if (dst && IsSymbol(dst) && (dst->sym->flags & SYM_DWORD_ADDRESS)) {
                    Tuple *src;
                    Tuple *next;
                    unsigned op = t->opcode;
                    switch (op) {
                    case 0x50d:
                    case 0x510:
                    case 0x514:
                    case 0x516:
                    case 0x52c:
                    case 0x52d:
                    case 0x552:
                        for (src = t->src; src; src = next) {
                            next = src->next;
                            if (op != 0x552 || src != t->src)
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
                        Tuple *result = kept;
                        // Compute the byte address in a temporary and divide it by four.
                        Tuple *bytes = Tuple::MakeTmpReg(result->type);
                        Tuple *shift = Tuple::MakeBinary(0x537, result->type, result, bytes, Tuple::MakeIntConst(result->type, 2),
                                                         Tuple::InsertAfter, t);
                        Tuple::ReplaceAndUnlinkDst(t, result, bytes);
                        if (IsSymbol(result) && result->sym->def)
                            SetDef(result, shift);
                        SetDef(bytes, t);
                        shift->field_2c = 1;
                        bytes->sym->flags &= ~SYM_DWORD_ADDRESS;
                    }
                } else {
                    if (ReadsDwordAddress(t) && t->opcode == 0x53d) {
                        Tuple *next;
                        for (Tuple *src = t->src; src; src = next) {
                            next = src->next;
                            changed |= sub_102378b0(t, src);
                        }
                        t->field_2c = 1;
                    }
                }
            } else if (t->opcode == 0x525) {
                Tuple *target = t->dst;
                Tuple *source;
                if (target->kind != 6 && (source = t->src)->kind != 6) {
                    tagSYM *to = target->sym;
                    tagSYM *from = source->sym;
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
                Tuple *leaf = shift->dst;
                // The original reads the symbol again at each use.
                tagSYM *volatile &sym = *(tagSYM *volatile *)&leaf->sym;
                if (!sym->base->equiv)
                    sym->def = shift;
                else
                    SymSetSyDef(sym, shift);
                Tuple::ReplaceSrc(t, src, shift->dst);
            }
        }
    }
}
