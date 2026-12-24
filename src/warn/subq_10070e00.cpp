// build: ltcg /O2
// Marks the blocks and edges that lead to a return without a value, and those that reach a call of the function
// itself (warn.obj).

#include "bottomup.h"

struct tagSYM;
struct tagBV;
struct tagBLOCK;
struct tagCILMETASCOPE;
class Tuple;

struct tagFUNCINFO {
    unsigned char field_0[0x50];
    BottomUpInformation bottomUp;           // 0x50
};

struct SymbolMeta {
    unsigned char field_0[0x10];
    unsigned long token;                    // 0x10
};

struct tagLABEL {
    unsigned char field_0[0x28];
    struct tagGRAPHNODE *block;             // 0x28
};

#pragma pack(push, 1)
struct tagSYMBOL {
    unsigned char field_0[0x20];
    unsigned flags;                         // 0x20
    unsigned char field_24[0x10];
    unsigned char storage;                  // 0x34
    unsigned char field_35[2];
    Tuple *label;                           // 0x37
    unsigned bits_3b;                       // 0x3b
    unsigned char field_3f[0x15];
    SymbolMeta *meta;                       // 0x54
    tagFUNCINFO *info;                      // 0x58
    unsigned char field_5c[0x42];
    unsigned long token;                    // 0x9e

    int IsFunction()
    {
        int kind = storage;
        __assume(kind < 0x40);
        return kind == 4;
    }
    unsigned ReturnsValue()
    {
        unsigned returns = bits_3b >> 15 & 1;
        __assume(returns < 2);
        return returns;
    }
};
#pragma pack(pop)

struct tagGRAPHEDGE {
    tagGRAPHEDGE *nextSucc;                 // 0x00
    tagGRAPHEDGE *nextPred;                 // 0x04
    tagBLOCK *from, *to;                    // 0x08
    unsigned flags;                         // 0x10
};

struct tagGRAPHNODE {
};

struct tagBLOCK : tagGRAPHNODE {
    tagBLOCK *next;                         // 0x00
    int field_4;
    tagGRAPHEDGE *preds;                    // 0x08
    tagGRAPHEDGE *succs;                    // 0x0c
    unsigned char field_10[8];
    unsigned flags;                         // 0x18
    Tuple *first;                           // 0x1c
    Tuple *last;                            // 0x20
    unsigned char field_24[0x94];
    unsigned long number;                   // 0xb8
};

struct tagFUNC {
    tagSYMBOL *symbol;                      // 0x00
    int field_4;
    tagBLOCK **blocks;                      // 0x08
    unsigned char field_c[0xd8];
    unsigned flags_e4;                      // 0xe4
    unsigned field_e8_0 : 21;               // 0xe8
    unsigned ignoresReturnUdt : 1;
};

class Tuple {
public:
    void *field_0;
    Tuple *next;                            // 0x04
    unsigned opcode;                        // 0x08
    unsigned char kind;                     // 0x0c
    unsigned char flags;                    // 0x0d
    unsigned char field_e[0xa];
    Tuple *prev;                            // 0x18
    int field_1c[2];
    tagSYMBOL *symbol;                      // 0x24
    tagGRAPHNODE *block;                    // 0x28
    int field_2c;
    Tuple *src;                             // 0x30
    int field_34[2];
    Tuple *condSetterList;                  // 0x3c

    unsigned long get_opcode();
    unsigned char get_kind();
    Tuple *get_condSetterList();

    static Tuple *FindNext(Tuple *, unsigned char);
    static Tuple *FindNextInstrBB(Tuple *);
    static Tuple *FindPrevInstrBB(Tuple *);
    static Tuple *FindSrcSym(Tuple *, tagSYM *);
    static tagSYMBOL *GetFeSym(Tuple *);
};

enum { TUPLE_IS_INSTR = 1, TUPLE_ENDS_BLOCK = 8 };

enum {
    BLOCK_REACHED = 1, BLOCK_NO_INSTR = 2,
    PATH_RECURSES = 0x10, PATH_NO_RETURN = 0x20, PATH_EXCEPTIONAL = 0x40, PATH_CATCH = 0x80, PATH_SETS_RETURN = 0x1000,
    PATH_ALL = PATH_SETS_RETURN | PATH_NO_RETURN | PATH_RECURSES
};

tagSYM *__fastcall EntryHasReturnUDT(Tuple *);
tagGRAPHEDGE *__fastcall GrFindEdge(tagGRAPHNODE *, tagGRAPHNODE *);
Tuple *__fastcall SehGetScopeGotoLabel(Tuple *, Tuple *, int, void (__fastcall *)(Tuple *));
int __fastcall IMetaTokenIsDefOfMethodSpec(tagCILMETASCOPE *, unsigned long, unsigned long);
void __fastcall FbvSetBit(tagBV *, unsigned long);

