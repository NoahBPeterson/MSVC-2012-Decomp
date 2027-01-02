// What the vectoriser's walks over a loop's statements share. Offsets are read off the code of 17.00.61030.
#pragma once
#include "symbol.h"

struct tagFUNC;
struct tagBV;
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
enum ISA_AVAILABILITY { ISA_NONE };
enum tagMEMPOOL { POOL_0 };


// Declared here and not taken from tuple.h, whose makers lack some of the public signatures.

struct SymBase {
    char field_0[0x10];
    tagSYM *next;                  // more than one symbol shares the storage
};


// A statement of a loop is a basic block here.
struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    char field_8[0x14];
    Tuple *first;                  // 0x1c: its marker
    Tuple *last;                   // 0x20
    char field_24[0x88];
    Tuple *loop;                   // 0xac: the DO loop it stands in
    char field_b0[8];
    int order;                     // 0xb8
};

// The record behind Tuple::field_3c of a DO loop.
struct DoLoop {
    Tuple *lower;                  // 0
    Tuple *upper;                  // 4
    char field_8[0xc];
    Tuple *stride;                 // 0x14
    char field_18[8];
    Tuple *iv;                     // 0x20
    Tuple *body;                   // 0x24: the marker of the first statement
    Tuple *entry;                  // 0x28
    Tuple *exit;                   // 0x2c
    int field_30;
    int level;                     // 0x34
    bool field_38;
    char field_39[0xc];
    bool field_45;
    char field_46[2];
    int field_48;
    bool field_4c, field_4d, field_4e, field_4f, field_50;
    char field_51[3];
    Tuple *bodyEnd;                // 0x54
    Tuple *entryEnd;               // 0x58
    Tuple *exitEnd;                // 0x5c
    tagBV *field_60;
    tagBV *field_64;
    char field_68[4];
    Tuple *sibling;                // 0x6c
    Tuple *outer;                  // 0x70
    char field_74[0x3c];
    bool field_b0, field_b1, field_b2, field_b3;
    char field_b4[0xd];
    bool field_c1, field_c2;
    char field_c3[5];
    double field_c8;
    double field_d0;
    char field_d8[8];
    int field_e0;
};

// The reads that the original does again at every use (docs/codegen.md, *Reading fields*).
static __forceinline DoLoop *LoopOf(Tuple *t) { __assume(t != 0); return (DoLoop *)t->field_3c; }
static __forceinline Tuple *PrevOf(Tuple *t) { __assume(t != 0); return t->prev; }
static __forceinline unsigned char KindOf(Tuple *t) { unsigned char kind = t->kind; __assume(t != 0); return kind; }
static __forceinline Tuple *IvOf(DoLoop *info) { __assume(info != 0); return info->iv; }
static __forceinline Tuple *ExitOf(DoLoop *info) { __assume(info != 0); return info->exit; }
static __forceinline tagBLOCK *BlockOf(Tuple *marker) { return (tagBLOCK *)marker->field_28; }
static __forceinline tagSYM *SymOf(Tuple *leaf) { __assume(leaf != 0); return leaf->sym; }
static __forceinline Tuple *DefOf(tagSYM *sym) { __assume(sym != 0); return sym->def; }

// The statement after this one: a nested DO loop counts as one statement.
static __forceinline tagBLOCK *NextStatement(tagBLOCK *stmt)
{
    if (stmt->last->prev->kind == 0x1f)
        return BlockOf(stmt->last->prev->next);
    return stmt->next;
}

// The same with the last instruction read again, as some of the walks do it.
static __forceinline tagBLOCK *NextStatementChecked(tagBLOCK *stmt)
{
    if (KindOf(PrevOf(stmt->last)) == 0x1f)
        return BlockOf(PrevOf(stmt->last)->next);
    return stmt->next;
}

static __forceinline unsigned SymMask(Tuple *leaf)
{
    unsigned mask = (1u << leaf->kind) & 6;
    __assume(mask <= 6);           // keeps the full-width and
    return mask;
}

static __forceinline unsigned MemMask(Tuple *leaf)
{
    unsigned mask = (1u << leaf->kind) & 0x60;
    __assume(mask <= 0x60);
    return mask;
}

static __forceinline bool HasDef(Tuple *leaf) { return SymMask(leaf) && leaf->sym->def; }

void SymSetSyDef(tagSYM *, Tuple *);

// Makes an instruction the definition of the temporary it writes.
static __forceinline void SetDef(tagSYM *sym, Tuple *def)
{
    if (!sym->base->next)
        sym->def = def;
    else
        SymSetSyDef(sym, def);
}

static __forceinline void SetLeafDef(Tuple *leaf, Tuple *def)
{
    if (SymMask(leaf)) {
        tagSYM *sym = leaf->sym;
        if (sym->def)
            SetDef(sym, def);
    }
}
