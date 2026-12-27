// The tables by MSIL opcode, from WVM_FIRSTWVM on.
#include "wvm_opcodes.h"

class Tuple;
struct tagCILMETASCOPE;
typedef Tuple *(__fastcall *OperandReader)(tagCILMETASCOPE *, unsigned char **, unsigned *);

Tuple *MSILGenArgNum0(tagCILMETASCOPE *, unsigned char **, unsigned *),
    *MSILGenArgNum1(tagCILMETASCOPE *, unsigned char **, unsigned *),
    *MSILGenArgNum2(tagCILMETASCOPE *, unsigned char **, unsigned *),
    *MSILGenArgNum3(tagCILMETASCOPE *, unsigned char **, unsigned *),
    *MSILGenConst0(tagCILMETASCOPE *, unsigned char **, unsigned *),
    *MSILGenConst1(tagCILMETASCOPE *, unsigned char **, unsigned *),
    *MSILGenConst2(tagCILMETASCOPE *, unsigned char **, unsigned *),
    *MSILGenConst3(tagCILMETASCOPE *, unsigned char **, unsigned *),
    *MSILGenConst4(tagCILMETASCOPE *, unsigned char **, unsigned *),
    *MSILGenConst5(tagCILMETASCOPE *, unsigned char **, unsigned *),
    *MSILGenConst6(tagCILMETASCOPE *, unsigned char **, unsigned *),
    *MSILGenConst7(tagCILMETASCOPE *, unsigned char **, unsigned *),
    *MSILGenConst8(tagCILMETASCOPE *, unsigned char **, unsigned *),
    *MSILGenConstM1(tagCILMETASCOPE *, unsigned char **, unsigned *),
    *MSILGenLocNum0(tagCILMETASCOPE *, unsigned char **, unsigned *),
    *MSILGenLocNum1(tagCILMETASCOPE *, unsigned char **, unsigned *),
    *MSILGenLocNum2(tagCILMETASCOPE *, unsigned char **, unsigned *),
    *MSILGenLocNum3(tagCILMETASCOPE *, unsigned char **, unsigned *),
    *MSILReadAnnPhi(tagCILMETASCOPE *, unsigned char **, unsigned *),
    *MSILReadArgNum(tagCILMETASCOPE *, unsigned char **, unsigned *),
    *MSILReadArgNum_S(tagCILMETASCOPE *, unsigned char **, unsigned *),
    *MSILReadI1(tagCILMETASCOPE *, unsigned char **, unsigned *),
    *MSILReadI4(tagCILMETASCOPE *, unsigned char **, unsigned *),
    *MSILReadI8(tagCILMETASCOPE *, unsigned char **, unsigned *),
    *MSILReadLocNum(tagCILMETASCOPE *, unsigned char **, unsigned *),
    *MSILReadLocNum_S(tagCILMETASCOPE *, unsigned char **, unsigned *),
    *MSILReadR4(tagCILMETASCOPE *, unsigned char **, unsigned *),
    *MSILReadR8(tagCILMETASCOPE *, unsigned char **, unsigned *),
    *MSILReadRVA(tagCILMETASCOPE *, unsigned char **, unsigned *),
    *MSILReadSwitch(tagCILMETASCOPE *, unsigned char **, unsigned *),
    *MSILReadToken(tagCILMETASCOPE *, unsigned char **, unsigned *),
    *MSILReadU1(tagCILMETASCOPE *, unsigned char **, unsigned *),
    *MSILReadU2(tagCILMETASCOPE *, unsigned char **, unsigned *),
    *MSILReadU4(tagCILMETASCOPE *, unsigned char **, unsigned *);

struct RefOpcodeEntry {
    int opcode;
    tagENCODEW ref;                 // always two bytes: the code, and 1 if it comes after 0xfe
    tagENCODEW std;                 // as the standard (ECMA-335) has it; size 0: only the compiler knows it
};
struct tagSHOPENTRY {
    unsigned opcode;
    int value;
};
struct tagSHOPMAP {
    unsigned opcode;
    unsigned mapped;                // the opcode with an operand of one byte
    const tagSHOPENTRY *entries;    // and those that have the value in the opcode
};

extern const OperandReader g_100211c8[WVM_OPCODE_COUNT];
extern const unsigned g_100217e0[225], g_10021758[33];
extern const RefOpcodeEntry g_10004410[294];
extern const tagSHOPENTRY g_10005200[], g_10005258[], g_10005280[], g_100052a8[];
extern const tagSHOPMAP WvmShortOpcodeMap[];

// @ 0x10020c00 data
const char *const WvmInstrEncodeName[WVM_OPCODE_COUNT] = {
    "_firstwvm", "endmac", "codelabel", "prefix1", "prefix2", "prefix3", "prefix4", "prefix5", "prefix6",
    "prefix7", "prefix8", "prefixref", "break", "ldloc", "ldloc.s", "ldloc.0", "ldloc.1", "ldloc.2", "ldloc.3",
    "stloc", "stloc.s", "stloc.0", "stloc.1", "stloc.2", "stloc.3", "localloc", "ldarg", "ldarg.s", "ldarg.0",
    "ldarg.1", "ldarg.2", "ldarg.3", "starg", "starg.s", "ldind.i1", "ldind.i2", "ldind.i4", "ldind.i8", "ldind.i",
    "ldind.r4", "ldind.r8", "ldind.u1", "ldind.u2", "ldind.u4", "ldind.ref", "stind.i1", "stind.i2", "stind.i4",
    "stind.i8", "stind.i", "stind.ref", "stind.r4", "stind.r8", "ldftn", "ldvirtftn", "ldc.i4", "ldc.i8", "ldc.r4",
    "ldc.r8", "ldc.i4.s", "ldc.i.-1", "ldc.i.0", "ldc.i.1", "ldc.i.2", "ldc.i.3", "ldc.i.4", "ldc.i.5", "ldc.i.6",
    "ldc.i.7", "ldc.i.8", "ldstr", "ldptr", "ldnull", "nextarg.i4", "nextarg.i8", "nextarg.r4", "nextarg.r8",
    "nextarg.i", "nextarg", "fetcharg", "cpblk", "initblk", "initblkv", "add", "add.ovf", "add.ovf.un", "sub",
    "sub.ovf", "sub.ovf.un", "mul", "mul.ovf", "mul.ovf.un", "div", "div.un", "rem", "rem.un", "call", "calli",
    "callvirt", "tailcall", "jmp", "jmpi", "ret", "ceq", "cgt", "cgt.un", "clt", "clt.un", "br", "brfalse",
    "brtrue", "beq", "bge", "bgt", "ble", "blt", "bge.un", "bgt.un", "ble.un", "blt.un", "bne.un", "beq.s",
    "bge.s", "bgt.s", "ble.s", "blt.s", "bne.s", "bge.un.s", "bgt.un.s", "ble.un.s", "blt.un.s", "bne.un.s",
    "br.s", "brfalse.s", "brtrue.s", "conv.i", "conv.u", "conv.i1", "conv.i2", "conv.i4", "conv.i8", "conv.r4",
    "conv.r8", "conv.u1", "conv.u2", "conv.u4", "conv.u8", "ckfinite", "conv.ovf.i", "conv.ovf.i1", "conv.ovf.i2",
    "conv.ovf.i4", "conv.ovf.i8", "conv.ovf.u", "conv.ovf.u1", "conv.ovf.u2", "conv.ovf.u4", "conv.ovf.u8",
    "conv.ovf.i1.un", "conv.ovf.i2.un", "conv.ovf.i4.un", "conv.ovf.i8.un", "conv.ovf.u1.un", "conv.ovf.u2.un",
    "conv.ovf.u4.un", "conv.ovf.u8.un", "conv.ovf.i.un", "conv.ovf.u.un", "conv.r.un", "or", "and", "xor", "not",
    "neg", "neg.ovf.i4", "neg.ovf.i8", "shl", "shr", "shr.un", "switch", "_case", "dup", "pop", "castClass",
    "isInst", "ldlen", "throw.u2", "rethrow", "ldelem.i1", "ldelem.i2", "ldelem.i4", "ldelem.i8", "ldelem.ref",
    "ldelem.r4", "ldelem.r8", "ldelem.u1", "ldelem.u2", "ldelem.u4", "ldelem.i", "ldelema", "ldelem", "stelem.i1",
    "stelem.i2", "stelem.i4", "stelem.i8", "stelem.ref", "stelem.r4", "stelem.r8", "stelem.i", "stelem", "newarr",
    "newobj", "newstring", "ldtoken", "ldfld", "stfld", "ldsfld", "stsfld", "ldflda", "ldsflda", "ldloca", "ldobj",
    "cpobj", "stobj", "initobj", "ldloca.s", "ldarga", "arglist", "ldarga.s", "box", "unbox", "unbox.any",
    "mkrefany", "refanyval", "refanytype", "sizeof", "bfext.i4", "bfext.u4", "bfins.i4", "volatile", "unaligned",
    "endfilter", "endfinally", "leave", "leave.s", "ann.def", "ann.ref", "ann.ref.s", "ann.phi", "_phi_input",
    "ann.live", "ann.dead", "ann.lab", "ann.catch", "ann.call", "ann.hoisted", "ann.hoisted_call", "ann.data",
    "ann.data.s", "ann.data.header", "ann.data.entry", "nop", "imp.push", "imp.pop", "illegal", "unused", "unused",
    "unused", "unused", "unused", "unused", "unused", "unused", "unused", "unused", "unused", "unused", "unused",
    "unused", "unused", "unused", "unused", "unused", "unused", "unused", "unused", "unused", "unused", "unused",
    "unused", "unused", "unused", "unused", "unused", "unused", "unused", "unused", "unused", "unused", "unused",
    "unused", "unused", "unused", "unused", "unused", "unused", "unused", "unused", "unused", "unused", "unused",
    "unused", "unused", "unused", "unused", "unused", "unused", "readonly", "unused", "unused", "unused", "unused",
    "unused", "unused", "unused", "unused", "unused", "unused", "unused", "unused", "unused", "unused", "unused",
    "constrained", "unused", "unused", "unused", "unused", "unused", "unused", "unused", "unused", "unused",
    "unused", "unused", "unused", "unused", "unused", "unused", "unused", "unused", "unused", "unused", "unused",
    "_lastwvm",
};