extern __declspec(thread) int tls_123f4;    // compiling managed code
extern __declspec(thread) char *tls_850;    // the module

inline bool BottomUpInformation::get_ipIsNoReturn()
{
    if (!CanReadRealValue())
        return false;
    return ipIsNoReturn;
}

__declspec(noinline) unsigned long Tuple::get_opcode() { return opcode; }
__declspec(noinline) unsigned char Tuple::get_kind() { return kind; }
__declspec(noinline) Tuple *Tuple::get_condSetterList() { return condSetterList; }

__declspec(noinline) Tuple *Tuple::FindNextInstrBB(Tuple *t)
{
    for (t = t->next; t; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR)
            return t;
        if (t->kind == 0x19)
            break;
    }
    return 0;
}

__declspec(noinline) Tuple *Tuple::FindPrevInstrBB(Tuple *t)
{
    for (t = t->prev; t; t = t->prev) {
        if (t->flags & TUPLE_IS_INSTR)
            return t;
        if (t->kind == 0x19)
            break;
    }
    return 0;
}

// The machine's opcodes without a few pseudo instructions.
static __forceinline int IsMachineOpcode(unsigned op)
{
    if (op <= 0x5bb)
        return 1;
    return op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}

static __forceinline Tuple *PrevInstrBB(Tuple *t)
{
    for (t = t->prev; t; t = t->prev) {
        if (t->flags & TUPLE_IS_INSTR)
            return t;
        if (t->kind == 0x19)
            break;
    }
    return 0;
}

static __forceinline void MarkSuccs(tagBLOCK *b, unsigned flag)
{
    for (tagGRAPHEDGE *e = b->succs; e; e = e->nextSucc)
        e->flags |= flag;
}

