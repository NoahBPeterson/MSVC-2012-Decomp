// The comment at the end of an instruction's line in the listing.
#define TUPLETYPE_COPY __forceinline    // the copy is in line in rarely run code too
#include "module.h"
#include "fesymbol.h"
#include "tuple.h"
#include "context.h"
struct tagBLOCK;

struct SymRef {
    char field_0[4];
    tagSYMBOL *sym;             // 0x04
};

int __cdecl LiPrint(const char *fmt, ...);
int __fastcall LiNextComment(int n);
int __fastcall LiUndnameComment(tagSYMBOL *s, int n);

extern const __int64 Opcode_dope[];
extern const char Opcode_oprnum[];
extern TupleType g_103fa7f4;


// The thread's block.
#pragma pack(push, 1)
#pragma pack(pop)

// A mangled public name gets its undecorated form as a comment.
#define UNDNAME_COMMENT(s) {                                                     \
        tagSYMBOL *sym = (s);                                                   \
        if (sym && (sym->field_34 == 4 || sym->field_34 == 1) && sym->field_35 == 0 && *sym->name == '?') \
            col = LiUndnameComment(sym, col);                                   \
    }

// @ 0x10251a30 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,37,38,25,26,27,28,29,30,31,32,33,35,34,36,39; speed off; counts entry=0 bi@17.0=0:0:0 fill; reg _col$1 ecx
void __fastcall MdPrintComment(Tuple *t, char *s, int n)
{
    int col = 1;
    Tuple *op = 0;
    if ((tlsContext.module->field_394_u8 & 8) && n > 0) {
        col = LiNextComment(col);
        tlsContext.column += LiPrint("bytes=%d", n);
    }
    for (n = 0; n < Opcode_oprnum[t->opcode]; n++) {
        if (op == 0) {
            if (Opcode_dope[t->opcode] & 0x800)
                op = t->dst;
            else if (Opcode_dope[t->opcode] & 0x4000000)
                op = t->dst;
            else
                op = t->src;
        } else if (op == t->dst) {
            op = t->src;
        } else {
            op = op->next;
        }
        switch (op->opcode) {
        case 0x4f7: {
            __int64 v = op->value;
            if (v >= 0x20 || v <= -0x20) {
                col = LiNextComment(col);
                if (Tuple::FixIval(v, g_103fa7f4) == v)
                    tlsContext.column += LiPrint("%.8lxH", v);
                else
                    tlsContext.column += LiPrint("%.16I64xH", v);
            }
            break;
        }
        case 0x4fc:
        case 0x4fe:
        case 0x4ff:
        case 0x500:
        case 0x501:
            break;
        case 0x505:
        case 0x506:
            UNDNAME_COMMENT(op->symbol);
            break;
        case 0x502:
            UNDNAME_COMMENT(((SymRef *)op->indirectSym)->sym);
            break;
        case 0x4fd:
            UNDNAME_COMMENT(((SymRef *)op->ref)->sym);
            break;
        default:
            continue;
        }
    }
}
