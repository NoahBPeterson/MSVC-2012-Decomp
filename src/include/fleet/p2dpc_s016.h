// src/p2dpc/p2dpc.h as fleet session s016 has it; files written against that version build with this one
// Shared declarations for the p2dpc.obj functions: the DPC emitter, its text buffer and the helpers it calls.
#pragma once
#include "fleet/tuple_s016.h"
#include "pool.h"
#include <vector>

enum BASE_TYPE_ID_TYPE { BT_VOID = 0, BT_FLOAT, BT_INT, BT_UINT, BT_BOOL, BT_DOUBLE };

struct __declspec(align(8)) ptrInfo { char pad[8]; ptrInfo(); ptrInfo(const ptrInfo &); };
struct tagSYM {
    char pad_0[0xc];
    Tuple *name;                               // 0xc
    char pad_10[0x10];
    unsigned long bv;                          // 0x20
    int field_24;                              // 0x24
    int size;                                  // 0x28
    char pad_2c[0x2c];
    void *field_54;                            // 0x58
};

// Strings / constants with no public name, identified by their address.

struct callStubInfo;

class DPCCodeEmitter {
public:
    class TextBuffer {
    public:
        template <class T> void Append(T v); // ??$Append@...@TextBuffer@DPCCodeEmitter@@QAEX...
        void Format(const char *fmt, ...);             // ?Format@TextBuffer (0x1022d2c0)
        void NewLine();                        // ?NewLine@TextBuffer@DPCCodeEmitter@@QAEXXZ (0x10235350)
        const char *GetCString();              // ?GetCString@TextBuffer@DPCCodeEmitter@@QAEPBDXZ (0x10233c70)
    };

    char pad_0[0xc];
    Tuple *current;                            // 0xc: the tuple being emitted
    char pad_10[4];
    callStubInfo *state;                           // 0x14
    TextBuffer text;                           // 0x18
    char pad_19[0xaf];                         // to 0xc8
    unsigned c8;                               // 0xc8
    unsigned cc;                               // 0xcc
    unsigned short d0;                         // 0xd0
    char pad_d2[2];
    unsigned d4;                               // 0xd4
    void *loopState;                           // 0xd8 (0xdc in the derived virtual class)
    char pad_e0[0x14];
    int field_f0;                              // 0xf0
    char pad_f4[8];
    void *fc;                                  // 0x100

protected:
    void GenArrayUse(Tuple *t, unsigned count, int isSigned); // 0x1022d3c0
    void GenBaseType(BASE_TYPE_ID_TYPE type);  // 0x1022d420
    void GenBaseTypeReinterpreter(BASE_TYPE_ID_TYPE type); // 0x1022d470
    void GenShortVectorType(BASE_TYPE_ID_TYPE type, unsigned count);
    void GenDoubleUse(Tuple *t, int isSigned); // 0x1022f9c0
    int GenMemResourceNameToTmp(unsigned int a, const ptrInfo &pi); // 0x10231410
    template <int N> void GenMemoryOp(unsigned int a, const ptrInfo &pi, Tuple *t, unsigned b, unsigned c,
                                      BASE_TYPE_ID_TYPE type, unsigned d);
    void SetCurrentTuple(Tuple *t);
    void GenLvalue(Tuple *t);                  // 0x10230d10
    void GenVarDecl(Tuple *t, int a);          // 0x102337c0
    void GenVarUse(Tuple *t, int a, int b, int c); // 0x102337f0
    void GenDwordOffset(Tuple *t, unsigned off); // 0x1022fa50
    void GenOffset(Tuple *t, unsigned off);    // 0x102316e0
    void GenSymName(tagSYM *s, int a);         // 0x10232c30
    int GenAssignmentOperator(Tuple *t);       // 0x1022d3e0
    int GenDstOprReinterpreter(Tuple *t);      // 0x1022f9f0
    void GenReinterpreter(Tuple *t);           // 0x10232690
    static unsigned GetSymHLSLSize(void *s);   // 0x10234340
    static unsigned GetTupHLSLSize(Tuple *t);  // 0x10234360
    template <int N> int GenNoOp(unsigned int a, const ptrInfo &pi, Tuple *t, unsigned int b,
                                 BASE_TYPE_ID_TYPE type, unsigned int c);
    static int UseArray(unsigned int a, const ptrInfo &pi); // 0x102343f0-ish
    static int UseDwordType(void *p);
    void GenReadDword(void *p, unsigned int n);
    void GenReadDouble(void *p, unsigned int n);
    void GenReadMultibyte(void *p, unsigned int n);
    template <int N> void GenReadWrite(int a, unsigned int b, const ptrInfo &pi, Tuple *t);
};

struct callStubInfo {
    char pad[0x7c];
    std::vector<Tuple *, UTCPoolAllocator<7, Tuple *> > *disabledRules; // 0x7c
};