// @ 0x10005568 data
const tagIFORMW WvmInstrForm[WVM_OPCODE_COUNT] = {
    FORM_UNUSED,       // _firstwvm
    FORM_NONE,         // endmac
    FORM_NONE,         // codelabel
    FORM_NONE,         // prefix1
    FORM_NONE,         // prefix2
    FORM_NONE,         // prefix3
    FORM_NONE,         // prefix4
    FORM_NONE,         // prefix5
    FORM_NONE,         // prefix6
    FORM_NONE,         // prefix7
    FORM_NONE,         // prefix8
    FORM_NONE,         // prefixref
    FORM_NONE,         // break
    FORM_ARG2,         // ldloc
    FORM_VAR1,         // ldloc.s
    FORM_NONE,         // ldloc.0
    FORM_NONE,         // ldloc.1
    FORM_NONE,         // ldloc.2
    FORM_NONE,         // ldloc.3
    FORM_ARG2,         // stloc
    FORM_VAR1,         // stloc.s
    FORM_NONE,         // stloc.0
    FORM_NONE,         // stloc.1
    FORM_NONE,         // stloc.2
    FORM_NONE,         // stloc.3
    FORM_NONE,         // localloc
    FORM_VAR2,         // ldarg
    FORM_ARG1,         // ldarg.s
    FORM_NONE,         // ldarg.0
    FORM_NONE,         // ldarg.1
    FORM_NONE,         // ldarg.2
    FORM_NONE,         // ldarg.3
    FORM_VAR2,         // starg
    FORM_ARG1,         // starg.s
    FORM_NONE,         // ldind.i1
    FORM_NONE,         // ldind.i2
    FORM_NONE,         // ldind.i4
    FORM_NONE,         // ldind.i8
    FORM_NONE,         // ldind.i
    FORM_NONE,         // ldind.r4
    FORM_NONE,         // ldind.r8
    FORM_NONE,         // ldind.u1
    FORM_NONE,         // ldind.u2
    FORM_NONE,         // ldind.u4
    FORM_NONE,         // ldind.ref
    FORM_NONE,         // stind.i1
    FORM_NONE,         // stind.i2
    FORM_NONE,         // stind.i4
    FORM_NONE,         // stind.i8
    FORM_NONE,         // stind.i
    FORM_NONE,         // stind.ref
    FORM_NONE,         // stind.r4
    FORM_NONE,         // stind.r8
    FORM_CALL,         // ldftn
    FORM_CALL,         // ldvirtftn
    FORM_I4,           // ldc.i4
    FORM_I8,           // ldc.i8
    FORM_R4,           // ldc.r4
    FORM_R8,           // ldc.r8
    FORM_I1,           // ldc.i4.s
    FORM_NONE,         // ldc.i.-1
    FORM_NONE,         // ldc.i.0
    FORM_NONE,         // ldc.i.1
    FORM_NONE,         // ldc.i.2
    FORM_NONE,         // ldc.i.3
    FORM_NONE,         // ldc.i.4
    FORM_NONE,         // ldc.i.5
    FORM_NONE,         // ldc.i.6
    FORM_NONE,         // ldc.i.7
    FORM_NONE,         // ldc.i.8
    FORM_I4,           // ldstr
    FORM_I4,           // ldptr
    FORM_NONE,         // ldnull
    FORM_NONE,         // nextarg.i4
    FORM_NONE,         // nextarg.i8
    FORM_NONE,         // nextarg.r4
    FORM_NONE,         // nextarg.r8
    FORM_NONE,         // nextarg.i
    FORM_I4,           // nextarg
    FORM_NONE,         // fetcharg
    FORM_NONE,         // cpblk
    FORM_NONE,         // initblk
    FORM_NONE,         // initblkv
    FORM_NONE,         // add
    FORM_NONE,         // add.ovf
    FORM_NONE,         // add.ovf.un
    FORM_NONE,         // sub
    FORM_NONE,         // sub.ovf
    FORM_NONE,         // sub.ovf.un
    FORM_NONE,         // mul
    FORM_NONE,         // mul.ovf
    FORM_NONE,         // mul.ovf.un
    FORM_NONE,         // div
    FORM_NONE,         // div.un
    FORM_NONE,         // rem
    FORM_NONE,         // rem.un
    FORM_CALL,         // call
    FORM_CALLI,        // calli
    FORM_CALLI,        // callvirt
    FORM_NONE,         // tailcall
    FORM_CALL,         // jmp
    FORM_NONE,         // jmpi
    FORM_NONE,         // ret
    FORM_NONE,         // ceq
    FORM_NONE,         // cgt
    FORM_NONE,         // cgt.un
    FORM_NONE,         // clt
    FORM_NONE,         // clt.un
    FORM_BRANCH4,      // br
    FORM_BRANCH4,      // brfalse
    FORM_BRANCH4,      // brtrue
    FORM_BRANCH4,      // beq
    FORM_BRANCH4,      // bge
    FORM_BRANCH4,      // bgt
    FORM_BRANCH4,      // ble
    FORM_BRANCH4,      // blt
    FORM_BRANCH4,      // bge.un
    FORM_BRANCH4,      // bgt.un
    FORM_BRANCH4,      // ble.un
    FORM_BRANCH4,      // blt.un
    FORM_BRANCH4,      // bne.un
    FORM_BRANCH1,      // beq.s
    FORM_BRANCH1,      // bge.s
    FORM_BRANCH1,      // bgt.s
    FORM_BRANCH1,      // ble.s
    FORM_BRANCH1,      // blt.s
    FORM_BRANCH1,      // bne.s
    FORM_BRANCH1,      // bge.un.s
    FORM_BRANCH1,      // bgt.un.s
    FORM_BRANCH1,      // ble.un.s
    FORM_BRANCH1,      // blt.un.s
    FORM_BRANCH1,      // bne.un.s
    FORM_BRANCH1,      // br.s
    FORM_BRANCH1,      // brfalse.s
    FORM_BRANCH1,      // brtrue.s
    FORM_NONE,         // conv.i
    FORM_NONE,         // conv.u
    FORM_NONE,         // conv.i1
    FORM_NONE,         // conv.i2
    FORM_NONE,         // conv.i4
    FORM_NONE,         // conv.i8
    FORM_NONE,         // conv.r4
    FORM_NONE,         // conv.r8
    FORM_NONE,         // conv.u1
    FORM_NONE,         // conv.u2
    FORM_NONE,         // conv.u4
    FORM_NONE,         // conv.u8
    FORM_NONE,         // ckfinite
    FORM_NONE,         // conv.ovf.i
    FORM_NONE,         // conv.ovf.i1
    FORM_NONE,         // conv.ovf.i2
    FORM_NONE,         // conv.ovf.i4
    FORM_NONE,         // conv.ovf.i8
    FORM_NONE,         // conv.ovf.u
    FORM_NONE,         // conv.ovf.u1
    FORM_NONE,         // conv.ovf.u2
    FORM_NONE,         // conv.ovf.u4
    FORM_NONE,         // conv.ovf.u8
    FORM_NONE,         // conv.ovf.i1.un
    FORM_NONE,         // conv.ovf.i2.un
    FORM_NONE,         // conv.ovf.i4.un
    FORM_NONE,         // conv.ovf.i8.un
    FORM_NONE,         // conv.ovf.u1.un
    FORM_NONE,         // conv.ovf.u2.un
    FORM_NONE,         // conv.ovf.u4.un
    FORM_NONE,         // conv.ovf.u8.un
    FORM_NONE,         // conv.ovf.i.un
    FORM_NONE,         // conv.ovf.u.un
    FORM_NONE,         // conv.r.un
    FORM_NONE,         // or
    FORM_NONE,         // and
    FORM_NONE,         // xor
    FORM_NONE,         // not
    FORM_NONE,         // neg
    FORM_NONE,         // neg.ovf.i4
    FORM_NONE,         // neg.ovf.i8
    FORM_NONE,         // shl
    FORM_NONE,         // shr
    FORM_NONE,         // shr.un
    FORM_ADDRESS,      // switch
    FORM_SWITCH_ENTRY, // _case
    FORM_NONE,         // dup
    FORM_NONE,         // pop
    FORM_TOKEN,        // castClass
    FORM_TOKEN,        // isInst
    FORM_NONE,         // ldlen
    FORM_NONE,         // throw.u2
    FORM_NONE,         // rethrow
    FORM_NONE,         // ldelem.i1
    FORM_NONE,         // ldelem.i2
    FORM_NONE,         // ldelem.i4
    FORM_NONE,         // ldelem.i8
    FORM_NONE,         // ldelem.ref
    FORM_NONE,         // ldelem.r4
    FORM_NONE,         // ldelem.r8
    FORM_NONE,         // ldelem.u1
    FORM_NONE,         // ldelem.u2
    FORM_NONE,         // ldelem.u4
    FORM_NONE,         // ldelem.i
    FORM_TOKEN,        // ldelema
    FORM_TOKEN,        // ldelem
    FORM_NONE,         // stelem.i1
    FORM_NONE,         // stelem.i2
    FORM_NONE,         // stelem.i4
    FORM_NONE,         // stelem.i8
    FORM_NONE,         // stelem.ref
    FORM_NONE,         // stelem.r4
    FORM_NONE,         // stelem.r8
    FORM_NONE,         // stelem.i
    FORM_TOKEN,        // stelem
    FORM_TOKEN,        // newarr
    FORM_CALLVIRT,     // newobj
    FORM_CALLVIRT,     // newstring
    FORM_TOKEN,        // ldtoken
    FORM_TOKEN,        // ldfld
    FORM_TOKEN,        // stfld
    FORM_TOKEN,        // ldsfld
    FORM_TOKEN,        // stsfld
    FORM_TOKEN,        // ldflda
    FORM_TOKEN,        // ldsflda
    FORM_ARG2,         // ldloca
    FORM_TOKEN,        // ldobj
    FORM_TOKEN,        // cpobj
    FORM_TOKEN,        // stobj
    FORM_TOKEN,        // initobj
    FORM_VAR1,         // ldloca.s
    FORM_VAR2,         // ldarga
    FORM_NONE,         // arglist
    FORM_ARG1,         // ldarga.s
    FORM_TOKEN,        // box
    FORM_TOKEN,        // unbox
    FORM_TOKEN,        // unbox.any
    FORM_TOKEN,        // mkrefany
    FORM_TOKEN,        // refanyval
    FORM_NONE,         // refanytype
    FORM_TOKEN,        // sizeof
    FORM_NONE,         // bfext.i4
    FORM_NONE,         // bfext.u4
    FORM_NONE,         // bfins.i4
    FORM_NONE,         // volatile
    FORM_I1,           // unaligned
    FORM_NONE,         // endfilter
    FORM_NONE,         // endfinally
    FORM_BRANCH4,      // leave
    FORM_BRANCH1,      // leave.s
    FORM_NONE,         // ann.def
    FORM_I2,           // ann.ref
    FORM_I1,           // ann.ref.s
    FORM_21,           // ann.phi
    FORM_22,           // _phi_input
    FORM_ARG2,         // ann.live
    FORM_ARG2,         // ann.dead
    FORM_NONE,         // ann.lab
    FORM_NONE,         // ann.catch
    FORM_26,           // ann.call
    FORM_NONE,         // ann.hoisted
    FORM_26,           // ann.hoisted_call
    FORM_23,           // ann.data
    FORM_23,           // ann.data.s
    FORM_24,           // ann.data.header
    FORM_25,           // ann.data.entry
    FORM_NONE,         // nop
    FORM_NONE,         // imp.push
    FORM_NONE,         // imp.pop
    FORM_NONE,         // illegal
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_NONE,         // readonly
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_TOKEN,        // constrained
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // unused
    FORM_UNUSED,       // _lastwvm
};

// Bit 0: there is a shorter opcode for some values of the operand (WvmOptimizeOpcodes). Bit 1: an annotation that refers to a variable. Bit 2: a prefix.
// @ 0x100053d8 data
const unsigned char WvmInstrDope[WVM_OPCODE_COUNT] = {
    0, // _firstwvm
    0, // endmac
    0, // codelabel
    0, // prefix1
    0, // prefix2
    0, // prefix3
    0, // prefix4
    0, // prefix5
    0, // prefix6
    0, // prefix7
    0, // prefix8
    0, // prefixref
    0, // break
    1, // ldloc
    0, // ldloc.s
    0, // ldloc.0
    0, // ldloc.1
    0, // ldloc.2
    0, // ldloc.3
    1, // stloc
    0, // stloc.s
    0, // stloc.0
    0, // stloc.1
    0, // stloc.2
    0, // stloc.3
    0, // localloc
    1, // ldarg
    0, // ldarg.s
    0, // ldarg.0
    0, // ldarg.1
    0, // ldarg.2
    0, // ldarg.3
    1, // starg
    0, // starg.s
    0, // ldind.i1
    0, // ldind.i2
    0, // ldind.i4
    0, // ldind.i8
    0, // ldind.i
    0, // ldind.r4
    0, // ldind.r8
    0, // ldind.u1
    0, // ldind.u2
    0, // ldind.u4
    0, // ldind.ref
    0, // stind.i1
    0, // stind.i2
    0, // stind.i4
    0, // stind.i8
    0, // stind.i
    0, // stind.ref
    0, // stind.r4
    0, // stind.r8
    0, // ldftn
    0, // ldvirtftn
    1, // ldc.i4
    0, // ldc.i8
    0, // ldc.r4
    0, // ldc.r8
    0, // ldc.i4.s
    0, // ldc.i.-1
    0, // ldc.i.0
    0, // ldc.i.1
    0, // ldc.i.2
    0, // ldc.i.3
    0, // ldc.i.4
    0, // ldc.i.5
    0, // ldc.i.6
    0, // ldc.i.7
    0, // ldc.i.8
    0, // ldstr
    0, // ldptr
    0, // ldnull
    0, // nextarg.i4
    0, // nextarg.i8
    0, // nextarg.r4
    0, // nextarg.r8
    0, // nextarg.i
    0, // nextarg
    0, // fetcharg
    0, // cpblk
    0, // initblk
    0, // initblkv
    0, // add
    0, // add.ovf
    0, // add.ovf.un
    0, // sub
    0, // sub.ovf
    0, // sub.ovf.un
    0, // mul
    0, // mul.ovf
    0, // mul.ovf.un
    0, // div
    0, // div.un
    0, // rem
    0, // rem.un
    0, // call
    0, // calli
    0, // callvirt
    0, // tailcall
    0, // jmp
    0, // jmpi
    0, // ret
    0, // ceq
    0, // cgt
    0, // cgt.un
    0, // clt
    0, // clt.un
    1, // br
    1, // brfalse
    1, // brtrue
    1, // beq
    1, // bge
    1, // bgt
    1, // ble
    1, // blt
    1, // bge.un
    1, // bgt.un
    1, // ble.un
    1, // blt.un
    1, // bne.un
    0, // beq.s
    0, // bge.s
    0, // bgt.s
    0, // ble.s
    0, // blt.s
    0, // bne.s
    0, // bge.un.s
    0, // bgt.un.s
    0, // ble.un.s
    0, // blt.un.s
    0, // bne.un.s
    0, // br.s
    0, // brfalse.s
    0, // brtrue.s
    0, // conv.i
    0, // conv.u
    0, // conv.i1
    0, // conv.i2
    0, // conv.i4
    0, // conv.i8
    0, // conv.r4
    0, // conv.r8
    0, // conv.u1
    0, // conv.u2
    0, // conv.u4
    0, // conv.u8
    0, // ckfinite
    0, // conv.ovf.i
    0, // conv.ovf.i1
    0, // conv.ovf.i2
    0, // conv.ovf.i4
    0, // conv.ovf.i8
    0, // conv.ovf.u
    0, // conv.ovf.u1
    0, // conv.ovf.u2
    0, // conv.ovf.u4
    0, // conv.ovf.u8
    0, // conv.ovf.i1.un
    0, // conv.ovf.i2.un
    0, // conv.ovf.i4.un
    0, // conv.ovf.i8.un
    0, // conv.ovf.u1.un
    0, // conv.ovf.u2.un
    0, // conv.ovf.u4.un
    0, // conv.ovf.u8.un
    0, // conv.ovf.i.un
    0, // conv.ovf.u.un
    0, // conv.r.un
    0, // or
    0, // and
    0, // xor
    0, // not
    0, // neg
    0, // neg.ovf.i4
    0, // neg.ovf.i8
    0, // shl
    0, // shr
    0, // shr.un
    0, // switch
    0, // _case
    0, // dup
    0, // pop
    0, // castClass
    0, // isInst
    0, // ldlen
    0, // throw.u2
    0, // rethrow
    0, // ldelem.i1
    0, // ldelem.i2
    0, // ldelem.i4
    0, // ldelem.i8
    0, // ldelem.ref
    0, // ldelem.r4
    0, // ldelem.r8
    0, // ldelem.u1
    0, // ldelem.u2
    0, // ldelem.u4
    0, // ldelem.i
    0, // ldelema
    0, // ldelem
    0, // stelem.i1
    0, // stelem.i2
    0, // stelem.i4
    0, // stelem.i8
    0, // stelem.ref
    0, // stelem.r4
    0, // stelem.r8
    0, // stelem.i
    0, // stelem
    0, // newarr
    0, // newobj
    0, // newstring
    0, // ldtoken
    0, // ldfld
    0, // stfld
    0, // ldsfld
    0, // stsfld
    0, // ldflda
    0, // ldsflda
    1, // ldloca
    0, // ldobj
    0, // cpobj
    0, // stobj
    0, // initobj
    0, // ldloca.s
    1, // ldarga
    0, // arglist
    0, // ldarga.s
    0, // box
    0, // unbox
    0, // unbox.any
    0, // mkrefany
    0, // refanyval
    0, // refanytype
    0, // sizeof
    0, // bfext.i4
    0, // bfext.u4
    0, // bfins.i4
    4, // volatile
    4, // unaligned
    0, // endfilter
    0, // endfinally
    1, // leave
    0, // leave.s
    2, // ann.def
    3, // ann.ref
    2, // ann.ref.s
    2, // ann.phi
    2, // _phi_input
    0, // ann.live
    0, // ann.dead
    0, // ann.lab
    0, // ann.catch
    0, // ann.call
    0, // ann.hoisted
    0, // ann.hoisted_call
    0, // ann.data
    0, // ann.data.s
    0, // ann.data.header
    0, // ann.data.entry
    0, // nop
    0, // imp.push
    0, // imp.pop
    0, // illegal
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // readonly
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // constrained
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // unused
    0, // _lastwvm
};

