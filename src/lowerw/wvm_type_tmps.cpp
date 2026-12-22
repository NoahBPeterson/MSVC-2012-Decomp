// Assigning CLR type signatures to temporary symbols, lowerw.obj.
#include "fleet/lowerw_s007.h"

struct TlsLineState {
    char pad_0[0xdcb0];
    unsigned long lineFromBase;             // +0xdcb0
    char pad_1[8];
    unsigned long line;                     // +0xdcbc
};
extern __declspec(thread) TlsLineState tls_8;

void __fastcall WvmClearVisitedSym(tagFUNC *);
tagCORSIG *__fastcall WvmGetTypeSigSrc(Tuple *);
void __fastcall SymPromoteTmpvar(tagSYM *, int);

// A symbol in the symbol table (fields read by type-signature assignment).
#pragma pack(push, 1)
struct TypeSymbol {
    char pad_0[0x20];
    unsigned long flags_20;                 // +0x20
    char pad_24[0x35 - 0x24];
    unsigned char field_35;                 // +0x35
    char pad_36[0x55 - 0x36];
    tagCORSIG *managedSignature;            // +0x55
};
#pragma pack(pop)

struct tagSYM {
    char pad_0[4];
    TypeSymbol *symbol;                     // +4
    unsigned char storage;                  // +8
    char pad_9;
    unsigned char flags_a;                  // +a
    char pad_b;
    tagSYM *base;                           // +c
    tagSYM *nextEquiv;                      // +10
    char pad_14[4];
    Tuple *definition;                      // +18
};

struct TypeInstr {
    char pad_0[4];
    TypeInstr *next;                        // +4
    char pad_8[5];
    unsigned char flags;                    // +0xd
    char pad_e[0x12];
    unsigned short line;                    // +0x20
    char pad_22[0x12];
    Tuple *dst;                             // +0x34
};
struct TypeList { char pad_0[0x1c]; TypeInstr *head; };
struct TypeBody { TypeList *list; };
struct tagFUNC {
    char pad_0[8];
    TypeBody *inner;                        // +8
    char pad_c[0x3c];
    unsigned long lineBase;                 // +0x48
};

// @ 0x100efc60 open 84%
void __fastcall WvmTypeTmps(tagFUNC *func)
{
    WvmClearVisitedSym(func);
    TypeInstr *instr = func->inner->list->head;
    while (instr) {
        if (instr->flags & 1) {
            tls_8.line = instr->line;
            if (instr->line)
                tls_8.lineFromBase = (unsigned long)instr->line + func->lineBase;
            for (Tuple *t = instr->dst; t; t = t->next) {
                unsigned mask = (1u << t->kind) & 6;
                if (t->kind == 2 && mask && ((tagSYM *)t->field_24)->definition)
                    continue;
                tagSYM *sym = (tagSYM *)t->field_24;
                TypeSymbol *besym = sym->base->symbol;
                if (mask && sym->storage != 3 &&
                    (!besym || besym->field_35 != 0x26))
                    continue;
                if (besym && (besym->flags_20 & 0x2000000)) {
                    if (!(sym->flags_a & 2) || besym->managedSignature)
                        continue;
                }
                tagCORSIG *sig = WvmGetTypeSigSrc((Tuple *)instr);
                if (!sig)
                    continue;
                if (!besym)
                    SymPromoteTmpvar(sym, 0);
                else
                    besym = sym->symbol;
                besym->flags_20 |= 0x2000000;
                besym->managedSignature = sig;
                sym->flags_a |= 2;
            }
        }
        instr = instr->next;
    }
    WvmClearVisitedSym(func);
}
