// What the inline.obj functions of addresses.cpp, calls.cpp, createarg.cpp, instrkills.cpp, misc2.cpp, removebesyms.cpp,
// scopes.cpp, shouldinline_t180.cpp and subq_1008ba80.cpp read of c2's structures.
#pragma once
#include "symbol.h"
#include "accessors.h"

struct tagSYM;
struct tagSYMBOL;
struct tagFUNC;
struct tagTUPLELIST;
struct tagBLOCKLIST;
class Tuple;


enum {
     KIND_SYM = 2, KIND_ADDR = 3, KIND_DATA_ADDR = 4, KIND_INDIR = 6, KIND_CONST = 7, KIND_FLOAT = 8,
    KIND_CALL = 0xe, KIND_BRANCH = 0x11, KIND_INTRINSIC = 0x12, 
};
enum { SYM_ADDRESS_TAKEN = 2 };                         // tagSYM::flags

struct tagCALLINFO {
    struct tagCALLSITE *site;                           // 0x00
    char field_4[0x12];
    unsigned short flags;                               // 0x16
    char field_18[0x32];
    unsigned char field_4a;
};
struct tagCALLSITE {
    char field_0[0x38];
    unsigned flags;                                     // 0x38
};



CHECKED_READ(kind)
CHECKED_READ(sym)
CHECKED_READ(def)

// The mask passes through the parameter of a second helper: it is kept as a value (`and`, not `test`), and unlike a named
// local it gets no stack slot.
static __forceinline int Kept(int mask)
{
    __assume((unsigned)mask <= 0xfff);
    return mask;
}
// Whether the leaf's kind is one of the kinds in the mask.
static __forceinline int KindIn(const Tuple *t, int kinds)
{
    return Kept((1 << Read_kind(t)) & kinds);
}
// The same with a named mask, which does get a stack slot.
static __forceinline int KindIs(const Tuple *t, int kinds)
{
    int mask = (1 << Read_kind(t)) & kinds;
    __assume((unsigned)mask <= 0xfff);
    return mask;
}
static __forceinline int IsReg(const Tuple *t)
{
    return KindIn(t, 6);
}

enum { OP_LDOBJ = 0x524, OP_ASSIGN = 0x50d };