// What an instruction takes from the evaluation stack, and what it leaves there. -1: that depends, or it is no instruction.
// @ 0x10005c90 data
const signed char WvmInstrStackOperandsConsumed[WVM_OPCODE_COUNT] = {
    -1, // _firstwvm
    -1, // endmac
    -1, // codelabel
    -1, // prefix1
    -1, // prefix2
    -1, // prefix3
    -1, // prefix4
    -1, // prefix5
    -1, // prefix6
    -1, // prefix7
    -1, // prefix8
    -1, // prefixref
    0,  // break
    0,  // ldloc
    0,  // ldloc.s
    0,  // ldloc.0
    0,  // ldloc.1
    0,  // ldloc.2
    0,  // ldloc.3
    1,  // stloc
    1,  // stloc.s
    1,  // stloc.0
    1,  // stloc.1
    1,  // stloc.2
    1,  // stloc.3
    1,  // localloc
    0,  // ldarg
    0,  // ldarg.s
    0,  // ldarg.0
    0,  // ldarg.1
    0,  // ldarg.2
    0,  // ldarg.3
    1,  // starg
    1,  // starg.s
    1,  // ldind.i1
    1,  // ldind.i2
    1,  // ldind.i4
    1,  // ldind.i8
    1,  // ldind.i
    1,  // ldind.r4
    1,  // ldind.r8
    1,  // ldind.u1
    1,  // ldind.u2
    1,  // ldind.u4
    1,  // ldind.ref
    2,  // stind.i1
    2,  // stind.i2
    2,  // stind.i4
    2,  // stind.i8
    2,  // stind.i
    2,  // stind.ref
    2,  // stind.r4
    2,  // stind.r8
    0,  // ldftn
    1,  // ldvirtftn
    0,  // ldc.i4
    0,  // ldc.i8
    0,  // ldc.r4
    0,  // ldc.r8
    0,  // ldc.i4.s
    0,  // ldc.i.-1
    0,  // ldc.i.0
    0,  // ldc.i.1
    0,  // ldc.i.2
    0,  // ldc.i.3
    0,  // ldc.i.4
    0,  // ldc.i.5
    0,  // ldc.i.6
    0,  // ldc.i.7
    0,  // ldc.i.8
    0,  // ldstr
    0,  // ldptr
    0,  // ldnull
    1,  // nextarg.i4
    1,  // nextarg.i8
    1,  // nextarg.r4
    1,  // nextarg.r8
    1,  // nextarg.i
    1,  // nextarg
    1,  // fetcharg
    3,  // cpblk
    3,  // initblk
    -1, // initblkv
    2,  // add
    2,  // add.ovf
    2,  // add.ovf.un
    2,  // sub
    2,  // sub.ovf
    2,  // sub.ovf.un
    2,  // mul
    2,  // mul.ovf
    2,  // mul.ovf.un
    2,  // div
    2,  // div.un
    2,  // rem
    2,  // rem.un
    -1, // call
    -1, // calli
    -1, // callvirt
    0,  // tailcall
    0,  // jmp
    1,  // jmpi
    0,  // ret
    2,  // ceq
    2,  // cgt
    2,  // cgt.un
    2,  // clt
    2,  // clt.un
    0,  // br
    1,  // brfalse
    1,  // brtrue
    2,  // beq
    2,  // bge
    2,  // bgt
    2,  // ble
    2,  // blt
    2,  // bge.un
    2,  // bgt.un
    2,  // ble.un
    2,  // blt.un
    2,  // bne.un
    2,  // beq.s
    2,  // bge.s
    2,  // bgt.s
    2,  // ble.s
    2,  // blt.s
    2,  // bne.s
    2,  // bge.un.s
    2,  // bgt.un.s
    2,  // ble.un.s
    2,  // blt.un.s
    2,  // bne.un.s
    0,  // br.s
    1,  // brfalse.s
    1,  // brtrue.s
    1,  // conv.i
    1,  // conv.u
    1,  // conv.i1
    1,  // conv.i2
    1,  // conv.i4
    1,  // conv.i8
    1,  // conv.r4
    1,  // conv.r8
    1,  // conv.u1
    1,  // conv.u2
    1,  // conv.u4
    1,  // conv.u8
    1,  // ckfinite
    1,  // conv.ovf.i
    1,  // conv.ovf.i1
    1,  // conv.ovf.i2
    1,  // conv.ovf.i4
    1,  // conv.ovf.i8
    1,  // conv.ovf.u
    1,  // conv.ovf.u1
    1,  // conv.ovf.u2
    1,  // conv.ovf.u4
    1,  // conv.ovf.u8
    1,  // conv.ovf.i1.un
    1,  // conv.ovf.i2.un
    1,  // conv.ovf.i4.un
    1,  // conv.ovf.i8.un
    1,  // conv.ovf.u1.un
    1,  // conv.ovf.u2.un
    1,  // conv.ovf.u4.un
    1,  // conv.ovf.u8.un
    1,  // conv.ovf.i.un
    1,  // conv.ovf.u.un
    1,  // conv.r.un
    2,  // or
    2,  // and
    2,  // xor
    1,  // not
    1,  // neg
    1,  // neg.ovf.i4
    1,  // neg.ovf.i8
    2,  // shl
    2,  // shr
    2,  // shr.un
    1,  // switch
    0,  // _case
    1,  // dup
    1,  // pop
    1,  // castClass
    1,  // isInst
    1,  // ldlen
    1,  // throw.u2
    0,  // rethrow
    2,  // ldelem.i1
    2,  // ldelem.i2
    2,  // ldelem.i4
    2,  // ldelem.i8
    2,  // ldelem.ref
    2,  // ldelem.r4
    2,  // ldelem.r8
    2,  // ldelem.u1
    2,  // ldelem.u2
    2,  // ldelem.u4
    2,  // ldelem.i
    2,  // ldelema
    2,  // ldelem
    3,  // stelem.i1
    3,  // stelem.i2
    3,  // stelem.i4
    3,  // stelem.i8
    3,  // stelem.ref
    3,  // stelem.r4
    3,  // stelem.r8
    3,  // stelem.i
    3,  // stelem
    1,  // newarr
    -1, // newobj
    -1, // newstring
    0,  // ldtoken
    1,  // ldfld
    2,  // stfld
    0,  // ldsfld
    1,  // stsfld
    1,  // ldflda
    0,  // ldsflda
    0,  // ldloca
    1,  // ldobj
    2,  // cpobj
    2,  // stobj
    -1, // initobj
    0,  // ldloca.s
    0,  // ldarga
    0,  // arglist
    0,  // ldarga.s
    1,  // box
    1,  // unbox
    1,  // unbox.any
    1,  // mkrefany
    1,  // refanyval
    1,  // refanytype
    0,  // sizeof
    -1, // bfext.i4
    -1, // bfext.u4
    -1, // bfins.i4
    0,  // volatile
    0,  // unaligned
    1,  // endfilter
    0,  // endfinally
    0,  // leave
    0,  // leave.s
    0,  // ann.def
    0,  // ann.ref
    0,  // ann.ref.s
    0,  // ann.phi
    0,  // _phi_input
    0,  // ann.live
    0,  // ann.dead
    0,  // ann.lab
    0,  // ann.catch
    0,  // ann.call
    0,  // ann.hoisted
    0,  // ann.hoisted_call
    0,  // ann.data
    0,  // ann.data.s
    0,  // ann.data.header
    0,  // ann.data.entry
    0,  // nop
    0,  // imp.push
    1,  // imp.pop
    -1, // illegal
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    0,  // readonly
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    0,  // constrained
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // _lastwvm
};

