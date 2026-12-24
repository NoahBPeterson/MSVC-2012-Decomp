// build: ltcg
// The def ranges of the optimised-code debug info: CollectDefRange adds the range in which one reaching definition
// holds, DiscoverTrackingLocalSyms the symbols that have one home for the whole function.
// GetDbgSymbol's matched body is here so that the whole-program link sees that it does not read `this`.
#include "accessors.h"
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x18];
    int offset;                                     // 0x18
    char field_1c[4];
    unsigned flags20;                               // 0x20
    char field_24[8];
    unsigned long typeIndex;                        // 0x2c
    char field_30[4];
    unsigned char storage;                          // 0x34
    char field_35[10];
    unsigned char field_3f;                         // 0x3f: bits 1..3 are the storage class
    char field_40[0x34];
    unsigned length;                                // 0x74, of a function
};
#pragma pack(pop)
namespace OptDbg { struct SymDefRangeInfo; }
struct tagSYM {
    unsigned short number;                          // 0x00: the low 12 bits are the register number
    unsigned short field_2;
    tagSYMBOL *symbol;                              // 0x04
    unsigned char kind;                             // 0x08
    unsigned char flags;                            // 0x09
    short field_a;
    tagSYM *base;                                   // 0x0c: the symbol that this one is a part of
    char field_10[0x10];
    int reg;                                        // 0x20: index into the CodeView register map
    int size;                                       // 0x24
    char field_28[0x18];
    OptDbg::SymDefRangeInfo *info;                  // 0x40
    tagSYM *tracked;                                // 0x44: the symbol whose range stands for this one's
    int hasTracked;                                 // 0x48
    char field_4c[0x18];
};
struct tagFUNC {
    tagSYMBOL *symbol;
    char field_4[0xe0];
    unsigned flags;                                 // 0xe4
    int field_e8;
    tagSYMBOL *coldSymbol;                          // 0xec: the separated part of the function
    unsigned coldStart;                             // 0xf0
    unsigned coldLength;                            // 0xf4
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d  1: instruction
    char field_e[0x16];
    union { tagSYM *sym; unsigned char size; };     // 0x24
    tagSYM *reg;                                    // 0x28
};
struct CV_LVARFLAGS {
    unsigned short fIsParam : 1;
    unsigned short rest : 15;
};
enum SYM_ENUM_e {
    S_DEFRANGE_REGISTER = 0x1141,
    S_DEFRANGE_FRAMEPOINTER_REL = 0x1142,
    S_DEFRANGE_SUBFIELD_REGISTER = 0x1143,
    S_DEFRANGE_REGISTER_REL = 0x1145
};
extern const unsigned short g_10022368[];           // compiler register number -> CodeView register
template<int Pool, class T, class A1, class A2, class A3> T *__fastcall Allocate(A1 &&a1, A2 &&a2, A3 &&a3);
char *__fastcall und_name_aux(tagSYMBOL *, int, int);
tagSYM *__fastcall MscGetCorrespondingXMMRegister(tagSYM *reg, int);

template<int Pool, class T> class UTCPoolAllocator {};
namespace std {
template<class T, class A> class vector {
public:
    T *first;
    T *last;
    T *end;
    void _Reserve(unsigned count);
    // a stand-in for the library's body: it lets the link see that the address of `value` is not kept
    __declspec(noinline) void push_back(const T &value)
    {
        if (last == end)
            _Reserve(1);
        *last++ = value;
    }
};
}
struct SymNode {
    SymNode *next;
    tagSYM *sym;
};
struct SymGroup {
    int field_0[2];
    SymNode *syms;                                  // 0x08
    SymGroup *next;                                 // 0x0c
};
struct SymChunk {
    SymChunk *next;
    tagSYM *end;                                    // 0x04
    int field_8;
    tagSYM syms[1];                                 // 0x0c
};
struct SymTable {
    char field_0[0x10];
    SymChunk *chunks;                               // 0x10
};
struct ThreadState {
    char field_0[0x11500];
    SymGroup *groups;                               // 0x11500: the groups of symbols that share a home
    char field_11504[0x30];
    SymTable *symbols;                              // 0x11534: the back end's symbols
};
__declspec(thread) ThreadState tls_0;

namespace ReachingName {
struct ReachingNamingDefInfo {
    tagSYM *sym;                                    // 0x00
    Tuple *leaf;                                    // 0x04: what the definition writes
    int field_8;
    bool maybeUnavailable;                          // 0x0c
    bool hidden;                                    // 0x0d
    unsigned start;                                 // 0x10
    Tuple *tuple;                                   // 0x14
};
}

