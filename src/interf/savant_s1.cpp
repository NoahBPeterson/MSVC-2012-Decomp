// build: ltcg
// interf.obj: CSE references for indirect operands, and the setjmp
// generation/kill and interference passes.
#include "tuple.h"
#include "accessors.h"

struct tagBV;
struct tagBLOCK;
struct tagFUNCINTERF;
struct tagSETJMPLIST;
struct tagSYM;

struct tagBV {
    void *head;
    signed char pool;                               // 0x04
};

struct tagPAS {
    tagPAS *next;                                   // 0x00
    tagSYM *sym;                                    // 0x04
};

struct tagSETJMPLIST {
    tagSETJMPLIST *next;                            // 0x00
    tagBV *snapshot;                                // 0x04
    Tuple *site;                                    // 0x08
    tagPAS *symbols;                                // 0x0c
    unsigned index;                                 // 0x10
};

struct tagFUNCINTERF {
    tagFUNCINTERF *next;                            // 0x00
    char pad_4[8];
    tagPAS *symbols;                                // 0x0c
    unsigned index;                                 // 0x10
};

struct tagSYM {
    char pad_0[8];
    unsigned char kind;                             // 0x08
    unsigned char flags;                            // 0x09
    char pad_a[2];
    tagSYM *aliases;                                // 0x0c: first symbol this one overlaps
    tagSYM *nextAlias;                              // 0x10
    char pad_14[0x10];
    int size;                                       // 0x24
    int offset;                                     // 0x28
    char pad_2c[0xc];
    tagBV *bits;                                    // 0x38
    unsigned index;                                 // 0x3c: bit index in the sets
    char pad_40[0x24];                                // the symbol record is 0x64 bytes
};

struct tagBLOCK {
    tagBLOCK *next;                                 // 0x00
    char pad_4[0x18];
    Tuple *begin;                                   // 0x1c
    Tuple *end;                                     // 0x20
    char pad_24[8];
    tagBV *field_2c;                                // 0x2c
    tagBV *field_30;                                // 0x30
    tagBV *field_34;                                // 0x34
    tagBV *field_38;                                // 0x38
    tagBV *field_3c;                                // 0x3c
    char pad_40[8];
    tagBV *field_48;                                // 0x48
    tagBV *field_4c;                                // 0x4c
};

struct tagBLOCKLIST {
    tagBLOCK *block;                                // 0x00
    tagBLOCKLIST *next;                             // 0x04
    unsigned nextBit;                               // 0x08
};

struct SymChunk {
    SymChunk *next;                                 // 0x00
    tagSYM *end;                                    // 0x04
    char pad_8[4];
    tagSYM symbols[1];                              // 0x0c
};
struct SymTable {
    char pad_0[0x10];
    SymChunk *head;                                 // 0x10
};
// The symbol table pointer sits at thread offset 0x11534, reached through a
// subobject that starts 8 bytes into the thread block.
struct ThreadSymbols {
    char pad_0[0x1152c];
    SymTable *syms;                                 // 0x1152c
};
struct ThreadState {
    union {
        struct {
            int field_0;
            int field_4;
            ThreadSymbols symbols;
        };
        struct {
            char pad_0[0xec48];
            unsigned pasCount;                      // 0xec48: PAS numbers handed out
        };
    };
};
__declspec(thread) ThreadState tls_0;

enum tagMEMPOOL { PERMANENT = 0, INTERF = 8, TEMP = 9 };
void __fastcall SbvSetBit(tagBV *, unsigned long);
void __fastcall SbvClrBit(tagBV *, unsigned long);
void __fastcall SbvOr(tagBV *, tagBV *);
void __fastcall SbvCopy(tagBV *, tagBV *);
void __fastcall SbvMinus(tagBV *, tagBV *);
unsigned char __fastcall SbvTestBit(tagBV *, unsigned long);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL);
void __fastcall SbvFree(tagBV *);
void __fastcall SbvAnd(tagBV *, tagBV *);
unsigned long __fastcall SbvNext(tagBV *);
tagBV *__fastcall SbvCreateFrom(tagBV *);
tagPAS *__fastcall AddToPas(tagPAS *, tagSYM *, int);
__declspec(noinline) void __fastcall SymSetAddrTaken(tagSYM *sym)
{
    if (sym->flags & 2)
        return;
    for (tagSYM *s = sym->aliases; s; s = s->nextAlias)
        s->flags |= 2;
}

// One indirect operand remembered by the CSE table.
struct CseRef {
    Tuple *instr;                                   // 0x00
    Tuple *operand;                                 // 0x04
    long delta;                                     // 0x08
    CseRef *next;                                   // 0x0c
    CseRef *offsets;                                // 0x10
};
extern __declspec(thread) unsigned tls_ec60;        // highest PAS number filed
extern __declspec(thread) CseRef **tls_ecc8;         // references by value number
extern __declspec(thread) unsigned tls_eccc;         // entries used

