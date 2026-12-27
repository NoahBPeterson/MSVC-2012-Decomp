// src/bgi/bgi.h as main has it; files written against that version build with this one
// Declarations for the buffer-guard-integrity (bgi) routines of c2.dll.
// Only the types needed to write these functions; members are named after
// what the surrounding code reads, field_N where that is not known.
#pragma once
#include "tuple.h"

struct tagSYMBOL;
struct tagSYM;
struct tagFUNC;
struct tagMOD;
struct initil;
struct tagMEMPOOL;
struct rwlock;

struct _tag_NSYMLIST { void *first; void *last; };

// External helpers.  C++ linkage gives the same decorated names as c2.dll.
void *__fastcall getmem(unsigned int cb, unsigned int flags);
extern "C" int __declspec(dllimport) __cdecl sprintf_s(char *buf, unsigned int size, const char *fmt, ...);
tagSYMBOL *__fastcall CreateInitializerSymbol(char *name, tagSYMBOL *sym, long flags, unsigned char f8);
initil *__fastcall new_init(int type);
initil ***__fastcall InitCreateSymbolicSubrec(initil **out, tagSYMBOL *sym, long offset, char seg, int type);
initil *__fastcall put_init(initil *list, initil *item);
tagSYMBOL *__fastcall putsym(void *tab, tagSYMBOL *sym, int flags);
unsigned int __fastcall SSMarkWasUsed(tagSYMBOL *sym);
void __fastcall AppendToModuleEmitList(void *a, void *b);

extern void *Symtab0;
extern int g_103e7984;
extern int g_103e7990;
extern int g_103e7978;
