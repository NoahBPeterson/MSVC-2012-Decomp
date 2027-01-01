#include "func.h"
#include "symbol.h"
#include "tuple.h"
#include "context.h"


struct tagBLOCK;
#include "block.h"



struct tagSOURCEHASH;

unsigned long __fastcall LinVirtualToPhysicalExtended(unsigned long, unsigned short **, tagSOURCEHASH **);
unsigned char __fastcall LiFSetNewFile();
void __fastcall LiAddLineNum(unsigned long);

// @ 0x101ceaf0 exact
void __fastcall LiInitLineNumberList(tagFUNC *func)
{
    tlsContext.curLine = 0;
    tlsContext.firstLine = 0;
    tlsContext.markOffset = 0;
    tlsContext.markLine = 0;
    for (tagBLOCK *p = tlsContext.tls_6b4; p; p = p->next)
        p->succs_int = 0;
    unsigned long prev = 0;
    // Two slots: the original keeps the hash pointer in the second dword of an 8-byte local at ebp-8,
    // with the address temporary above it, so the frame is 0xc.
    tagSOURCEHASH *hash[2];
    tlsContext.sourceLine = 0;
    for (tagSYM *sym = (tagSYM *)func->graph->first->first; sym; sym = sym->next_4) {
        unsigned short line = sym->line;
        if (line && sym->kind_c != 0x16) {
            hash[1] = 0;
            unsigned long addr = line + func->firstLine;
            unsigned long physical = LinVirtualToPhysicalExtended(addr, &tlsContext.tls_dcc4, &hash[1]);
            if (physical != 0xfeefee && physical != 0xf00f00) {
                ((unsigned long &)tlsContext.sourceLine) = physical;
                if (LiFSetNewFile()) {
                    LiAddLineNum(((unsigned long &)tlsContext.sourceLine) - 1);
                    prev = 0;
                }
                if (prev != ((unsigned long &)tlsContext.sourceLine)) {
                    prev = ((unsigned long &)tlsContext.sourceLine);
                    LiAddLineNum(((unsigned long &)tlsContext.sourceLine));
                }
            }
        }
    }
}