// @ 0x10005b00 data
const signed char WvmInstrStackOperandsProduced[WVM_OPCODE_COUNT] = {
    -1, // _firstwvm
    -1, // endmac
    -1, // codelabel
    -1, // prefix1
    -1, // prefix2
    -1, // prefix3
    -1, // prefix4
    -1, // prefix5
    -1, // prefix6
    -1, // prefix7
    -1, // prefix8
    -1, // prefixref
    0,  // break
    1,  // ldloc
    1,  // ldloc.s
    1,  // ldloc.0
    1,  // ldloc.1
    1,  // ldloc.2
    1,  // ldloc.3
    0,  // stloc
    0,  // stloc.s
    0,  // stloc.0
    0,  // stloc.1
    0,  // stloc.2
    0,  // stloc.3
    1,  // localloc
    1,  // ldarg
    1,  // ldarg.s
    1,  // ldarg.0
    1,  // ldarg.1
    1,  // ldarg.2
    1,  // ldarg.3
    0,  // starg
    0,  // starg.s
    1,  // ldind.i1
    1,  // ldind.i2
    1,  // ldind.i4
    1,  // ldind.i8
    1,  // ldind.i
    1,  // ldind.r4
    1,  // ldind.r8
    1,  // ldind.u1
    1,  // ldind.u2
    1,  // ldind.u4
    1,  // ldind.ref
    0,  // stind.i1
    0,  // stind.i2
    0,  // stind.i4
    0,  // stind.i8
    0,  // stind.i
    0,  // stind.ref
    0,  // stind.r4
    0,  // stind.r8
    1,  // ldftn
    1,  // ldvirtftn
    1,  // ldc.i4
    1,  // ldc.i8
    1,  // ldc.r4
    1,  // ldc.r8
    1,  // ldc.i4.s
    1,  // ldc.i.-1
    1,  // ldc.i.0
    1,  // ldc.i.1
    1,  // ldc.i.2
    1,  // ldc.i.3
    1,  // ldc.i.4
    1,  // ldc.i.5
    1,  // ldc.i.6
    1,  // ldc.i.7
    1,  // ldc.i.8
    1,  // ldstr
    1,  // ldptr
    1,  // ldnull
    1,  // nextarg.i4
    1,  // nextarg.i8
    1,  // nextarg.r4
    1,  // nextarg.r8
    1,  // nextarg.i
    1,  // nextarg
    1,  // fetcharg
    0,  // cpblk
    0,  // initblk
    -1, // initblkv
    1,  // add
    1,  // add.ovf
    1,  // add.ovf.un
    1,  // sub
    1,  // sub.ovf
    1,  // sub.ovf.un
    1,  // mul
    1,  // mul.ovf
    1,  // mul.ovf.un
    1,  // div
    1,  // div.un
    1,  // rem
    1,  // rem.un
    -1, // call
    -1, // calli
    -1, // callvirt
    0,  // tailcall
    0,  // jmp
    0,  // jmpi
    0,  // ret
    1,  // ceq
    1,  // cgt
    1,  // cgt.un
    1,  // clt
    1,  // clt.un
    0,  // br
    0,  // brfalse
    0,  // brtrue
    0,  // beq
    0,  // bge
    0,  // bgt
    0,  // ble
    0,  // blt
    0,  // bge.un
    0,  // bgt.un
    0,  // ble.un
    0,  // blt.un
    0,  // bne.un
    0,  // beq.s
    0,  // bge.s
    0,  // bgt.s
    0,  // ble.s
    0,  // blt.s
    0,  // bne.s
    0,  // bge.un.s
    0,  // bgt.un.s
    0,  // ble.un.s
    0,  // blt.un.s
    0,  // bne.un.s
    0,  // br.s
    0,  // brfalse.s
    0,  // brtrue.s
    1,  // conv.i
    1,  // conv.u
    1,  // conv.i1
    1,  // conv.i2
    1,  // conv.i4
    1,  // conv.i8
    1,  // conv.r4
    1,  // conv.r8
    1,  // conv.u1
    1,  // conv.u2
    1,  // conv.u4
    1,  // conv.u8
    1,  // ckfinite
    1,  // conv.ovf.i
    1,  // conv.ovf.i1
    1,  // conv.ovf.i2
    1,  // conv.ovf.i4
    1,  // conv.ovf.i8
    1,  // conv.ovf.u
    1,  // conv.ovf.u1
    1,  // conv.ovf.u2
    1,  // conv.ovf.u4
    1,  // conv.ovf.u8
    1,  // conv.ovf.i1.un
    1,  // conv.ovf.i2.un
    1,  // conv.ovf.i4.un
    1,  // conv.ovf.i8.un
    1,  // conv.ovf.u1.un
    1,  // conv.ovf.u2.un
    1,  // conv.ovf.u4.un
    1,  // conv.ovf.u8.un
    1,  // conv.ovf.i.un
    1,  // conv.ovf.u.un
    1,  // conv.r.un
    1,  // or
    1,  // and
    1,  // xor
    1,  // not
    1,  // neg
    1,  // neg.ovf.i4
    1,  // neg.ovf.i8
    1,  // shl
    1,  // shr
    1,  // shr.un
    0,  // switch
    0,  // _case
    2,  // dup
    0,  // pop
    1,  // castClass
    1,  // isInst
    1,  // ldlen
    0,  // throw.u2
    0,  // rethrow
    1,  // ldelem.i1
    1,  // ldelem.i2
    1,  // ldelem.i4
    1,  // ldelem.i8
    1,  // ldelem.ref
    1,  // ldelem.r4
    1,  // ldelem.r8
    1,  // ldelem.u1
    1,  // ldelem.u2
    1,  // ldelem.u4
    1,  // ldelem.i
    1,  // ldelema
    1,  // ldelem
    0,  // stelem.i1
    0,  // stelem.i2
    0,  // stelem.i4
    0,  // stelem.i8
    0,  // stelem.ref
    0,  // stelem.r4
    0,  // stelem.r8
    0,  // stelem.i
    0,  // stelem
    1,  // newarr
    1,  // newobj
    -1, // newstring
    1,  // ldtoken
    1,  // ldfld
    0,  // stfld
    1,  // ldsfld
    0,  // stsfld
    1,  // ldflda
    1,  // ldsflda
    1,  // ldloca
    1,  // ldobj
    0,  // cpobj
    0,  // stobj
    0,  // initobj
    1,  // ldloca.s
    1,  // ldarga
    1,  // arglist
    1,  // ldarga.s
    1,  // box
    1,  // unbox
    1,  // unbox.any
    1,  // mkrefany
    1,  // refanyval
    1,  // refanytype
    1,  // sizeof
    -1, // bfext.i4
    -1, // bfext.u4
    -1, // bfins.i4
    0,  // volatile
    0,  // unaligned
    0,  // endfilter
    0,  // endfinally
    0,  // leave
    0,  // leave.s
    0,  // ann.def
    0,  // ann.ref
    0,  // ann.ref.s
    0,  // ann.phi
    0,  // _phi_input
    0,  // ann.live
    0,  // ann.dead
    0,  // ann.lab
    0,  // ann.catch
    0,  // ann.call
    0,  // ann.hoisted
    0,  // ann.hoisted_call
    0,  // ann.data
    0,  // ann.data.s
    0,  // ann.data.header
    0,  // ann.data.entry
    0,  // nop
    1,  // imp.push
    0,  // imp.pop
    -1, // illegal
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    0,  // readonly
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    0,  // constrained
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // unused
    -1, // _lastwvm
};

// What reads the operand of an opcode out of the byte code. 0: it has none.
// @ 0x100211c8 data
const OperandReader g_100211c8[WVM_OPCODE_COUNT] = {
    0,                // _firstwvm
    0,                // endmac
    0,                // codelabel
    0,                // prefix1
    0,                // prefix2
    0,                // prefix3
    0,                // prefix4
    0,                // prefix5
    0,                // prefix6
    0,                // prefix7
    0,                // prefix8
    0,                // prefixref
    0,                // break
    MSILReadLocNum,   // ldloc
    MSILReadLocNum_S, // ldloc.s
    MSILGenLocNum0,   // ldloc.0
    MSILGenLocNum1,   // ldloc.1
    MSILGenLocNum2,   // ldloc.2
    MSILGenLocNum3,   // ldloc.3
    MSILReadLocNum,   // stloc
    MSILReadLocNum_S, // stloc.s
    MSILGenLocNum0,   // stloc.0
    MSILGenLocNum1,   // stloc.1
    MSILGenLocNum2,   // stloc.2
    MSILGenLocNum3,   // stloc.3
    0,                // localloc
    MSILReadArgNum,   // ldarg
    MSILReadArgNum_S, // ldarg.s
    MSILGenArgNum0,   // ldarg.0
    MSILGenArgNum1,   // ldarg.1
    MSILGenArgNum2,   // ldarg.2
    MSILGenArgNum3,   // ldarg.3
    MSILReadArgNum,   // starg
    MSILReadArgNum_S, // starg.s
    0,                // ldind.i1
    0,                // ldind.i2
    0,                // ldind.i4
    0,                // ldind.i8
    0,                // ldind.i
    0,                // ldind.r4
    0,                // ldind.r8
    0,                // ldind.u1
    0,                // ldind.u2
    0,                // ldind.u4
    0,                // ldind.ref
    0,                // stind.i1
    0,                // stind.i2
    0,                // stind.i4
    0,                // stind.i8
    0,                // stind.i
    0,                // stind.ref
    0,                // stind.r4
    0,                // stind.r8
    MSILReadToken,    // ldftn
    MSILReadToken,    // ldvirtftn
    MSILReadI4,       // ldc.i4
    MSILReadI8,       // ldc.i8
    MSILReadR4,       // ldc.r4
    MSILReadR8,       // ldc.r8
    MSILReadI1,       // ldc.i4.s
    MSILGenConstM1,   // ldc.i.-1
    MSILGenConst0,    // ldc.i.0
    MSILGenConst1,    // ldc.i.1
    MSILGenConst2,    // ldc.i.2
    MSILGenConst3,    // ldc.i.3
    MSILGenConst4,    // ldc.i.4
    MSILGenConst5,    // ldc.i.5
    MSILGenConst6,    // ldc.i.6
    MSILGenConst7,    // ldc.i.7
    MSILGenConst8,    // ldc.i.8
    MSILReadToken,    // ldstr
    MSILReadRVA,      // ldptr
    0,                // ldnull
    0,                // nextarg.i4
    0,                // nextarg.i8
    0,                // nextarg.r4
    0,                // nextarg.r8
    0,                // nextarg.i
    0,                // nextarg
    0,                // fetcharg
    0,                // cpblk
    0,                // initblk
    0,                // initblkv
    0,                // add
    0,                // add.ovf
    0,                // add.ovf.un
    0,                // sub
    0,                // sub.ovf
    0,                // sub.ovf.un
    0,                // mul
    0,                // mul.ovf
    0,                // mul.ovf.un
    0,                // div
    0,                // div.un
    0,                // rem
    0,                // rem.un
    MSILReadToken,    // call
    MSILReadToken,    // calli
    MSILReadToken,    // callvirt
    0,                // tailcall
    MSILReadToken,    // jmp
    0,                // jmpi
    0,                // ret
    0,                // ceq
    0,                // cgt
    0,                // cgt.un
    0,                // clt
    0,                // clt.un
    MSILReadI4,       // br
    MSILReadI4,       // brfalse
    MSILReadI4,       // brtrue
    MSILReadI4,       // beq
    MSILReadI4,       // bge
    MSILReadI4,       // bgt
    MSILReadI4,       // ble
    MSILReadI4,       // blt
    MSILReadI4,       // bge.un
    MSILReadI4,       // bgt.un
    MSILReadI4,       // ble.un
    MSILReadI4,       // blt.un
    MSILReadI4,       // bne.un
    MSILReadI1,       // beq.s
    MSILReadI1,       // bge.s
    MSILReadI1,       // bgt.s
    MSILReadI1,       // ble.s
    MSILReadI1,       // blt.s
    MSILReadI1,       // bne.s
    MSILReadI1,       // bge.un.s
    MSILReadI1,       // bgt.un.s
    MSILReadI1,       // ble.un.s
    MSILReadI1,       // blt.un.s
    MSILReadI1,       // bne.un.s
    MSILReadI1,       // br.s
    MSILReadI1,       // brfalse.s
    MSILReadI1,       // brtrue.s
    0,                // conv.i
    0,                // conv.u
    0,                // conv.i1
    0,                // conv.i2
    0,                // conv.i4
    0,                // conv.i8
    0,                // conv.r4
    0,                // conv.r8
    0,                // conv.u1
    0,                // conv.u2
    0,                // conv.u4
    0,                // conv.u8
    0,                // ckfinite
    0,                // conv.ovf.i
    0,                // conv.ovf.i1
    0,                // conv.ovf.i2
    0,                // conv.ovf.i4
    0,                // conv.ovf.i8
    0,                // conv.ovf.u
    0,                // conv.ovf.u1
    0,                // conv.ovf.u2
    0,                // conv.ovf.u4
    0,                // conv.ovf.u8
    0,                // conv.ovf.i1.un
    0,                // conv.ovf.i2.un
    0,                // conv.ovf.i4.un
    0,                // conv.ovf.i8.un
    0,                // conv.ovf.u1.un
    0,                // conv.ovf.u2.un
    0,                // conv.ovf.u4.un
    0,                // conv.ovf.u8.un
    0,                // conv.ovf.i.un
    0,                // conv.ovf.u.un
    0,                // conv.r.un
    0,                // or
    0,                // and
    0,                // xor
    0,                // not
    0,                // neg
    0,                // neg.ovf.i4
    0,                // neg.ovf.i8
    0,                // shl
    0,                // shr
    0,                // shr.un
    MSILReadSwitch,   // switch
    0,                // _case
    0,                // dup
    0,                // pop
    MSILReadToken,    // castClass
    MSILReadToken,    // isInst
    0,                // ldlen
    0,                // throw.u2
    0,                // rethrow
    0,                // ldelem.i1
    0,                // ldelem.i2
    0,                // ldelem.i4
    0,                // ldelem.i8
    0,                // ldelem.ref
    0,                // ldelem.r4
    0,                // ldelem.r8
    0,                // ldelem.u1
    0,                // ldelem.u2
    0,                // ldelem.u4
    0,                // ldelem.i
    MSILReadToken,    // ldelema
    MSILReadToken,    // ldelem
    0,                // stelem.i1
    0,                // stelem.i2
    0,                // stelem.i4
    0,                // stelem.i8
    0,                // stelem.ref
    0,                // stelem.r4
    0,                // stelem.r8
    0,                // stelem.i
    MSILReadToken,    // stelem
    MSILReadToken,    // newarr
    MSILReadToken,    // newobj
    0,                // newstring
    MSILReadToken,    // ldtoken
    MSILReadToken,    // ldfld
    MSILReadToken,    // stfld
    MSILReadToken,    // ldsfld
    MSILReadToken,    // stsfld
    MSILReadToken,    // ldflda
    MSILReadToken,    // ldsflda
    MSILReadLocNum,   // ldloca
    MSILReadToken,    // ldobj
    MSILReadToken,    // cpobj
    MSILReadToken,    // stobj
    MSILReadToken,    // initobj
    MSILReadLocNum_S, // ldloca.s
    MSILReadArgNum,   // ldarga
    0,                // arglist
    MSILReadArgNum_S, // ldarga.s
    MSILReadToken,    // box
    MSILReadToken,    // unbox
    MSILReadToken,    // unbox.any
    MSILReadToken,    // mkrefany
    MSILReadToken,    // refanyval
    0,                // refanytype
    MSILReadToken,    // sizeof
    0,                // bfext.i4
    0,                // bfext.u4
    0,                // bfins.i4
    0,                // volatile
    MSILReadU1,       // unaligned
    0,                // endfilter
    0,                // endfinally
    MSILReadI4,       // leave
    MSILReadI1,       // leave.s
    0,                // ann.def
    MSILReadU2,       // ann.ref
    MSILReadU1,       // ann.ref.s
    MSILReadAnnPhi,   // ann.phi
    0,                // _phi_input
    MSILReadU2,       // ann.live
    MSILReadU2,       // ann.dead
    0,                // ann.lab
    0,                // ann.catch
    MSILReadToken,    // ann.call
    0,                // ann.hoisted
    MSILReadToken,    // ann.hoisted_call
    MSILReadU4,       // ann.data
    MSILReadU1,       // ann.data.s
    0,                // ann.data.header
    0,                // ann.data.entry
    0,                // nop
    0,                // imp.push
    0,                // imp.pop
    0,                // illegal
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // readonly
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    MSILReadToken,    // constrained
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // unused
    0,                // _lastwvm
};

