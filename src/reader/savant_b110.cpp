// Three functions of different object files, worked on together (batch 110).
#include "arc.h"
#include "bottomup.h"
#include "func.h"
#include "block.h"
#include "symbol.h"
#include "tuple.h"
#include "context.h"
#include "fesymbol.h"

// A module of the linker's symbol table.
struct tagMOD;

// The symbol table entry (p2symtab.obj). Only the fields these functions read.

// The backend symbol (tagSYM).

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled {
public:
    T value;
};
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103ea430;
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern AccessControlled<int, ValidateNoWorkerWrite> Fcvtcil;

tagSYMBOL *symlook(unsigned long, tagMOD *);

// @ 0x10123280 forced 0,1,2,3,23,4,7,8,11,12,15,16,17,18,20,21,19,22,5,6~,13,14~/9,10; shrinkwrap off
void __fastcall SsrFixAaAddressed(tagSYMBOL *sym)
{
    if (sym->flags & 0x2000)
        return;
    if (!g_103ea430.value) {
        sym->flags |= 0x2000;
        return;
    }
    if (sym->field_34 != 1 && sym->field_34 != 4)
        return;
    if (sym->field_34 == 1) {
        if (sym->storageFlags & 0x20) {
            sym->flags |= 0x2000;
            return;
        }
        if (sym->flags & 0x400) {
            sym->flags |= 0x2000;
            return;
        }
    }
    if (sym->field_34 == 4) {
        if (sym->field_3d_u8 & 1) {
            tagSYMBOL *found = symlook(sym->field_5c, sym->module);
            if (found)
                found->flags |= 0x2000;
        }
        if (sym->flags & 0x200000) {
            sym->flags |= 0x2000;
            return;
        }
    } else if (sym->flags & 0x200000) {
        if (sym->flags & 0x1000000) {
            sym->flags |= 0x2000;
            return;
        }
    }
    if (sym->flags_3b & 0x200) {
        sym->flags |= 0x2000;
        return;
    }
    if (Ltcg.value && !Fcvtcil.value)
        return;
    if (sym->field_34 == 1 && (sym->flags_3b & 0x1e0) != 0x80) {
        sym->flags |= 0x2000;
        return;
    }
    if (sym->field_34 == 4 && (sym->flags_3b & 0x1e0) != 0x60) {
        sym->flags |= 0x2000;
        return;
    }
}

