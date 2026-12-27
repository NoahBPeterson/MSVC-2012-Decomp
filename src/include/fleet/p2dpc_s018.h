// src/p2dpc/p2dpc.h as fleet session s018 wrote it; its files build with this one
// Layouts and declarations for the DPC/HLSL emitter in p2dpc.obj.
// Offsets are read off the code of 17.00.61030.  Members are declared with their public names so
// the compiler mangles calls exactly as they appear in c2.dll; the comparison resolves them by name.
#pragma once

class Tuple;
class TupleType;
enum BASE_TYPE_ID_TYPE;
struct tagSYM;
struct tagSYMLIST;
struct tagFUNC;
struct tagLOOP;
struct tagBLOCK;
struct TupleType;
struct ptrInfo;
struct TAddrOf;
struct tagSYMBOL;

// std::vector<Tuple *, UTCPoolAllocator<7, Tuple *> >: push_back is an exact public name.
template <int N, class T> class UTCPoolAllocator;
namespace std {
template <class T, class A> class vector { public: void push_back(T const &); };
}
struct VecOwner7 {
    char field_0[0x7c];
    std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > *vec;
};

class DPCCodeEmitter {
public:
    class TextBuffer {
    public:
        template <class T> void Append(T);
        void __cdecl Format(const char *, ...);
        void NewLine();
    };
    char field_0[0xc];
    Tuple *first;                                   // +0xc, pushed to the output vector
    void *symmap;                                   // +0x10, a std::map
    VecOwner7 *tupleVecOwner;                       // +0x14, its +0x7c is the vector
    TextBuffer text;                                // +0x18
    char field_19[0xd8 - 0x18 - 1];
    unsigned field_d8;
    unsigned field_dc;
    unsigned field_e0;
    unsigned field_e4;
    unsigned field_e8;
    unsigned field_ec;
    unsigned field_f0;

protected:
    void GenReadDouble(Tuple *, Tuple *);
    template <int N> void GenSizeCheck(Tuple *, unsigned, BASE_TYPE_ID_TYPE, unsigned);
    void GenVarUse(Tuple *, int, int, int);
    void GenDoubleUse(Tuple *, int);
    void GenOffset(Tuple *, unsigned);
    void GenMemResourceLoad(Tuple *, unsigned, int);
    void GenMemResourceStoreStart(Tuple *, unsigned, int);
    void GenMemResourceStoreComplete();
    void GenReinterpreter(Tuple *);
    void GenLvalue(Tuple *);
    void GenDefaultPrimType();
    void GenShortVectorType(int, unsigned);
    void GenSideEffectsForSym(tagSYM *);
    unsigned GenAssignmentOperator(Tuple *);
    void GenArrayUse(Tuple *, unsigned, int);
    unsigned GenMemResourceNameToTmp(unsigned, const ptrInfo &);
    __declspec(noinline) static int __fastcall UseDwordType(TupleType);
    static int __fastcall UseDwordType(Tuple *);
    static unsigned __fastcall GetTupHLSLSize(Tuple *);
    static unsigned __fastcall GetSymHLSLSize(tagSYM *);
    static unsigned __fastcall GetSymHLSLArraySize(tagSYM *);
    static int __fastcall UseArray(tagSYM *);
    static int __fastcall InLoopNest(tagLOOP *, tagBLOCK *);
};

// Unnamed helpers of p2dpc.obj (free functions, __fastcall).
extern "C" {
void __fastcall sub_102342d0();
void __fastcall sub_10234230(Tuple *, unsigned);
void __fastcall sub_10234380(void *, unsigned);
void __fastcall sub_102348a0(tagSYM *);
void __fastcall sub_102349c0(unsigned);
void __fastcall sub_10234970(unsigned);
void __fastcall sub_10234a20(tagSYM *);
void __fastcall sub_10235210(void *, void *, void *);
void __fastcall sub_10233c40(void *);
void __fastcall sub_10236600(void *);
void __fastcall sub_10236440(void *, unsigned);
void __fastcall sub_10236040(void *, unsigned);
void __fastcall sub_10236640(void *, void *);
void __fastcall sub_10236f60(void *, unsigned);
void __fastcall sub_1022c8a0(void *, void *);
void __fastcall SbvNextEx(void *, void *);
void __fastcall SbvTestBit(unsigned, unsigned);
void __fastcall SymFindEquiv(void *, void *, int, int, void *);
void __fastcall SymSetSyDef(void *);
void __fastcall GetAddrOf(void *, void *, void *);
void __fastcall SetAddrOf(void *, void *, void *, int);
}

// Global data and strings by address.
extern void *g_103fa598;
extern void *g_102e7684;
extern int tls_index;