// The opcode of each byte code. WVM_FIRSTWVM: the standard leaves a gap there.
// @ 0x100217e0 data
const unsigned g_100217e0[225] = {
    WVM_NOP,              // 00
    WVM_BREAK,            // 01
    WVM_LDARG_0,          // 02
    WVM_LDARG_1,          // 03
    WVM_LDARG_2,          // 04
    WVM_LDARG_3,          // 05
    WVM_LDLOC_0,          // 06
    WVM_LDLOC_1,          // 07
    WVM_LDLOC_2,          // 08
    WVM_LDLOC_3,          // 09
    WVM_STLOC_0,          // 0a
    WVM_STLOC_1,          // 0b
    WVM_STLOC_2,          // 0c
    WVM_STLOC_3,          // 0d
    WVM_LDARG_S,          // 0e
    WVM_LDARGA_S,         // 0f
    WVM_STARG_S,          // 10
    WVM_LDLOC_S,          // 11
    WVM_LDLOCA_S,         // 12
    WVM_STLOC_S,          // 13
    WVM_LDNULL,           // 14
    WVM_LDC_I_M1,         // 15
    WVM_LDC_I_0,          // 16
    WVM_LDC_I_1,          // 17
    WVM_LDC_I_2,          // 18
    WVM_LDC_I_3,          // 19
    WVM_LDC_I_4,          // 1a
    WVM_LDC_I_5,          // 1b
    WVM_LDC_I_6,          // 1c
    WVM_LDC_I_7,          // 1d
    WVM_LDC_I_8,          // 1e
    WVM_LDC_I4_S,         // 1f
    WVM_LDC_I4,           // 20
    WVM_LDC_I8,           // 21
    WVM_LDC_R4,           // 22
    WVM_LDC_R8,           // 23
    WVM_FIRSTWVM,         // 24
    WVM_DUP,              // 25
    WVM_POP,              // 26
    WVM_JMP,              // 27
    WVM_CALL,             // 28
    WVM_CALLI,            // 29
    WVM_RET,              // 2a
    WVM_BR_S,             // 2b
    WVM_BRFALSE_S,        // 2c
    WVM_BRTRUE_S,         // 2d
    WVM_BEQ_S,            // 2e
    WVM_BGE_S,            // 2f
    WVM_BGT_S,            // 30
    WVM_BLE_S,            // 31
    WVM_BLT_S,            // 32
    WVM_BNE_UN_S,         // 33
    WVM_BGE_UN_S,         // 34
    WVM_BGT_UN_S,         // 35
    WVM_BLE_UN_S,         // 36
    WVM_BLT_UN_S,         // 37
    WVM_BR,               // 38
    WVM_BRFALSE,          // 39
    WVM_BRTRUE,           // 3a
    WVM_BEQ,              // 3b
    WVM_BGE,              // 3c
    WVM_BGT,              // 3d
    WVM_BLE,              // 3e
    WVM_BLT,              // 3f
    WVM_BNE_UN,           // 40
    WVM_BGE_UN,           // 41
    WVM_BGT_UN,           // 42
    WVM_BLE_UN,           // 43
    WVM_BLT_UN,           // 44
    WVM_SWITCH,           // 45
    WVM_LDIND_I1,         // 46
    WVM_LDIND_U1,         // 47
    WVM_LDIND_I2,         // 48
    WVM_LDIND_U2,         // 49
    WVM_LDIND_I4,         // 4a
    WVM_LDIND_U4,         // 4b
    WVM_LDIND_I8,         // 4c
    WVM_LDIND_I,          // 4d
    WVM_LDIND_R4,         // 4e
    WVM_LDIND_R8,         // 4f
    WVM_LDIND_REF,        // 50
    WVM_STIND_REF,        // 51
    WVM_STIND_I1,         // 52
    WVM_STIND_I2,         // 53
    WVM_STIND_I4,         // 54
    WVM_STIND_I8,         // 55
    WVM_STIND_R4,         // 56
    WVM_STIND_R8,         // 57
    WVM_ADD,              // 58
    WVM_SUB,              // 59
    WVM_MUL,              // 5a
    WVM_DIV,              // 5b
    WVM_DIV_UN,           // 5c
    WVM_REM,              // 5d
    WVM_REM_UN,           // 5e
    WVM_AND,              // 5f
    WVM_OR,               // 60
    WVM_XOR,              // 61
    WVM_SHL,              // 62
    WVM_SHR,              // 63
    WVM_SHR_UN,           // 64
    WVM_NEG,              // 65
    WVM_NOT,              // 66
    WVM_CONV_I1,          // 67
    WVM_CONV_I2,          // 68
    WVM_CONV_I4,          // 69
    WVM_CONV_I8,          // 6a
    WVM_CONV_R4,          // 6b
    WVM_CONV_R8,          // 6c
    WVM_CONV_U4,          // 6d
    WVM_CONV_U8,          // 6e
    WVM_CALLVIRT,         // 6f
    WVM_CPOBJ,            // 70
    WVM_LDOBJ,            // 71
    WVM_LDSTR,            // 72
    WVM_NEWOBJ,           // 73
    WVM_CASTCLASS,        // 74
    WVM_ISINST,           // 75
    WVM_CONV_R_UN,        // 76
    WVM_ANN_DATA_S,       // 77
    WVM_FIRSTWVM,         // 78
    WVM_UNBOX,            // 79
    WVM_THROW_U2,         // 7a
    WVM_LDFLD,            // 7b
    WVM_LDFLDA,           // 7c
    WVM_STFLD,            // 7d
    WVM_LDSFLD,           // 7e
    WVM_LDSFLDA,          // 7f
    WVM_STSFLD,           // 80
    WVM_STOBJ,            // 81
    WVM_CONV_OVF_I1_UN,   // 82
    WVM_CONV_OVF_I2_UN,   // 83
    WVM_CONV_OVF_I4_UN,   // 84
    WVM_CONV_OVF_I8_UN,   // 85
    WVM_CONV_OVF_U1_UN,   // 86
    WVM_CONV_OVF_U2_UN,   // 87
    WVM_CONV_OVF_U4_UN,   // 88
    WVM_CONV_OVF_U8_UN,   // 89
    WVM_CONV_OVF_I_UN,    // 8a
    WVM_CONV_OVF_U_UN,    // 8b
    WVM_BOX,              // 8c
    WVM_NEWARR,           // 8d
    WVM_LDLEN,            // 8e
    WVM_LDELEMA,          // 8f
    WVM_LDELEM_I1,        // 90
    WVM_LDELEM_U1,        // 91
    WVM_LDELEM_I2,        // 92
    WVM_LDELEM_U2,        // 93
    WVM_LDELEM_I4,        // 94
    WVM_LDELEM_U4,        // 95
    WVM_LDELEM_I8,        // 96
    WVM_LDELEM_I,         // 97
    WVM_LDELEM_R4,        // 98
    WVM_LDELEM_R8,        // 99
    WVM_LDELEM_REF,       // 9a
    WVM_STELEM_I,         // 9b
    WVM_STELEM_I1,        // 9c
    WVM_STELEM_I2,        // 9d
    WVM_STELEM_I4,        // 9e
    WVM_STELEM_I8,        // 9f
    WVM_STELEM_R4,        // a0
    WVM_STELEM_R8,        // a1
    WVM_STELEM_REF,       // a2
    WVM_LDELEM,           // a3
    WVM_STELEM,           // a4
    WVM_UNBOX_ANY,        // a5
    WVM_FIRSTWVM,         // a6
    WVM_FIRSTWVM,         // a7
    WVM_FIRSTWVM,         // a8
    WVM_FIRSTWVM,         // a9
    WVM_FIRSTWVM,         // aa
    WVM_FIRSTWVM,         // ab
    WVM_FIRSTWVM,         // ac
    WVM_FIRSTWVM,         // ad
    WVM_FIRSTWVM,         // ae
    WVM_FIRSTWVM,         // af
    WVM_FIRSTWVM,         // b0
    WVM_FIRSTWVM,         // b1
    WVM_FIRSTWVM,         // b2
    WVM_CONV_OVF_I1,      // b3
    WVM_CONV_OVF_U1,      // b4
    WVM_CONV_OVF_I2,      // b5
    WVM_CONV_OVF_U2,      // b6
    WVM_CONV_OVF_I4,      // b7
    WVM_CONV_OVF_U4,      // b8
    WVM_CONV_OVF_I8,      // b9
    WVM_CONV_OVF_U8,      // ba
    WVM_FIRSTWVM,         // bb
    WVM_FIRSTWVM,         // bc
    WVM_FIRSTWVM,         // bd
    WVM_FIRSTWVM,         // be
    WVM_FIRSTWVM,         // bf
    WVM_FIRSTWVM,         // c0
    WVM_FIRSTWVM,         // c1
    WVM_REFANYVAL,        // c2
    WVM_CKFINITE,         // c3
    WVM_FIRSTWVM,         // c4
    WVM_FIRSTWVM,         // c5
    WVM_MKREFANY,         // c6
    WVM_ANN_CALL,         // c7
    WVM_ANN_CATCH,        // c8
    WVM_ANN_DEAD,         // c9
    WVM_ANN_HOISTED,      // ca
    WVM_ANN_HOISTED_CALL, // cb
    WVM_ANN_LAB,          // cc
    WVM_ANN_DEF,          // cd
    WVM_ANN_REF_S,        // ce
    WVM_ANN_PHI,          // cf
    WVM_LDTOKEN,          // d0
    WVM_CONV_U2,          // d1
    WVM_CONV_U1,          // d2
    WVM_CONV_I,           // d3
    WVM_CONV_OVF_I,       // d4
    WVM_CONV_OVF_U,       // d5
    WVM_ADD_OVF,          // d6
    WVM_ADD_OVF_UN,       // d7
    WVM_MUL_OVF,          // d8
    WVM_MUL_OVF_UN,       // d9
    WVM_SUB_OVF,          // da
    WVM_SUB_OVF_UN,       // db
    WVM_ENDFINALLY,       // dc
    WVM_LEAVE,            // dd
    WVM_LEAVE_S,          // de
    WVM_STIND_I,          // df
    WVM_CONV_U,           // e0
};

// The opcode of each byte code that comes after 0xfe.
// @ 0x10021758 data
const unsigned g_10021758[33] = {
    WVM_ARGLIST,     // fe 00
    WVM_CEQ,         // fe 01
    WVM_CGT,         // fe 02
    WVM_CGT_UN,      // fe 03
    WVM_CLT,         // fe 04
    WVM_CLT_UN,      // fe 05
    WVM_LDFTN,       // fe 06
    WVM_LDVIRTFTN,   // fe 07
    WVM_JMPI,        // fe 08
    WVM_LDARG,       // fe 09
    WVM_LDARGA,      // fe 0a
    WVM_STARG,       // fe 0b
    WVM_LDLOC,       // fe 0c
    WVM_LDLOCA,      // fe 0d
    WVM_STLOC,       // fe 0e
    WVM_LOCALLOC,    // fe 0f
    WVM_FIRSTWVM,    // fe 10
    WVM_ENDFILTER,   // fe 11
    WVM_UNALIGNED,   // fe 12
    WVM_VOLATILE,    // fe 13
    WVM_TAILCALL,    // fe 14
    WVM_INITOBJ,     // fe 15
    WVM_CONSTRAINED, // fe 16
    WVM_CPBLK,       // fe 17
    WVM_INITBLK,     // fe 18
    WVM_ANN_REF,     // fe 19
    WVM_RETHROW,     // fe 1a
    WVM_FIRSTWVM,    // fe 1b
    WVM_SIZEOF,      // fe 1c
    WVM_REFANYTYPE,  // fe 1d
    WVM_READONLY,    // fe 1e
    WVM_FIRSTWVM,    // fe 1f
    WVM_ANN_DATA,    // fe 20
};

