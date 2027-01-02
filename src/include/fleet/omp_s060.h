// src/include/omp.h as fleet session s060 wrote it; its files build with this one
// Declarations of the OpenMP lowering helpers, in omp.obj and elsewhere.
// The signatures reproduce the decorated names in the public symbol file.
#pragma once
#include "tuple.h"

struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagFUNC;
struct tagBLKNEST;
struct tagCORSIG;
struct OMPHELPER_ENUM_tag {};
struct tagBLKNEST {
    char pad[0x14];
    Tuple *field_14;
};

// The helper selectors are an enum with 4-byte values.
enum OMPHELPER_ENUM { OMPH_MIN = 0 };

typedef void(__fastcall *OmpInsertFn)(Tuple *, Tuple *);

Tuple *__fastcall OmpMakeHelperCall(OMPHELPER_ENUM helper, OmpInsertFn where, Tuple *t);
struct tagSYMBOL;
tagSYMBOL *__fastcall OmpLibHelper(OMPHELPER_ENUM helper, unsigned long flags);
Tuple *__fastcall OmpFindNextInstr(Tuple *t);
Tuple *__fastcall OmpDoBarrier(Tuple *t);
void __fastcall OmpAddSymArg(Tuple *t, tagSYM *sym);
void __fastcall OmpAddIntConstArg(Tuple *t, TupleType type, __int64 value);
tagBLKNEST *__fastcall OtlGetBlkNestNode(Tuple *t);
Tuple *__fastcall OmpDoOrdered(Tuple *t);