// @ 0x10070e00 open 91% regalloc: the original keeps the block in edi and spills the last instruction and the symbol; second loop: block in edx, flags of all edges in edi, esi, ebx; also conv set_ipRecursive dead=1. Forcing these brings it closer but not to exact
int __fastcall WrnMarkReturnBlocks(tagFUNC *func, tagBV *exits)
{
    int found = 0;
    tagSYM *udt;
    if (tls_123f4)
        udt = EntryHasReturnUDT(Tuple::FindNext((*func->blocks)->first, 0x17));
    else
        udt = 0;

    for (tagBLOCK *b = *func->blocks; b; b = b->next) {
        b->flags &= ~BLOCK_NO_INSTR;
        Tuple *t = PrevInstrBB(b->last);
        unsigned bits = 0;
        Tuple *last = t;
        if (t && t->kind == 0x11 && !t->condSetterList && t->opcode != 0x54d && IsMachineOpcode(t->opcode)
            && !(t->flags & TUPLE_ENDS_BLOCK))
            t = PrevInstrBB(t);
        while (t && (t->kind == 0x14 || t->opcode == 0x54d || t->opcode == 0x551 || t->opcode == 0x54b
                     || t->opcode == 0x578))
            t = Tuple::FindPrevInstrBB(t);
        if (!t) {
            b->flags |= BLOCK_NO_INSTR;
        } else {
            for (;; t = t->prev) {
                if (t->kind == 0x19)
                    break;
                if (t->kind == 0xe) {
                    tagSYMBOL *sym = Tuple::GetFeSym(t);
                    if (sym && sym->IsFunction()) {
                        if ((sym->flags & 0x80)
                            || (sym->IsFunction() && sym->ReturnsValue() && sym->info->bottomUp.get_ipIsNoReturn())) {
                            bits |= PATH_SETS_RETURN | PATH_NO_RETURN;
                            found = 1;
                        }
                    }
                    if (sym == func->symbol) {
                        bits |= PATH_RECURSES;
                        func->symbol->info->bottomUp.set_ipRecursive(true);
                    } else if (tls_123f4 && sym && sym->storage == 4 && (sym->flags & 0x200000)
                               && (sym->meta->token & 0xff000000) == 0x2b000000
                               && IMetaTokenIsDefOfMethodSpec((tagCILMETASCOPE *)(tls_850 + 0x2f4), func->symbol->token,
                                                              sym->meta->token)) {
                        bits |= PATH_RECURSES;
                        func->symbol->info->bottomUp.set_ipRecursive(true);
                    }
                } else {
                    unsigned ignores = func->ignoresReturnUdt;
                    if (t->kind == 0xf || (t->kind == 0x15 && t->opcode == 0x555)
                        || (!ignores && udt && (t->flags & TUPLE_IS_INSTR) && Tuple::FindSrcSym(t, udt))
                        || t->opcode == 0x54e || t->opcode == 0x54a) {
                        bits |= PATH_SETS_RETURN;
                        found = 1;
                        if (last->opcode == 0x54b
                            || (last->get_kind() == 0x11 && !last->get_condSetterList() && last->get_opcode() != 0x54d
                                && (last->get_opcode() <= 0x5bb || last->get_opcode() >= 0x71d
                                    || last->get_opcode() == 0x627 || last->get_opcode() == 0x63f
                                    || last->get_opcode() == 0x6ae || last->get_opcode() == 0x6af)
                                && !(last->flags & TUPLE_ENDS_BLOCK))) {
                            if (b->number != ~0ul)
                                FbvSetBit(exits, b->number);
                        }
                    }
                }
                if (!(bits & PATH_SETS_RETURN) && (func->flags_e4 & 0x4000000) && t->opcode == 0x56f)
                    bits |= PATH_SETS_RETURN;
            }
        }
        b->flags = b->flags & ~PATH_ALL | bits;
        for (tagGRAPHEDGE *e = b->succs; e; e = e->nextSucc) {
            e->flags &= ~(PATH_ALL | PATH_EXCEPTIONAL | PATH_CATCH);
            unsigned flags = e->flags;
            if (!(flags & 1) || (flags & 0x200))
                flags |= PATH_ALL;
            else
                flags |= b->flags & PATH_ALL;
            e->flags = flags;
        }
        if (last && (last->flags & TUPLE_ENDS_BLOCK)) {
            if (last->opcode == 0x54d) {
                tagGRAPHEDGE *e = GrFindEdge(b, last->src->symbol->label->block);
                if (e)
                    e->flags |= PATH_EXCEPTIONAL;
            } else if (last->opcode == 0x54e) {
                b->succs->flags |= PATH_EXCEPTIONAL;
            } else if (last->opcode == 0x54c) {
                Tuple *scope = last->prev;
                while (scope) {
                    if (scope->opcode == 0x578)
                        break;
                    scope = scope->prev;
                }
                GrFindEdge(b, SehGetScopeGotoLabel(0, last->src->symbol->label, (int)scope->condSetterList, 0)->block)
                    ->flags |= PATH_EXCEPTIONAL;
            }
        }
    }

    for (tagBLOCK *b = *func->blocks; b; b = b->next) {
        if (!b->preds)
            continue;
        unsigned flags = b->flags;
        if (!(flags & BLOCK_REACHED))
            continue;
        int exceptional = 1;
        int sets = 1;
        unsigned all = PATH_RECURSES | PATH_NO_RETURN | PATH_CATCH;
        for (tagGRAPHEDGE *e = b->preds; e; e = e->nextPred) {
            unsigned edge = e->flags;
            all &= edge;
            if (!(edge & PATH_EXCEPTIONAL)) {
                exceptional = 0;
                if (!(edge & PATH_SETS_RETURN))
                    sets = 0;
            }
        }
        if (exceptional) {
            Tuple *t = b->first;
            do
                t = Tuple::FindNextInstrBB(t);
            while (t && t->opcode == 0x581);
            if (t && (t->opcode == 0x57e || t->opcode == 0x571))
                all = 0;
        }
        if ((all & PATH_RECURSES) && !(flags & PATH_RECURSES)) {
            b->flags = flags | PATH_RECURSES;
            MarkSuccs(b, PATH_RECURSES);
        }
        if ((all & PATH_NO_RETURN) && !(b->flags & PATH_NO_RETURN)) {
            b->flags |= PATH_NO_RETURN;
            MarkSuccs(b, PATH_NO_RETURN);
        }
        if (exceptional) {
            if ((b->flags & BLOCK_NO_INSTR) || (all & PATH_CATCH)) {
                for (tagGRAPHEDGE *e = b->succs; e; e = e->nextSucc) {
                    if (!(e->flags & PATH_EXCEPTIONAL)) {
                        e->flags |= PATH_EXCEPTIONAL;
                        if (all & PATH_CATCH)
                            e->flags |= PATH_CATCH;
                    }
                }
            }
        } else if (sets && !(b->flags & PATH_SETS_RETURN)) {
            b->flags |= PATH_SETS_RETURN;
            MarkSuccs(b, PATH_SETS_RETURN);
        }
    }
    return found;
}