// WvmSetReferenceOpcodes takes the encodings from here.
// @ 0x10004410 data
const RefOpcodeEntry g_10004410[294] = {
    { WVM_NOP, { 2, 0x00, 0x00 }, { 1, 0xff, 0x00 } },
    { WVM_BREAK, { 2, 0x01, 0x00 }, { 1, 0xff, 0x01 } },
    { WVM_LDARG_0, { 2, 0x02, 0x00 }, { 1, 0xff, 0x02 } },
    { WVM_LDARG_1, { 2, 0x03, 0x00 }, { 1, 0xff, 0x03 } },
    { WVM_LDARG_2, { 2, 0x04, 0x00 }, { 1, 0xff, 0x04 } },
    { WVM_LDARG_3, { 2, 0x05, 0x00 }, { 1, 0xff, 0x05 } },
    { WVM_LDLOC_0, { 2, 0x06, 0x00 }, { 1, 0xff, 0x06 } },
    { WVM_LDLOC_1, { 2, 0x07, 0x00 }, { 1, 0xff, 0x07 } },
    { WVM_LDLOC_2, { 2, 0x08, 0x00 }, { 1, 0xff, 0x08 } },
    { WVM_LDLOC_3, { 2, 0x09, 0x00 }, { 1, 0xff, 0x09 } },
    { WVM_STLOC_0, { 2, 0x0a, 0x00 }, { 1, 0xff, 0x0a } },
    { WVM_STLOC_1, { 2, 0x0b, 0x00 }, { 1, 0xff, 0x0b } },
    { WVM_STLOC_2, { 2, 0x0c, 0x00 }, { 1, 0xff, 0x0c } },
    { WVM_STLOC_3, { 2, 0x0d, 0x00 }, { 1, 0xff, 0x0d } },
    { WVM_LDARG_S, { 2, 0x0e, 0x00 }, { 1, 0xff, 0x0e } },
    { WVM_LDARGA_S, { 2, 0x0f, 0x00 }, { 1, 0xff, 0x0f } },
    { WVM_STARG_S, { 2, 0x10, 0x00 }, { 1, 0xff, 0x10 } },
    { WVM_LDLOC_S, { 2, 0x11, 0x00 }, { 1, 0xff, 0x11 } },
    { WVM_LDLOCA_S, { 2, 0x12, 0x00 }, { 1, 0xff, 0x12 } },
    { WVM_STLOC_S, { 2, 0x13, 0x00 }, { 1, 0xff, 0x13 } },
    { WVM_LDNULL, { 2, 0x14, 0x00 }, { 1, 0xff, 0x14 } },
    { WVM_LDC_I_M1, { 2, 0x15, 0x00 }, { 1, 0xff, 0x15 } },
    { WVM_LDC_I_0, { 2, 0x16, 0x00 }, { 1, 0xff, 0x16 } },
    { WVM_LDC_I_1, { 2, 0x17, 0x00 }, { 1, 0xff, 0x17 } },
    { WVM_LDC_I_2, { 2, 0x18, 0x00 }, { 1, 0xff, 0x18 } },
    { WVM_LDC_I_3, { 2, 0x19, 0x00 }, { 1, 0xff, 0x19 } },
    { WVM_LDC_I_4, { 2, 0x1a, 0x00 }, { 1, 0xff, 0x1a } },
    { WVM_LDC_I_5, { 2, 0x1b, 0x00 }, { 1, 0xff, 0x1b } },
    { WVM_LDC_I_6, { 2, 0x1c, 0x00 }, { 1, 0xff, 0x1c } },
    { WVM_LDC_I_7, { 2, 0x1d, 0x00 }, { 1, 0xff, 0x1d } },
    { WVM_LDC_I_8, { 2, 0x1e, 0x00 }, { 1, 0xff, 0x1e } },
    { WVM_LDC_I4_S, { 2, 0x1f, 0x00 }, { 1, 0xff, 0x1f } },
    { WVM_LDC_I4, { 2, 0x20, 0x00 }, { 1, 0xff, 0x20 } },
    { WVM_LDC_I8, { 2, 0x21, 0x00 }, { 1, 0xff, 0x21 } },
    { WVM_LDC_R4, { 2, 0x22, 0x00 }, { 1, 0xff, 0x22 } },
    { WVM_LDC_R8, { 2, 0x23, 0x00 }, { 1, 0xff, 0x23 } },
    { WVM_UNUSED_6F5, { 2, 0x24, 0x00 }, { 1, 0xff, 0x24 } },
    { WVM_DUP, { 2, 0x25, 0x00 }, { 1, 0xff, 0x25 } },
    { WVM_POP, { 2, 0x26, 0x00 }, { 1, 0xff, 0x26 } },
    { WVM_JMP, { 2, 0x27, 0x00 }, { 1, 0xff, 0x27 } },
    { WVM_CALL, { 2, 0x28, 0x00 }, { 1, 0xff, 0x28 } },
    { WVM_CALLI, { 2, 0x29, 0x00 }, { 1, 0xff, 0x29 } },
    { WVM_RET, { 2, 0x2a, 0x00 }, { 1, 0xff, 0x2a } },
    { WVM_BR_S, { 2, 0x2b, 0x00 }, { 1, 0xff, 0x2b } },
    { WVM_BRFALSE_S, { 2, 0x2c, 0x00 }, { 1, 0xff, 0x2c } },
    { WVM_BRTRUE_S, { 2, 0x2d, 0x00 }, { 1, 0xff, 0x2d } },
    { WVM_BEQ_S, { 2, 0x2e, 0x00 }, { 1, 0xff, 0x2e } },
    { WVM_BGE_S, { 2, 0x2f, 0x00 }, { 1, 0xff, 0x2f } },
    { WVM_BGT_S, { 2, 0x30, 0x00 }, { 1, 0xff, 0x30 } },
    { WVM_BLE_S, { 2, 0x31, 0x00 }, { 1, 0xff, 0x31 } },
    { WVM_BLT_S, { 2, 0x32, 0x00 }, { 1, 0xff, 0x32 } },
    { WVM_BNE_UN_S, { 2, 0x33, 0x00 }, { 1, 0xff, 0x33 } },
    { WVM_BGE_UN_S, { 2, 0x34, 0x00 }, { 1, 0xff, 0x34 } },
    { WVM_BGT_UN_S, { 2, 0x35, 0x00 }, { 1, 0xff, 0x35 } },
    { WVM_BLE_UN_S, { 2, 0x36, 0x00 }, { 1, 0xff, 0x36 } },
    { WVM_BLT_UN_S, { 2, 0x37, 0x00 }, { 1, 0xff, 0x37 } },
    { WVM_BR, { 2, 0x38, 0x00 }, { 1, 0xff, 0x38 } },
    { WVM_BRFALSE, { 2, 0x39, 0x00 }, { 1, 0xff, 0x39 } },
    { WVM_BRTRUE, { 2, 0x3a, 0x00 }, { 1, 0xff, 0x3a } },
    { WVM_BEQ, { 2, 0x3b, 0x00 }, { 1, 0xff, 0x3b } },
    { WVM_BGE, { 2, 0x3c, 0x00 }, { 1, 0xff, 0x3c } },
    { WVM_BGT, { 2, 0x3d, 0x00 }, { 1, 0xff, 0x3d } },
    { WVM_BLE, { 2, 0x3e, 0x00 }, { 1, 0xff, 0x3e } },
    { WVM_BLT, { 2, 0x3f, 0x00 }, { 1, 0xff, 0x3f } },
    { WVM_BNE_UN, { 2, 0x40, 0x00 }, { 1, 0xff, 0x40 } },
    { WVM_BGE_UN, { 2, 0x41, 0x00 }, { 1, 0xff, 0x41 } },
    { WVM_BGT_UN, { 2, 0x42, 0x00 }, { 1, 0xff, 0x42 } },
    { WVM_BLE_UN, { 2, 0x43, 0x00 }, { 1, 0xff, 0x43 } },
    { WVM_BLT_UN, { 2, 0x44, 0x00 }, { 1, 0xff, 0x44 } },
    { WVM_SWITCH, { 2, 0x45, 0x00 }, { 1, 0xff, 0x45 } },
    { WVM_LDIND_I1, { 2, 0x46, 0x00 }, { 1, 0xff, 0x46 } },
    { WVM_LDIND_U1, { 2, 0x47, 0x00 }, { 1, 0xff, 0x47 } },
    { WVM_LDIND_I2, { 2, 0x48, 0x00 }, { 1, 0xff, 0x48 } },
    { WVM_LDIND_U2, { 2, 0x49, 0x00 }, { 1, 0xff, 0x49 } },
    { WVM_LDIND_I4, { 2, 0x4a, 0x00 }, { 1, 0xff, 0x4a } },
    { WVM_LDIND_U4, { 2, 0x4b, 0x00 }, { 1, 0xff, 0x4b } },
    { WVM_LDIND_I8, { 2, 0x4c, 0x00 }, { 1, 0xff, 0x4c } },
    { WVM_LDIND_I, { 2, 0x4d, 0x00 }, { 1, 0xff, 0x4d } },
    { WVM_LDIND_R4, { 2, 0x4e, 0x00 }, { 1, 0xff, 0x4e } },
    { WVM_LDIND_R8, { 2, 0x4f, 0x00 }, { 1, 0xff, 0x4f } },
    { WVM_LDIND_REF, { 2, 0x50, 0x00 }, { 1, 0xff, 0x50 } },
    { WVM_STIND_REF, { 2, 0x51, 0x00 }, { 1, 0xff, 0x51 } },
    { WVM_STIND_I1, { 2, 0x52, 0x00 }, { 1, 0xff, 0x52 } },
    { WVM_STIND_I2, { 2, 0x53, 0x00 }, { 1, 0xff, 0x53 } },
    { WVM_STIND_I4, { 2, 0x54, 0x00 }, { 1, 0xff, 0x54 } },
    { WVM_STIND_I8, { 2, 0x55, 0x00 }, { 1, 0xff, 0x55 } },
    { WVM_STIND_R4, { 2, 0x56, 0x00 }, { 1, 0xff, 0x56 } },
    { WVM_STIND_R8, { 2, 0x57, 0x00 }, { 1, 0xff, 0x57 } },
    { WVM_ADD, { 2, 0x58, 0x00 }, { 1, 0xff, 0x58 } },
    { WVM_SUB, { 2, 0x59, 0x00 }, { 1, 0xff, 0x59 } },
    { WVM_MUL, { 2, 0x5a, 0x00 }, { 1, 0xff, 0x5a } },
    { WVM_DIV, { 2, 0x5b, 0x00 }, { 1, 0xff, 0x5b } },
    { WVM_DIV_UN, { 2, 0x5c, 0x00 }, { 1, 0xff, 0x5c } },
    { WVM_REM, { 2, 0x5d, 0x00 }, { 1, 0xff, 0x5d } },
    { WVM_REM_UN, { 2, 0x5e, 0x00 }, { 1, 0xff, 0x5e } },
    { WVM_AND, { 2, 0x5f, 0x00 }, { 1, 0xff, 0x5f } },
    { WVM_OR, { 2, 0x60, 0x00 }, { 1, 0xff, 0x60 } },
    { WVM_XOR, { 2, 0x61, 0x00 }, { 1, 0xff, 0x61 } },
    { WVM_SHL, { 2, 0x62, 0x00 }, { 1, 0xff, 0x62 } },
    { WVM_SHR, { 2, 0x63, 0x00 }, { 1, 0xff, 0x63 } },
    { WVM_SHR_UN, { 2, 0x64, 0x00 }, { 1, 0xff, 0x64 } },
    { WVM_NEG, { 2, 0x65, 0x00 }, { 1, 0xff, 0x65 } },
    { WVM_NOT, { 2, 0x66, 0x00 }, { 1, 0xff, 0x66 } },
    { WVM_CONV_I1, { 2, 0x67, 0x00 }, { 1, 0xff, 0x67 } },
    { WVM_CONV_I2, { 2, 0x68, 0x00 }, { 1, 0xff, 0x68 } },
    { WVM_CONV_I4, { 2, 0x69, 0x00 }, { 1, 0xff, 0x69 } },
    { WVM_CONV_I8, { 2, 0x6a, 0x00 }, { 1, 0xff, 0x6a } },
    { WVM_CONV_R4, { 2, 0x6b, 0x00 }, { 1, 0xff, 0x6b } },
    { WVM_CONV_R8, { 2, 0x6c, 0x00 }, { 1, 0xff, 0x6c } },
    { WVM_CONV_U4, { 2, 0x6d, 0x00 }, { 1, 0xff, 0x6d } },
    { WVM_CONV_U8, { 2, 0x6e, 0x00 }, { 1, 0xff, 0x6e } },
    { WVM_CALLVIRT, { 2, 0x6f, 0x00 }, { 1, 0xff, 0x6f } },
    { WVM_CPOBJ, { 2, 0x70, 0x00 }, { 1, 0xff, 0x70 } },
    { WVM_LDOBJ, { 2, 0x71, 0x00 }, { 1, 0xff, 0x71 } },
    { WVM_LDSTR, { 2, 0x72, 0x00 }, { 1, 0xff, 0x72 } },
    { WVM_NEWOBJ, { 2, 0x73, 0x00 }, { 1, 0xff, 0x73 } },
    { WVM_CASTCLASS, { 2, 0x74, 0x00 }, { 1, 0xff, 0x74 } },
    { WVM_ISINST, { 2, 0x75, 0x00 }, { 1, 0xff, 0x75 } },
    { WVM_CONV_R_UN, { 2, 0x76, 0x00 }, { 1, 0xff, 0x76 } },
    { WVM_UNUSED_6FE, { 2, 0x77, 0x00 }, { 1, 0xff, 0x77 } },
    { WVM_UNUSED_6C5, { 2, 0x78, 0x00 }, { 1, 0xff, 0x78 } },
    { WVM_UNBOX, { 2, 0x79, 0x00 }, { 1, 0xff, 0x79 } },
    { WVM_THROW_U2, { 2, 0x7a, 0x00 }, { 1, 0xff, 0x7a } },
    { WVM_LDFLD, { 2, 0x7b, 0x00 }, { 1, 0xff, 0x7b } },
    { WVM_LDFLDA, { 2, 0x7c, 0x00 }, { 1, 0xff, 0x7c } },
    { WVM_STFLD, { 2, 0x7d, 0x00 }, { 1, 0xff, 0x7d } },
    { WVM_LDSFLD, { 2, 0x7e, 0x00 }, { 1, 0xff, 0x7e } },
    { WVM_LDSFLDA, { 2, 0x7f, 0x00 }, { 1, 0xff, 0x7f } },
    { WVM_STSFLD, { 2, 0x80, 0x00 }, { 1, 0xff, 0x80 } },
    { WVM_STOBJ, { 2, 0x81, 0x00 }, { 1, 0xff, 0x81 } },
    { WVM_CONV_OVF_I1_UN, { 2, 0x82, 0x00 }, { 1, 0xff, 0x82 } },
    { WVM_CONV_OVF_I2_UN, { 2, 0x83, 0x00 }, { 1, 0xff, 0x83 } },
    { WVM_CONV_OVF_I4_UN, { 2, 0x84, 0x00 }, { 1, 0xff, 0x84 } },
    { WVM_CONV_OVF_I8_UN, { 2, 0x85, 0x00 }, { 1, 0xff, 0x85 } },
    { WVM_CONV_OVF_U1_UN, { 2, 0x86, 0x00 }, { 1, 0xff, 0x86 } },
    { WVM_CONV_OVF_U2_UN, { 2, 0x87, 0x00 }, { 1, 0xff, 0x87 } },
    { WVM_CONV_OVF_U4_UN, { 2, 0x88, 0x00 }, { 1, 0xff, 0x88 } },
    { WVM_CONV_OVF_U8_UN, { 2, 0x89, 0x00 }, { 1, 0xff, 0x89 } },
    { WVM_CONV_OVF_I_UN, { 2, 0x8a, 0x00 }, { 1, 0xff, 0x8a } },
    { WVM_CONV_OVF_U_UN, { 2, 0x8b, 0x00 }, { 1, 0xff, 0x8b } },
    { WVM_BOX, { 2, 0x8c, 0x00 }, { 1, 0xff, 0x8c } },
    { WVM_NEWARR, { 2, 0x8d, 0x00 }, { 1, 0xff, 0x8d } },
    { WVM_LDLEN, { 2, 0x8e, 0x00 }, { 1, 0xff, 0x8e } },
    { WVM_LDELEMA, { 2, 0x8f, 0x00 }, { 1, 0xff, 0x8f } },
    { WVM_LDELEM_I1, { 2, 0x90, 0x00 }, { 1, 0xff, 0x90 } },
    { WVM_LDELEM_U1, { 2, 0x91, 0x00 }, { 1, 0xff, 0x91 } },
    { WVM_LDELEM_I2, { 2, 0x92, 0x00 }, { 1, 0xff, 0x92 } },
    { WVM_LDELEM_U2, { 2, 0x93, 0x00 }, { 1, 0xff, 0x93 } },
    { WVM_LDELEM_I4, { 2, 0x94, 0x00 }, { 1, 0xff, 0x94 } },
    { WVM_LDELEM_U4, { 2, 0x95, 0x00 }, { 1, 0xff, 0x95 } },
    { WVM_LDELEM_I8, { 2, 0x96, 0x00 }, { 1, 0xff, 0x96 } },
    { WVM_LDELEM_I, { 2, 0x97, 0x00 }, { 1, 0xff, 0x97 } },
    { WVM_LDELEM_R4, { 2, 0x98, 0x00 }, { 1, 0xff, 0x98 } },
    { WVM_LDELEM_R8, { 2, 0x99, 0x00 }, { 1, 0xff, 0x99 } },
    { WVM_LDELEM_REF, { 2, 0x9a, 0x00 }, { 1, 0xff, 0x9a } },
    { WVM_STELEM_I, { 2, 0x9b, 0x00 }, { 1, 0xff, 0x9b } },
    { WVM_STELEM_I1, { 2, 0x9c, 0x00 }, { 1, 0xff, 0x9c } },
    { WVM_STELEM_I2, { 2, 0x9d, 0x00 }, { 1, 0xff, 0x9d } },
    { WVM_STELEM_I4, { 2, 0x9e, 0x00 }, { 1, 0xff, 0x9e } },
    { WVM_STELEM_I8, { 2, 0x9f, 0x00 }, { 1, 0xff, 0x9f } },
    { WVM_STELEM_R4, { 2, 0xa0, 0x00 }, { 1, 0xff, 0xa0 } },
    { WVM_STELEM_R8, { 2, 0xa1, 0x00 }, { 1, 0xff, 0xa1 } },
    { WVM_STELEM_REF, { 2, 0xa2, 0x00 }, { 1, 0xff, 0xa2 } },
    { WVM_LDELEM, { 2, 0xa3, 0x00 }, { 1, 0xff, 0xa3 } },
    { WVM_STELEM, { 2, 0xa4, 0x00 }, { 1, 0xff, 0xa4 } },
    { WVM_UNBOX_ANY, { 2, 0xa5, 0x00 }, { 1, 0xff, 0xa5 } },
    { WVM_UNUSED_6C9, { 2, 0xa6, 0x00 }, { 1, 0xff, 0xa6 } },
    { WVM_UNUSED_6CA, { 2, 0xa7, 0x00 }, { 1, 0xff, 0xa7 } },
    { WVM_UNUSED_6CB, { 2, 0xa8, 0x00 }, { 1, 0xff, 0xa8 } },
    { WVM_UNUSED_6CC, { 2, 0xa9, 0x00 }, { 1, 0xff, 0xa9 } },
    { WVM_UNUSED_6CD, { 2, 0xaa, 0x00 }, { 1, 0xff, 0xaa } },
    { WVM_UNUSED_6CE, { 2, 0xab, 0x00 }, { 1, 0xff, 0xab } },
    { WVM_UNUSED_6CF, { 2, 0xac, 0x00 }, { 1, 0xff, 0xac } },
    { WVM_UNUSED_6D0, { 2, 0xad, 0x00 }, { 1, 0xff, 0xad } },
    { WVM_UNUSED_6D1, { 2, 0xae, 0x00 }, { 1, 0xff, 0xae } },
    { WVM_UNUSED_6D2, { 2, 0xaf, 0x00 }, { 1, 0xff, 0xaf } },
    { WVM_UNUSED_6D3, { 2, 0xb0, 0x00 }, { 1, 0xff, 0xb0 } },
    { WVM_UNUSED_6D4, { 2, 0xb1, 0x00 }, { 1, 0xff, 0xb1 } },
    { WVM_UNUSED_6D5, { 2, 0xb2, 0x00 }, { 1, 0xff, 0xb2 } },
    { WVM_CONV_OVF_I1, { 2, 0xb3, 0x00 }, { 1, 0xff, 0xb3 } },
    { WVM_CONV_OVF_U1, { 2, 0xb4, 0x00 }, { 1, 0xff, 0xb4 } },
    { WVM_CONV_OVF_I2, { 2, 0xb5, 0x00 }, { 1, 0xff, 0xb5 } },
    { WVM_CONV_OVF_U2, { 2, 0xb6, 0x00 }, { 1, 0xff, 0xb6 } },
    { WVM_CONV_OVF_I4, { 2, 0xb7, 0x00 }, { 1, 0xff, 0xb7 } },
    { WVM_CONV_OVF_U4, { 2, 0xb8, 0x00 }, { 1, 0xff, 0xb8 } },
    { WVM_CONV_OVF_I8, { 2, 0xb9, 0x00 }, { 1, 0xff, 0xb9 } },
    { WVM_CONV_OVF_U8, { 2, 0xba, 0x00 }, { 1, 0xff, 0xba } },
    { WVM_UNUSED_6F6, { 2, 0xbb, 0x00 }, { 1, 0xff, 0xbb } },
    { WVM_UNUSED_6D6, { 2, 0xbc, 0x00 }, { 1, 0xff, 0xbc } },
    { WVM_UNUSED_6D7, { 2, 0xbd, 0x00 }, { 1, 0xff, 0xbd } },
    { WVM_UNUSED_6D8, { 2, 0xbe, 0x00 }, { 1, 0xff, 0xbe } },
    { WVM_UNUSED_6D9, { 2, 0xbf, 0x00 }, { 1, 0xff, 0xbf } },
    { WVM_UNUSED_6DA, { 2, 0xc0, 0x00 }, { 1, 0xff, 0xc0 } },
    { WVM_UNUSED_6DB, { 2, 0xc1, 0x00 }, { 1, 0xff, 0xc1 } },
    { WVM_REFANYVAL, { 2, 0xc2, 0x00 }, { 1, 0xff, 0xc2 } },
    { WVM_CKFINITE, { 2, 0xc3, 0x00 }, { 1, 0xff, 0xc3 } },
    { WVM_UNUSED_6DC, { 2, 0xc4, 0x00 }, { 1, 0xff, 0xc4 } },
    { WVM_UNUSED_6DD, { 2, 0xc5, 0x00 }, { 1, 0xff, 0xc5 } },
    { WVM_MKREFANY, { 2, 0xc6, 0x00 }, { 1, 0xff, 0xc6 } },
    { WVM_UNUSED_6FF, { 2, 0xc7, 0x00 }, { 1, 0xff, 0xc7 } },
    { WVM_UNUSED_700, { 2, 0xc8, 0x00 }, { 1, 0xff, 0xc8 } },
    { WVM_UNUSED_701, { 2, 0xc9, 0x00 }, { 1, 0xff, 0xc9 } },
    { WVM_UNUSED_702, { 2, 0xca, 0x00 }, { 1, 0xff, 0xca } },
    { WVM_UNUSED_703, { 2, 0xcb, 0x00 }, { 1, 0xff, 0xcb } },
    { WVM_UNUSED_704, { 2, 0xcc, 0x00 }, { 1, 0xff, 0xcc } },
    { WVM_UNUSED_705, { 2, 0xcd, 0x00 }, { 1, 0xff, 0xcd } },
    { WVM_UNUSED_706, { 2, 0xce, 0x00 }, { 1, 0xff, 0xce } },
    { WVM_UNUSED_707, { 2, 0xcf, 0x00 }, { 1, 0xff, 0xcf } },
    { WVM_LDTOKEN, { 2, 0xd0, 0x00 }, { 1, 0xff, 0xd0 } },
    { WVM_CONV_U2, { 2, 0xd1, 0x00 }, { 1, 0xff, 0xd1 } },
    { WVM_CONV_U1, { 2, 0xd2, 0x00 }, { 1, 0xff, 0xd2 } },
    { WVM_CONV_I, { 2, 0xd3, 0x00 }, { 1, 0xff, 0xd3 } },
    { WVM_CONV_OVF_I, { 2, 0xd4, 0x00 }, { 1, 0xff, 0xd4 } },
    { WVM_CONV_OVF_U, { 2, 0xd5, 0x00 }, { 1, 0xff, 0xd5 } },
    { WVM_ADD_OVF, { 2, 0xd6, 0x00 }, { 1, 0xff, 0xd6 } },
    { WVM_ADD_OVF_UN, { 2, 0xd7, 0x00 }, { 1, 0xff, 0xd7 } },
    { WVM_MUL_OVF, { 2, 0xd8, 0x00 }, { 1, 0xff, 0xd8 } },
    { WVM_MUL_OVF_UN, { 2, 0xd9, 0x00 }, { 1, 0xff, 0xd9 } },
    { WVM_SUB_OVF, { 2, 0xda, 0x00 }, { 1, 0xff, 0xda } },
    { WVM_SUB_OVF_UN, { 2, 0xdb, 0x00 }, { 1, 0xff, 0xdb } },
    { WVM_ENDFINALLY, { 2, 0xdc, 0x00 }, { 1, 0xff, 0xdc } },
    { WVM_LEAVE, { 2, 0xdd, 0x00 }, { 1, 0xff, 0xdd } },
    { WVM_LEAVE_S, { 2, 0xde, 0x00 }, { 1, 0xff, 0xde } },
    { WVM_STIND_I, { 2, 0xdf, 0x00 }, { 1, 0xff, 0xdf } },
    { WVM_CONV_U, { 2, 0xe0, 0x00 }, { 1, 0xff, 0xe0 } },
    { WVM_UNUSED_6DE, { 2, 0xe1, 0x00 }, { 1, 0xff, 0xe1 } },
    { WVM_UNUSED_6DF, { 2, 0xe2, 0x00 }, { 1, 0xff, 0xe2 } },
    { WVM_UNUSED_6E0, { 2, 0xe3, 0x00 }, { 1, 0xff, 0xe3 } },
    { WVM_UNUSED_6E1, { 2, 0xe4, 0x00 }, { 1, 0xff, 0xe4 } },
    { WVM_UNUSED_6E2, { 2, 0xe5, 0x00 }, { 1, 0xff, 0xe5 } },
    { WVM_UNUSED_6E3, { 2, 0xe6, 0x00 }, { 1, 0xff, 0xe6 } },
    { WVM_UNUSED_6E4, { 2, 0xe7, 0x00 }, { 1, 0xff, 0xe7 } },
    { WVM_UNUSED_6E5, { 2, 0xe8, 0x00 }, { 1, 0xff, 0xe8 } },
    { WVM_UNUSED_6E6, { 2, 0xe9, 0x00 }, { 1, 0xff, 0xe9 } },
    { WVM_UNUSED_6E7, { 2, 0xea, 0x00 }, { 1, 0xff, 0xea } },
    { WVM_UNUSED_6E8, { 2, 0xeb, 0x00 }, { 1, 0xff, 0xeb } },
    { WVM_UNUSED_6E9, { 2, 0xec, 0x00 }, { 1, 0xff, 0xec } },
    { WVM_UNUSED_6EA, { 2, 0xed, 0x00 }, { 1, 0xff, 0xed } },
    { WVM_UNUSED_6EB, { 2, 0xee, 0x00 }, { 1, 0xff, 0xee } },
    { WVM_UNUSED_6EC, { 2, 0xef, 0x00 }, { 1, 0xff, 0xef } },
    { WVM_UNUSED_6ED, { 2, 0xf0, 0x00 }, { 1, 0xff, 0xf0 } },
    { WVM_UNUSED_6EE, { 2, 0xf1, 0x00 }, { 1, 0xff, 0xf1 } },
    { WVM_UNUSED_6EF, { 2, 0xf2, 0x00 }, { 1, 0xff, 0xf2 } },
    { WVM_UNUSED_6F0, { 2, 0xf3, 0x00 }, { 1, 0xff, 0xf3 } },
    { WVM_UNUSED_6F1, { 2, 0xf4, 0x00 }, { 1, 0xff, 0xf4 } },
    { WVM_UNUSED_6F2, { 2, 0xf5, 0x00 }, { 1, 0xff, 0xf5 } },
    { WVM_UNUSED_6F3, { 2, 0xf6, 0x00 }, { 1, 0xff, 0xf6 } },
    { WVM_UNUSED_6F4, { 2, 0xf7, 0x00 }, { 1, 0xff, 0xf7 } },
    { WVM_PREFIX7, { 2, 0xf8, 0x00 }, { 1, 0xff, 0xf8 } },
    { WVM_PREFIX6, { 2, 0xf9, 0x00 }, { 1, 0xff, 0xf9 } },
    { WVM_PREFIX5, { 2, 0xfa, 0x00 }, { 1, 0xff, 0xfa } },
    { WVM_PREFIX4, { 2, 0xfb, 0x00 }, { 1, 0xff, 0xfb } },
    { WVM_PREFIX3, { 2, 0xfc, 0x00 }, { 1, 0xff, 0xfc } },
    { WVM_PREFIX2, { 2, 0xfd, 0x00 }, { 1, 0xff, 0xfd } },
    { WVM_PREFIX1, { 2, 0xfe, 0x00 }, { 1, 0xff, 0xfe } },
    { WVM_PREFIXREF, { 2, 0xff, 0x00 }, { 1, 0xff, 0xff } },
    { WVM_ARGLIST, { 2, 0x00, 0x01 }, { 2, 0xfe, 0x00 } },
    { WVM_CEQ, { 2, 0x01, 0x01 }, { 2, 0xfe, 0x01 } },
    { WVM_CGT, { 2, 0x02, 0x01 }, { 2, 0xfe, 0x02 } },
    { WVM_CGT_UN, { 2, 0x03, 0x01 }, { 2, 0xfe, 0x03 } },
    { WVM_CLT, { 2, 0x04, 0x01 }, { 2, 0xfe, 0x04 } },
    { WVM_CLT_UN, { 2, 0x05, 0x01 }, { 2, 0xfe, 0x05 } },
    { WVM_LDFTN, { 2, 0x06, 0x01 }, { 2, 0xfe, 0x06 } },
    { WVM_LDVIRTFTN, { 2, 0x07, 0x01 }, { 2, 0xfe, 0x07 } },
    { WVM_UNUSED_6FC, { 2, 0x08, 0x01 }, { 2, 0xfe, 0x08 } },
    { WVM_LDARG, { 2, 0x09, 0x01 }, { 2, 0xfe, 0x09 } },
    { WVM_LDARGA, { 2, 0x0a, 0x01 }, { 2, 0xfe, 0x0a } },
    { WVM_STARG, { 2, 0x0b, 0x01 }, { 2, 0xfe, 0x0b } },
    { WVM_LDLOC, { 2, 0x0c, 0x01 }, { 2, 0xfe, 0x0c } },
    { WVM_LDLOCA, { 2, 0x0d, 0x01 }, { 2, 0xfe, 0x0d } },
    { WVM_STLOC, { 2, 0x0e, 0x01 }, { 2, 0xfe, 0x0e } },
    { WVM_LOCALLOC, { 2, 0x0f, 0x01 }, { 2, 0xfe, 0x0f } },
    { WVM_UNUSED_6FD, { 2, 0x10, 0x01 }, { 2, 0xfe, 0x10 } },
    { WVM_ENDFILTER, { 2, 0x11, 0x01 }, { 2, 0xfe, 0x11 } },
    { WVM_UNALIGNED, { 2, 0x12, 0x01 }, { 2, 0xfe, 0x12 } },
    { WVM_VOLATILE, { 2, 0x13, 0x01 }, { 2, 0xfe, 0x13 } },
    { WVM_TAILCALL, { 2, 0x14, 0x01 }, { 2, 0xfe, 0x14 } },
    { WVM_INITOBJ, { 2, 0x15, 0x01 }, { 2, 0xfe, 0x15 } },
    { WVM_CONSTRAINED, { 2, 0x16, 0x01 }, { 2, 0xfe, 0x16 } },
    { WVM_CPBLK, { 2, 0x17, 0x01 }, { 2, 0xfe, 0x17 } },
    { WVM_INITBLK, { 2, 0x18, 0x01 }, { 2, 0xfe, 0x18 } },
    { WVM_UNUSED_709, { 2, 0x19, 0x01 }, { 2, 0xfe, 0x19 } },
    { WVM_RETHROW, { 2, 0x1a, 0x01 }, { 2, 0xfe, 0x1a } },
    { WVM_UNUSED_6F7, { 2, 0x1b, 0x01 }, { 2, 0xfe, 0x1b } },
    { WVM_SIZEOF, { 2, 0x1c, 0x01 }, { 2, 0xfe, 0x1c } },
    { WVM_REFANYTYPE, { 2, 0x1d, 0x01 }, { 2, 0xfe, 0x1d } },
    { WVM_READONLY, { 2, 0x1e, 0x01 }, { 2, 0xfe, 0x1e } },
    { WVM_UNUSED_6F9, { 2, 0x1f, 0x01 }, { 2, 0xfe, 0x1f } },
    { WVM_UNUSED_6FA, { 2, 0x20, 0x01 }, { 2, 0xfe, 0x20 } },
    { WVM_UNUSED_6FB, { 2, 0x21, 0x01 }, { 2, 0xfe, 0x21 } },
    { WVM_UNUSED_70A, { 2, 0x22, 0x01 }, { 2, 0xfe, 0x22 } },
    { WVM_ILLEGAL, { 2, 0x23, 0x01 }, { 0, 0x00, 0x00 } },
    { WVM_ENDMAC, { 2, 0x24, 0x01 }, { 0, 0x00, 0x00 } },
    { WVM_CODELABEL, { 2, 0x25, 0x01 }, { 0, 0x00, 0x00 } },
};

