// build: ltcg
// Initialisation of the statement form of a function: every basic block is split until it holds statements, or
// labels and pragmas, or a single tuple that is neither.
#include "tuple.h"
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)

struct tagSYM {
    char field_0[0x18];
    Tuple *definition;
};

struct tagBLOCK {
    tagBLOCK *next;
    char field_4[0x18];
    Tuple *marker;              // 0x1c
    Tuple *last;
};

struct tagFLOWGRAPH {
    tagBLOCK *blocks;
};

struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    tagFLOWGRAPH *graph;
};

int __fastcall FgNumberBlocksHelper(tagFLOWGRAPH *graph, tagSYMBOL *func, int);
void __fastcall SsaSetContainingBlocks(tagFUNC *func);
bool __fastcall VNF_IsAllowableStmtFormIntrinsic(Tuple *t);
tagBLOCK *__fastcall VNF_InsertStmtBlock(tagFUNC *func, tagBLOCK *b, Tuple *t);

// What the test of an intrinsic calls: bodies, for the link has to see that none of them writes memory. It then reads
// the tuple's kind again after the call instead of saving it. GetOpcode is a stand-in for its table (src/vect_opcode).
extern __declspec(thread) int tls_1073c;
extern __declspec(thread) unsigned *tls_850;

class VectorOpcodeTable {
public:
    static unsigned long __fastcall HasOpcode(unsigned short intrinsic);
    static unsigned long __fastcall GetOpcode(unsigned short intrinsic);
};

__declspec(noinline) unsigned long __fastcall VectorOpcodeTable::GetOpcode(unsigned short intrinsic)
{
    if (tls_850[0xe6] & 0x200000)
        return 0x4f6;
    return intrinsic == 0xd ? 0x56a : 0x559;
}

__declspec(noinline) unsigned long __fastcall VectorOpcodeTable::HasOpcode(unsigned short intrinsic)
{
    return GetOpcode(intrinsic) != 0x4f6;
}

__declspec(noinline) int __fastcall PogoMdIntrinIsCall(unsigned short intrinsic)
{
    int number = intrinsic;
    return number == 0xd8 || number == 0xdb || number == 0x11e || number == 0x12b
        || (number > 0x150 && number <= 0x152);
}

__declspec(noinline) bool __fastcall VNF_IsAllowableStmtFormIntrinsic(Tuple *t)
{
    if (tls_1073c) {
        if (PogoMdIntrinIsCall(t->intrinNum))
            return false;
    }
    return VectorOpcodeTable::HasOpcode(t->intrinNum) ? true : false;
}

// @ 0x101065a0 forced 0,1,2,10,15,16,18,19,20,21,22,25,26,27,28,29,30,33,34,35,36,37,23,31,32,3,6,7,9,17,11,12,13,14,24,4,5,8; shrinkwrap off; recalcload dst off
void __fastcall VNF_InitStmtForm(tagFUNC *func)
{
    tagBLOCK *nextBlock;
    for (tagBLOCK *b = func->graph->blocks; b; b = nextBlock) {
        nextBlock = b->next;
        Tuple *last = b->last;
        bool inStatements = false;      // what the block holds so far
        bool inPragma = false;
        bool inOthers = false;
        Tuple *next;
        for (Tuple *t = b->marker->next; t != last; t = next) {
            next = t->next;
            if (!(t->flags & TUPLE_IS_INSTR)) {
                if (inOthers && t->kind == 0x16)
                    b = VNF_InsertStmtBlock(func, b, t);
                if (inPragma || inStatements)
                    b = VNF_InsertStmtBlock(func, b, t);
                inOthers = true;
                inStatements = false;
                inPragma = false;
            } else if (t->opcode == 0x529) {
                if (inStatements || inOthers)
                    b = VNF_InsertStmtBlock(func, b, t);
                inStatements = false;
                inOthers = false;
                inPragma = true;
            } else {
                if (inPragma || inOthers) {
                    b = VNF_InsertStmtBlock(func, b, t);
                    inOthers = false;
                    inStatements = true;
                    inPragma = false;
                }
                Tuple *after = t->next;
                unsigned char afterKind;
                if (after && (afterKind = after->kind, _ReadWriteBarrier(), afterKind != KIND_BLOCK)) {
                    Tuple *dst = t->dst;
                    if (t->kind == 0xe || t->kind == 0xf
                        || (t->kind == 0x12 && !VNF_IsAllowableStmtFormIntrinsic(t))
                        || t->kind == 0x14 || t->kind == 0x11
                        || (dst && !(((1 << dst->kind) & 6) && dst->sym->definition))) {
                        b = VNF_InsertStmtBlock(func, b, t->next);
                        inOthers = false;
                        inStatements = false;
                        inPragma = false;
                    } else {
                        inStatements = true;
                        inOthers = false;
                        inPragma = false;
                    }
                }
            }
        }
    }
    FgNumberBlocksHelper(func->graph, func->symbol, 1);
    SsaSetContainingBlocks(func);
}
