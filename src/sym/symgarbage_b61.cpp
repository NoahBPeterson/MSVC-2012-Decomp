// Collecting the back-end symbols a function no longer uses.
#include "sympool.h"
#include "besymtab.h"
#include "func.h"
#include "symbol.h"
#include "context.h"

struct tagSYMBOL;
struct tagBV;
struct tagSYMWALKDATA;

// A back-end symbol, 0x64 bytes (the fields the collector reads).

// A run of symbols in one allocation.

// The function's symbol table: its chunks and the free lists.


void SymWalkFunction(tagFUNC *, void (__fastcall *)(tagSYMWALKDATA *), int);
void SymMarkVisited(tagSYMWALKDATA *);
void SSSetBESym(tagSYMBOL *, tagSYM *);
void SbvClrBit(tagBV *, unsigned long);

static __forceinline int ManagedMode()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state->managed;
}

// Marks the symbols the function reaches, then puts the variables that were not reached on the free lists.
// @ 0x10090610 forced 0,1,2,3,9,10,11,12,14,15,16,17,18,19,20,21,4,5,6,7,8,13/22,23,24,25,26,27,28; counts entry=100000 fill L3#1=100000/0 L22#1=1/0 L25#1=1/50 vflags@1=2 v@1=0:1000; reg __tls_array ebx; reg __tls_index edi; reg t440 edx; reg t422 eax; reg chunk ebx; reg visited edi; reg dead edi; reg freed esi; prio sym first; prio chunk first; reg t449 ecx; reg t440#2 eax
int SymGarbageCollection(tagFUNC *func)
{
    int freed = 0;
    if ((func->flags & 0x80000) && !ManagedMode())
        return 0;
    SymWalkFunction(func, SymMarkVisited, 0);
    for (tagSYMPOOL *chunk = tlsContext.symtab->pools; chunk; chunk = chunk->next) {
        for (tagSYM *sym = chunk->symbols; sym < chunk->free; ++sym) {
            if (sym->kind == 0x10 || sym->kind != 3 || sym->base != sym)
                continue;
            int visited = 0;
            for (tagSYM *s = sym; s; s = s->overlaps_10) {
                if (s->flags_a & 2) {
                    s->flags_a &= ~2;
                    visited = 1;
                }
            }
            if (visited)
                continue;
            ++freed;
            tagSYM *dead = sym;
            unsigned char kind = sym->kind;
            if (sym->symbol)
                SSSetBESym(sym->symbol, 0);
            tagSYM *next;
            for (; dead; dead = next) {
                next = dead->overlaps_10;
                unsigned long key = dead->key;
                dead->kind = 0x10;
                switch (kind) {
                case 3:
                    dead->nextFree = tlsContext.symtab->freeTemps;
                    tlsContext.symtab->freeTemps = dead;
                    break;
                case 4:
                case 5:
                    SbvClrBit(tlsContext.symtab->frameKeys, key);
                    dead->nextFree = tlsContext.symtab->freeFrame;
                    tlsContext.symtab->freeFrame = dead;
                    break;
                case 7:
                case 8:
                    SbvClrBit(tlsContext.symtab->globalKeys, key);
                    SbvClrBit(tlsContext.symtab->staticSyms, key);
                    dead->nextFree = tlsContext.symtab->freeGlobals;
                    tlsContext.symtab->freeGlobals = dead;
                    break;
                case 9:
                case 10:
                case 11:
                    dead->nextFree = tlsContext.symtab->freeOther;
                    tlsContext.symtab->freeOther = dead;
                    break;
                default:
                    __assume(0);
                }
            }
        }
    }
    return freed;
}