char *__fastcall getmem(unsigned, unsigned);
int __fastcall ItfCSEConstDiff(unsigned, unsigned, long *);

CHECKED_READ(intrinNum)
CHECKED_READ(syms)
CHECKED_READ(index)
CHECKED_READ(kind)

// @ 0x101a5d60 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,20,21,22,23,24,25,26,27,28,29,30,31,16,17,18,19,32,33,34,35,36,37,38,39,40,41,42,43,46,44,45,47,48,49,50,53,54,55,51,52; counts entry=6 fill @1=6 @2=32 @3=0 @4=6 L4=38/672 L5#1=6/666 L5#2=584/82 L13=6/146 L23=146/1104 L24=846/258 L26=846/1452 L27=1166/286 L29=8/278 L31=12/266 L34=1098/68 @93=674 @94=8 @95=172 @96=674 L43=82/600 L46=80/2 @105=80 @106=0 @107=0 @108=80 L49#1=0/80 L49#2=0/80 L57=760/86 L63=750/10 L65#1=9/1 L65#3=1/0 L65#2=0/1 L66#1=6/4 L66#2=1/4 L79#1=14/132 L79#2=122/10; speed off; reg k0x11e edx
tagBLOCKLIST *__fastcall SetjmpGenAndKill(tagBLOCK *block, unsigned count, tagBV *locals, tagSYM **syms, tagBV *rest)
{
    ThreadSymbols *symbols = &tls_0.symbols;
    for (SymChunk *chunk = Read_syms(symbols)->head; chunk; chunk = chunk->next) {
        for (tagSYM *sym = chunk->symbols; sym < chunk->end; sym++) {
            if (sym->kind != 0x10 && sym->index)
                syms[sym->index] = sym;
        }
    }
    tagBV *tmp = BvAllocPbv(TEMP);
    tmp->pool = TEMP;
    tagBLOCKLIST *list = 0;
    unsigned bit = count;
    while (block) {
        tagBV *gen = BvAllocPbv(TEMP);
        gen->pool = TEMP;
        block->field_2c = gen;
        tagBV *kill = BvAllocPbv(TEMP);
        kill->pool = TEMP;
        block->field_30 = kill;
        tagBV *defs = BvAllocPbv(TEMP);
        defs->pool = TEMP;
        block->field_34 = defs;
        for (Tuple *t = block->begin; t != block->end; t = t->next) {
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            for (Tuple *s = t->src; s; s = s->next) {
                if (s->kind == 2) {
                    unsigned index = s->sym->index;
                    if (index) {
                        SbvSetBit(gen, index);
                        if (!SbvTestBit(defs, index))
                            SbvSetBit(kill, index);
                    }
                } else if (s->kind == 6) {
                    // Everything live on entry is generated by an indirect use.
                    SbvOr(gen, locals);
                    SbvCopy(tmp, locals);
                    SbvMinus(tmp, defs);
                    SbvOr(kill, tmp);
                }
            }
            for (Tuple *d = t->dst; d; d = d->next) {
                if (d->kind != 2)
                    continue;
                tagSYM *sym = d->sym;
                if (!sym->index)
                    continue;
                for (tagSYM *m = sym->aliases; m; m = m->nextAlias) {
                    if (sym->offset <= m->offset && sym->offset + sym->size >= m->offset + m->size) {
                        SbvSetBit(defs, m->index);
                        SbvClrBit(gen, m->index);
                    }
                    SbvClrBit(rest, m->index);
                }
                SbvSetBit(gen, sym->index);
            }
            if (t->kind == 0xe) {
                SbvSetBit(kill, bit++);
                SbvOr(gen, locals);
                SbvCopy(tmp, locals);
                SbvMinus(tmp, defs);
                SbvOr(kill, tmp);
            } else if (t->kind == 0x12) {
                unsigned short number = Read_intrinNum(t);
                if (number == 0xdb || (number = Read_intrinNum(t)) == 0x11e || number == 0x14c) {
                    if (!list || list->block != block) {
                        tagBLOCKLIST *node = (tagBLOCKLIST *)getmem(INTERF, sizeof(tagBLOCKLIST));
                        node->next = list;
                        node->block = block;
                        list = node;
                    }
                }
                SbvOr(gen, locals);
                SbvCopy(tmp, locals);
                SbvMinus(tmp, defs);
                SbvOr(kill, tmp);
            }
        }
        if (list && list->block == block)
            list->nextBit = bit;
        block = block->next;
    }
    SbvFree(tmp);
    return list;
}

