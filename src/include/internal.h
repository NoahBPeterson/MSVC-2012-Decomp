// Internal compiler structures, reconstructed from the offsets used by the back-end functions.
#pragma once
#include "symbol.h"
#include "tuple.h"

struct tagBV;


// The operand list of a tuple, and the symbol that a register operand refers to.
struct tagREGION {
    int field_0;
    int field_4;
    int field_8;
    tagREGION *next;
};

void SbvSetBit(tagBV *bv, unsigned __int64 bit);
enum tagMEMPOOL { tagMEMPOOL_8 = 8 };
struct tagFUNC;
struct tagBLOCK;
struct tagLOOP;
struct tagASMINFO;
struct _eh_info;
struct SCOPESTACK;
struct tagPASBVPAIR;
struct BottomUpInformation;

Tuple *NColInstrContainsImmed(Tuple *instr, Tuple *a);