// @ 0x10005200 data
const tagSHOPENTRY g_10005200[] = {
    { WVM_LDC_I_0, 0 },
    { WVM_LDC_I_1, 1 },
    { WVM_LDC_I_2, 2 },
    { WVM_LDC_I_3, 3 },
    { WVM_LDC_I_4, 4 },
    { WVM_LDC_I_5, 5 },
    { WVM_LDC_I_6, 6 },
    { WVM_LDC_I_7, 7 },
    { WVM_LDC_I_8, 8 },
    { WVM_LDC_I_M1, -1 },
    { WVM_FIRSTWVM, 0 },
};

// @ 0x10005258 data
const tagSHOPENTRY g_10005258[] = {
    { WVM_STLOC_0, 0 },
    { WVM_STLOC_1, 1 },
    { WVM_STLOC_2, 2 },
    { WVM_STLOC_3, 3 },
    { WVM_FIRSTWVM, 0 },
};

// @ 0x10005280 data
const tagSHOPENTRY g_10005280[] = {
    { WVM_LDARG_0, 0 },
    { WVM_LDARG_1, 1 },
    { WVM_LDARG_2, 2 },
    { WVM_LDARG_3, 3 },
    { WVM_FIRSTWVM, 0 },
};

// @ 0x100052a8 data
const tagSHOPENTRY g_100052a8[] = {
    { WVM_LDLOC_0, 0 },
    { WVM_LDLOC_1, 1 },
    { WVM_LDLOC_2, 2 },
    { WVM_LDLOC_3, 3 },
    { WVM_FIRSTWVM, 0 },
};

