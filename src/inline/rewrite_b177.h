// What RewriteFormal (inline.obj) reads and calls: it puts the actual argument in the place of an inlinee's formal.
// SubstituteReturnExpr, which does the same with the callee's return value, has declarations of its own.
#pragma once
#include "symbol.h"

struct tagSYMBOL;
struct tagSYM;
struct s_realt;
class Tuple;


enum { KIND_SYM = 2, KIND_DATA_ADDR, KIND_CODE_ADDR, KIND_6 = 6, KIND_INT_CONST, KIND_FLOAT_CONST };
enum { OP_REG = 0x4fb, OP_AUTO_SYM, OP_STATIC_SYM, OP_COPY = 0x510 };


struct tagACTUAL { int field_0[3]; Tuple *value; };


Tuple *MoveExpr(Tuple *t, int line);
tagSYM *SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset);
void SymSetAddrTaken(tagSYM *sym);
void assert(const unsigned short *file, int line);

static __forceinline int IsRegOrSym(Tuple *t) { return (1 << t->kind) & 6; }
static __forceinline bool IsKind3Or4(tagSYM *sym) { return sym->kind == 3 || sym->kind == 4; }
static __forceinline bool IsKind5Or6(tagSYM *sym) { return sym->kind == 5 || sym->kind == 6; }