namespace OptDbg {
enum RangeAttrib { RANGE_ATTRIB_0 = 0, RANGE_ATTRIB_PARAM = 1, RANGE_ATTRIB_MAYBE = 2, RANGE_ATTRIB_MAYBE_PARAM = 3 };
struct SymDefRangeInfo {
    char field_0[0x118];
    unsigned short flags;                           // 0x118  8: enregistered in part
    void AddReachingNameRanges(SYM_ENUM_e, unsigned, unsigned, tagSYMBOL *, unsigned, unsigned, RangeAttrib);
};
class CDbgInfoGenerator {
public:
    static tagSYM *__fastcall GetNormalizedSym(Tuple *tuple);
    static tagSYM *__fastcall GetNormalizedSym(tagSYM *sym);
    static tagSYM *__fastcall GetBaseRegister(tagFUNC *func, tagSYM *sym);
    static tagSYM *__fastcall GetBaseRegisterOptimized(tagFUNC *func, tagSYM *sym);
    static long __fastcall GetNormalizedSymbolOffset(tagSYM *sym);
    void CollectDefRange(ReachingName::ReachingNamingDefInfo *def, tagSYMBOL *section, Tuple *last, unsigned end);
protected:
    SymDefRangeInfo *GetDbgSymbol(tagSYM *sym);
    void DiscoverTrackingLocalSyms();
    void *vtable;
    char field_4[0x10];
public:
    tagFUNC *func;                                  // 0x14
    char field_18[0x14];
    std::vector<tagSYM *, UTCPoolAllocator<8, tagSYM *> > enregistered; // 0x2c
};

static __forceinline SymDefRangeInfo *Make(tagSYMBOL *symbol)
{
    unsigned long type = symbol->typeIndex;
    CV_LVARFLAGS flags = { symbol->storage == 1 && (symbol->field_3f & 0xe) == 6 };
    const char *name = und_name_aux(symbol, 0, 1);
    return Allocate<8, SymDefRangeInfo>(name, type, flags);
}

// (also written as 0x101dcbf0 in src/optdbg/getdbgsymbol.cpp, exact there; that one counts)
__declspec(noinline)
SymDefRangeInfo *CDbgInfoGenerator::GetDbgSymbol(tagSYM *sym)
{
    SymDefRangeInfo *info = sym->info;
    if (!info) {
        tagSYMBOL *symbol = sym->symbol;
        info = Make(symbol);
        sym->info = info;
    }
    return info;
}

static __forceinline unsigned char Read_size(const Tuple *t) { unsigned char n = t->size; __assume(n < 16); return n; }
static __forceinline unsigned Storage(const tagSYMBOL *symbol) { unsigned c = symbol->storage; __assume(c < 16); return c; }
static __forceinline unsigned StorageClass(const tagSYMBOL *symbol) { unsigned c = symbol->field_3f >> 1 & 7; __assume(c < 7); return c; }
#define IsParam(symbol) (Storage(symbol) == 1 && StorageClass(symbol) == 3)

// The assertions on the values keep each read a value of its own, as in the original.
static __forceinline unsigned CodeViewRegister(const tagSYM *reg)
{
    unsigned code = g_10022368[reg->reg];
    __assume(code != 0);
    return code;
}
// The register operand of a register-relative range: the CodeView register, a flag and the offset in the parent.
static __forceinline unsigned PackMember(unsigned reg, long offset)
{
    return (short)offset << 17 | (unsigned short)reg | 0x10000;
}

// @ 0x101db430 forced shrinkwrap off
void CDbgInfoGenerator::CollectDefRange(ReachingName::ReachingNamingDefInfo *def, tagSYMBOL *section, Tuple *last,
                                        unsigned end)
{
    Tuple *leaf = def->leaf;
    Tuple *tuple = def->tuple;
    unsigned start = def->start;
    bool maybe = def->maybeUnavailable;
    if (def->hidden && maybe)
        return;
    if (tuple->flags & 1)
        start += Read_size(tuple);
    if (last->flags & 1)
        end += Read_size(last);
    if (start == end)
        return;
    tagSYM *sym;
    unsigned packed = 0;
    unsigned offset = 0;
    bool param;
    SYM_ENUM_e type;
    switch (leaf->kind) {
    case 1: {                                       // in a register
        sym = GetNormalizedSym(leaf);
        param = IsParam(sym->symbol);
        tagSYM *part = leaf->sym;
        tagSYM *reg = leaf->reg;
        if (sym == part && part->size * 8 == MscGetCorrespondingXMMRegister(reg, 0)->size)
            reg = MscGetCorrespondingXMMRegister(reg, 0);
        packed = maybe << 16 | CodeViewRegister(reg);
        if ((reg->number & 0xfff) < sym->size) {
            offset = GetNormalizedSymbolOffset(part);
            type = S_DEFRANGE_SUBFIELD_REGISTER;
        } else
            type = S_DEFRANGE_REGISTER;
        break;
    }
    case 2:
    case 6:
    case 0xb:                                       // in the frame
        sym = def->sym;
        type = S_DEFRANGE_FRAMEPOINTER_REL;
        if (leaf->kind == 2) {
            tagSYM *base = leaf->sym->base;
            offset = base->symbol->offset;
            bool member;
            tagSYM *reg;
            if (sym->size != base->size) {
                member = true;
                reg = GetBaseRegister(func, base);
            } else {
                member = false;
                reg = GetBaseRegisterOptimized(func, base);
            }
            param = IsParam(base->symbol);
            if (reg) {
                type = S_DEFRANGE_REGISTER_REL;
                packed = g_10022368[reg->reg];
                if (member) {
                    long inParent = GetNormalizedSymbolOffset(base);
                    if (inParent >= 0x1000)
                        return;
                    packed = PackMember(packed, inParent);
                }
            }
        } else {
            param = IsParam(sym->symbol);
            offset = sym->symbol->offset;
        }
        break;
    default:
        return;
    }
    SymDefRangeInfo *info = GetDbgSymbol(sym);
    if (type == S_DEFRANGE_SUBFIELD_REGISTER)
        info->flags |= 8;
    info->AddReachingNameRanges(type, packed, offset, section, start, end,
        maybe ? (param ? RANGE_ATTRIB_MAYBE_PARAM : RANGE_ATTRIB_MAYBE) : (param ? RANGE_ATTRIB_PARAM : RANGE_ATTRIB_0));
}

// @ 0x101db6b0 forced reg _chunk$1 ebx; reg k0#1 ecx; spill k0#4; reg t862 edx; reg t850 ecx; reg t849 ecx
void CDbgInfoGenerator::DiscoverTrackingLocalSyms()
{
    SymGroup *group = tls_0.groups;
    if (group) do {
        SymNode *first = group->syms;
        if (!first || !first->next)
            continue;
        tagSYM *home = 0;
        for (SymNode *node = first; node; node = node->next) {
            tagSYM *sym = node->sym;
            if (GetNormalizedSym(sym)) {
                home = sym;
                break;
            }
        }
        if (home) {
            for (SymNode *node = first; node; node = node->next) {
                tagSYM *sym = node->sym;
                sym->hasTracked = 1;
                sym->tracked = home;
            }
        }
    } while ((group = group->next) != 0);
    int all;
    if ((func->flags & 0x4000000) || (func->flags & 0x800000))
        all = 1;
    else
        all = 0;
    for (SymChunk *chunk = tls_0.symbols->chunks; chunk; chunk = chunk->next) {
        for (tagSYM *sym = chunk->syms; sym < chunk->end; sym++) {
            if (sym->kind == 0x10)
                continue;
            tagSYM *norm = GetNormalizedSym(sym);
            if (!norm || sym->hasTracked)
                continue;
            if (norm->kind == 8 || norm->kind == 7) {
                if (sym->kind == 4 && !norm->info) {
                    enregistered.push_back(norm);
                    GetDbgSymbol(norm);
                }
                continue;
            }
            if (!(sym->flags & 2) && !all) {
                sym->hasTracked = 1;
                sym->tracked = 0;
                continue;
            }
            if (sym->base != sym || !(sym->symbol->flags20 & 0x800))
                continue;
            SymDefRangeInfo *info = GetDbgSymbol(norm);
            RangeAttrib attrib = IsParam(sym->symbol) ? RANGE_ATTRIB_MAYBE_PARAM : RANGE_ATTRIB_MAYBE;
            bool member = norm->size != sym->size;
            long inParent = 0;
            tagSYM *reg;
            if (member) {
                inParent = GetNormalizedSymbolOffset(sym);
                if (inParent >= 0x1000)
                    return;
                reg = GetBaseRegister(func, sym);
            } else
                reg = GetBaseRegisterOptimized(func, sym);
            unsigned code = 0;
            if (reg) {
                code = g_10022368[reg->reg];
                info->AddReachingNameRanges(S_DEFRANGE_REGISTER_REL, member ? PackMember(code, inParent) : code,
                    sym->symbol->offset, func->symbol, 0, func->symbol->length, attrib);
            } else
                info->AddReachingNameRanges(S_DEFRANGE_FRAMEPOINTER_REL, 0,
                    sym->symbol->offset, func->symbol, 0, func->symbol->length, attrib);
            if (func->coldLength) {
                if (reg)
                    info->AddReachingNameRanges(S_DEFRANGE_REGISTER_REL, member ? PackMember(code, inParent) : code,
                        sym->symbol->offset, func->coldSymbol, func->coldStart, func->coldStart + func->coldLength, attrib);
                else
                    info->AddReachingNameRanges(S_DEFRANGE_FRAMEPOINTER_REL, 0,
                        sym->symbol->offset, func->coldSymbol, func->coldStart, func->coldStart + func->coldLength, attrib);
            }
        }
    }
}

} // namespace OptDbg