// @ 0x100052d0 data
const tagSHOPMAP WvmShortOpcodeMap[] = {
    { WVM_LDLOC, WVM_LDLOC_S, g_100052a8 },
    { WVM_STLOC, WVM_STLOC_S, g_10005258 },
    { WVM_LDARG, WVM_LDARG_S, g_10005280 },
    { WVM_STARG, WVM_STARG_S, 0 },
    { WVM_LDC_I4, WVM_LDC_I4_S, g_10005200 },
    { WVM_LDLOCA, WVM_LDLOCA_S, 0 },
    { WVM_LDARGA, WVM_LDARGA_S, 0 },
    { WVM_BR, WVM_BR_S, 0 },
    { WVM_BRFALSE, WVM_BRFALSE_S, 0 },
    { WVM_BRTRUE, WVM_BRTRUE_S, 0 },
    { WVM_BEQ, WVM_BEQ_S, 0 },
    { WVM_BGE, WVM_BGE_S, 0 },
    { WVM_BGT, WVM_BGT_S, 0 },
    { WVM_BLE, WVM_BLE_S, 0 },
    { WVM_BLT, WVM_BLT_S, 0 },
    { WVM_BNE_UN, WVM_BNE_UN_S, 0 },
    { WVM_BGE_UN, WVM_BGE_UN_S, 0 },
    { WVM_BGT_UN, WVM_BGT_UN_S, 0 },
    { WVM_BLE_UN, WVM_BLE_UN_S, 0 },
    { WVM_BLT_UN, WVM_BLT_UN_S, 0 },
    { WVM_ANN_REF, WVM_ANN_REF_S, 0 },
    { WVM_FIRSTWVM, WVM_FIRSTWVM, 0 },
};
