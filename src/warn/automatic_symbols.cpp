#include "analysis_types.h"
#include "context.h"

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

// @ 0x10104070 forced 0,1,2,14,3,4,5,11,12,10,13,6,7,8,9~,15,16,17; speed off
unsigned long EnumerateAutomatics()
{
    unsigned long count = 0;
    for (SymbolPage *page = tlsContext.symtab->pages; page; page = page->next) {
        for (tagSYM *sym = page->symbols; sym < page->end; ++sym) {
            if (sym->kind == 0x10 || sym->root != sym)
                continue;
            if (sym->root->symbol && !sym->symbol->field_35 && sym->kind == 4) {
                tagSYM *part = sym;
                do {
                    part->index_38 = ++count;
                    part = part->next;
                } while (part);
            } else {
                for (tagSYM *part = sym; part; part = part->next)
                    part->index_38 = 0;
            }
        }
    }
    return count;
}

int WrnHasDefOfAutoSym(Tuple *, tagSYM *);

// @ 0x100f83a0 forced 0,13,14,15,16,17,1,2,12,3,11,4,5,6,9,19,20,10,18/7,8
int WrnQuestionIsC4701(tagBLOCK *block, tagSYM *sym)
{
    int question = 0;
    for (Tuple *t = block->marker->next; t != block->last; t = t->next) {
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        for (Tuple *src = t->src; src; src = src->next) {
            if (src->kind != 2)
                continue;
            tagSYM *use = src->sym;
            if (use->index_38 &&use->root == sym->root && overlaps(sym, use)) {
                if (t->opcode != 0x552)
                    return 0;
                question = 1;
            }
        }
        if (WrnHasDefOfAutoSym(t, sym))
            return question;
    }
    return 0;
}
