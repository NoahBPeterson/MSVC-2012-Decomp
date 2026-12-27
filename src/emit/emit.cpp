// Emission support: null operations, symbol flags and segment association.
#include "fleet/tuple_s082.h"
#include "context.h"
#include "access.h"

struct DATABUF;

// The fields of tagSYMBOL that the emitter touches.
struct tagSYMBOL {
    unsigned char pad_c[0xc];
    tagSYMBOL *field_c;
    unsigned char pad_20[0x20 - 0x10];
    unsigned char flags_20;
    unsigned char pad_34[0x34 - 0x21];
    unsigned char kind_34;
    unsigned char pad35;
    unsigned char flags_36;
};

struct tagFUNC;
struct initil;
struct comment;

// The functions of an output that needs nothing done (obj_start_b33.cpp). The linker keeps one of those that take their
// parameters away alike: enop_v for these seven, enop_ul_psym_us for the next.
void enop_func(tagFUNC *) {}
void enop_psym(tagSYMBOL *) {}
void enop_psym_pbuf(tagSYMBOL *, DATABUF *) {}
void enop_psym_pc_i_l(tagSYMBOL *, int) {}
void enop_pc_ui(const char *, unsigned) {}
void enop_ul_psym(unsigned long, tagSYMBOL *) {}
void enop_pcomment(comment *) {}
void enop_ul_psym_bool(unsigned long, tagSYMBOL *, unsigned char) {}
void enop_ul_psym_psym_pbuf(unsigned long, tagSYMBOL *, tagSYMBOL *, DATABUF *) {}      // one copy with the next

long enop_pinitil_psym_psym_i(initil *, tagSYMBOL *, tagSYMBOL *, int) { return 0; }       // one copy with CMemoryIStream::Commit

// @ 0x101c1b80 exact
// Two of the four arguments are passed in registers; the other two are on the stack.
void __fastcall enop_psym_psym_i_u(tagSYMBOL *, tagSYMBOL *, int, unsigned)
{
}

// @ 0x101c1dd0 exact
void __fastcall ob_nopsymbol(tagSYMBOL *sym)
{
    if (sym->kind_34 == 1 || sym->kind_34 == 4)
        sym->flags_36 |= 2;
}

tagSYMBOL *__fastcall extract_base_text_segm(tagSYMBOL *);
tagSYMBOL *__fastcall build_septext_segm(tagSYMBOL *);
tagSYMBOL *__fastcall new_assocseg(tagSYMBOL *, tagSYMBOL *, int);

// @ 0x101c1b50 exact
tagSYMBOL *__fastcall build_septext_segm_comdat(tagSYMBOL *sym)
{
    tagSYMBOL *seg = build_septext_segm(extract_base_text_segm(sym->field_c));
    if (sym->flags_20 & 0x20)
        seg = new_assocseg(sym->field_c, seg, 5);
    return seg;
}

struct EmitNode {
    EmitNode *next;
    tagSYMBOL *symbol;
};
struct tagModEmit {
    tagModEmit *next;
    void *field_4;
    unsigned char pad[0x18 - 8];
    EmitNode *emitHead;
    void *field_1c;
};

struct tagMOD;
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;

// @ 0x101c1b00 exact
void __fastcall EmitClearEmitList()
{
    for (tagModEmit *mod = (tagModEmit *)ModListHead.value; mod; mod = mod->next) {
        tlsContext.moduleName = mod->field_4;
        for (EmitNode *n = mod->emitHead; n; n = n->next)
            n->symbol->flags_36 &= 0xfe;
        mod->emitHead = 0;
        mod->field_1c = 0;
    }
}