// @ 0x101a59b0 forced 0,1,2,11,12,13,14,15,16,20,30,31,3,4,5,6,7,8,9,10,32,33,17,18,19,21,22,23,24,25,26,27,28,29,50,34,35,36,37,38,39,40,41,45,46,70,48,49,42,43,44,47,51,52,53,54,55,56,57,58,59,71,61,62,63,64,60,65,66,67,68,69; counts entry=6 fill @1=6 @2=140 @3=0 @4=6 L7=846/258 L9=846/1452 L11=1166/286 L15=1098/68 @37=674 @38=8 @39=172 @40=674 L21=82/600 L24=80/2 @49=80 @50=0 @51=0 @52=80 L27#1=0/80 L27#2=0/80 L32=760/86 @81=86 @82=82 @83=0 @84=86 L37=82/86 L42=4/82 @125=82 @126=628 @127=0 @128=82 L48=710/0 L59=750/10 L62#1=9/1 L62#2=0/1 L62#3=1/0 @173=0 @174=4 @175=0 @176=10 L64#2=10/4 L68=0/10 @205=0 @206=140 @207=0 @208=10 L71#2=10/140 L74=4/136 L75=136/0; speed off; reg _t$1#1 edx; reg t690 edi; prio _sym$1 last; reg s796 edi
tagFUNCINTERF *__fastcall GetFuncSetjmpInterf(tagBLOCK *block, tagSETJMPLIST *jumps, unsigned count,
                                             tagBV *locals, tagBV *all, tagSYM **syms, tagBV *rest)
{
    tagFUNCINTERF *result = 0;
    unsigned bit = count;
    while (block) {
        tagBV *working = block->field_38;
        for (Tuple *t = block->begin; t != block->end; t = t->next) {
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            for (Tuple *s = t->src; s; s = s->next) {
                unsigned char kind = s->kind;
                if (kind == 2) {
                    tagSYM *sym = s->sym;
                    if (Read_index(sym))
                        SbvSetBit(working, Read_index(sym));
                } else if (kind == 6) {
                    SbvOr(working, locals);
                }
            }
            for (Tuple *d = t->dst; d; d = d->next) {
                unsigned char kind = d->kind;
                if (kind != 2)
                    continue;
                tagSYM *sym = d->sym;
                if (!sym->index)
                    continue;
                for (tagSYM *m = sym->aliases; m; m = m->nextAlias) {
                    if (sym->offset <= m->offset && sym->offset + sym->size >= m->offset + m->size)
                        SbvClrBit(working, m->index);
                }
                SbvSetBit(working, sym->index);
            }
            if (t->kind == 0xe) {
                SbvOr(working, locals);
                tagBV *bv = BvAllocPbv(TEMP);
                bv->pool = TEMP;
                for (tagSETJMPLIST *j = jumps; j; j = j->next) {
                    if (SbvTestBit(j->snapshot, bit))
                        SbvOr(bv, j->snapshot);
                }
                SbvAnd(bv, working);
                SbvMinus(bv, rest);
                if (bv->head) {
                    tagFUNCINTERF *node = (tagFUNCINTERF *)getmem(INTERF, sizeof(tagFUNCINTERF));
                    Tuple::AppendSrcSymSet(t, tls_0.pasCount);
                    node->index = tls_0.pasCount++;
                    for (unsigned i = SbvNext(bv); i != ~0u; i = SbvNext(0)) {
                        tagSYM *p = syms[i]->aliases;
                        if (p->aliases->nextAlias)
                            SymSetAddrTaken(p);
                        else
                            p->flags |= 2;
                        node->symbols = AddToPas(node->symbols, p, 0);
                    }
                    node->next = result;
                    result = node;
                }
                SbvFree(bv);
                bit++;
            } else if (t->kind == 0x12) {
                SbvOr(working, locals);
                unsigned short number = Read_intrinNum(t);
                if (number == 0xdb || (number = Read_intrinNum(t)) == 0x11e || number == 0x14c) {
                    tagSETJMPLIST *item = jumps;
                    while (item && item->site != t)
                        item = item->next;
                    tagBV *bv = SbvCreateFrom(item->snapshot);
                    SbvOr(bv, working);
                    if (bv->head) {
                        Tuple::AppendDstSymSet(t, tls_0.pasCount);
                        item->index = tls_0.pasCount++;
                        for (unsigned i = SbvNext(bv); i != ~0u && i < count; i = SbvNext(0)) {
                            tagSYM *p = syms[i]->aliases;
                            item->symbols = AddToPas(item->symbols, p, 0);
                            if (!SbvTestBit(rest, p->index)) {
                                if (p->aliases->nextAlias)
                                    SymSetAddrTaken(p);
                                else
                                    p->flags |= 2;
                            }
                        }
                    }
                    SbvFree(bv);
                }
            }
        }
        SbvFree(block->field_2c); block->field_2c = 0;
        SbvFree(block->field_30); block->field_30 = 0;
        SbvFree(block->field_34); block->field_34 = 0;
        SbvFree(block->field_38); block->field_38 = 0;
        SbvFree(block->field_3c); block->field_3c = 0;
        SbvFree(block->field_48); block->field_48 = 0;
        SbvFree(block->field_4c); block->field_4c = 0;
        block = block->next;
    }
    return result;
}