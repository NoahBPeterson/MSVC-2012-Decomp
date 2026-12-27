// Further lowerw.obj helpers. Best-effort source with notes where codegen differs.
#include "fleet/lowerw_s007.h"
#include <string.h>
#include <malloc.h>

extern "C" void __fastcall WvmLoStatement(tagFUNC *, Tuple *);
extern "C" Tuple *__fastcall WvmMakeInstr(int, void *, void *);
extern "C" void __fastcall WvmEmitVerifiableByrefError(const unsigned short *, int);
extern "C" Tuple *__fastcall FindUse(Tuple *, void *);
extern "C" void __fastcall RemoveSrc(Tuple *, Tuple *);
extern "C" void __fastcall RemoveDst(Tuple *, Tuple *);
extern "C" tagCORSIG *__fastcall WvmGetTypeSigSrc(Tuple *);
extern "C" char *__cdecl __NMSG_TEXT(int);
extern "C" void __fastcall assert(int, void *);
extern "C" int __fastcall GetIndex();
extern "C" void __fastcall Insert(Tuple *, Tuple *);
extern "C" void __fastcall Remove(Tuple *);
extern "C" void __fastcall SymMakeTmpReg(void *);
extern "C" void __fastcall ReplaceSrc(Tuple *, Tuple *, Tuple *);
extern "C" void __fastcall Volatilize(Tuple *);
extern "C" void *__fastcall MakeTmpVar(void *);
extern "C" void __fastcall MakeUnary(int, void *, void *, void *);
extern "C" void __fastcall MakeIntConst(int, void *, void *, void *);
extern "C" void __fastcall FgBuildFlowGraphMinimal(tagFUNC *);
extern "C" void __fastcall BitSetInit(void *, int);
extern "C" tagSYMBOL *__fastcall newsym(int);
extern "C" int __fastcall newkey();
extern "C" void __fastcall SSSetKey(tagSYMBOL *, int);
extern "C" char *__fastcall pstrdup(char *, int);
extern "C" void __fastcall SsrTryAddEntryPredefinedInfo(tagSYMBOL *);
extern "C" void *__fastcall FindSrcSym(Tuple *);
extern "C" void __fastcall WvmMakeUnary(int, void *, void *, void *);
extern "C" void __fastcall WvmMakeIntConst(int, void *, void *, void *);
extern "C" int __fastcall WvmMapCondcodeToOpcode(Tuple *, unsigned short);
extern "C" int __fastcall MapOpcode(int);

extern "C" void *g_103fa0c8, *g_103f9f08, *g_103f9f48, *g_103f9f88, *g_103f9fc8;
extern "C" int g_103fa10c;
extern "C" unsigned char g_102e7688[];
extern "C" void *g_103f99c4, *g_103fa120, *g_103fa124, *g_103fa128;
extern "C" void *g_103fa118, *g_103fa11c, *g_103fa114, *g_103fa110;
extern "C" void *g_1003ac88, *g_1003adf8, *g_1003ae34;
extern "C" int tls_index;
extern "C" Tuple *g_103f9db8[], *g_103f9e60[];

enum STATETYPE { ST_NONE = 0, ST_BYREF = 1, ST_BAD = 2 };

struct tagSYM {
    char field_0[4];
    void *field_4;
    char field_8[0x18];
    unsigned flags_20;
};

struct tagSYMBOL {
    char field_0[4];
    tagSYMBOL *field_4;
    char field_8[0x18];
    unsigned flags_20;
};

struct tagBV {
    unsigned bits[8];
};

// Tuple fields accessed by WvmLoCorrectCBranch.
struct CBranchTuple {
    char pad0[8];
    int opcode;             // +0x08
    char pad1[3];
    unsigned char flags;    // +0x0f
    char pad2[0x34];
    unsigned short cond;    // +0x44
};

struct tagCORSIG {
    int length;
    unsigned char data[1];
};

// @ 0x101f2c10 exact
int __fastcall WvmCorsigsAreSame(tagCORSIG *a, tagCORSIG *b)
{
    if (!a && !b)
        return 1;
    if (!a || !b)
        return 0;
    unsigned n = a->length;
    if (n != (unsigned)b->length)
        return 0;
    unsigned char *pa = a->data;
    unsigned char *pb = b->data;
    for (unsigned i = 0; i < n; ++i) {
        if (pa[i] != pb[i])
            return 0;
    }
    return 1;
}

void __fastcall WvmLoOvConvert(Tuple *t);

void __fastcall WvmLoCorrectCBranch(Tuple *t);

void __fastcall WvmReplaceIntrinsic(Tuple *t, Tuple *sym);

tagSYMBOL *__fastcall WvmLoVaIntrinConvertName(tagSYMBOL *s);

tagSYMBOL *__fastcall WvmLoGetFuncDescrSym(tagSYMBOL *sym, unsigned char flag);

void __fastcall WvmLowerSymToTmp(Tuple *t, tagSYM *sym);

void __fastcall WvmLoOvCheck(tagFUNC *func, Tuple *t);

void __fastcall WvmLowerSrcIndir(Tuple *t, Tuple *src, int flag);

Tuple *__fastcall WvmChangeToSystemMath(Tuple *t, const unsigned short *name, int a, int b, int c, char *d);

Tuple *__fastcall WvmChangeToInterlocked(Tuple *t, const unsigned short *name, int flag, CorElementType et);

void __fastcall WvmLoPopState(tagFUNC *func, Tuple *t);

STATETYPE __fastcall WvmProcessFindDef(Tuple *t, int state);

STATETYPE __fastcall WvmCheckGeneratingInstruction(Tuple *t, int state);

Tuple *__fastcall WvmGenerateRotate(Tuple *t, Tuple *a, Tuple *b, int count);

void __fastcall WvmStackAllocByRefReturnValues(tagFUNC *func);

void __fastcall WvmLoQuestion(tagFUNC *func, Tuple *t);

void __fastcall WvmCanonLiveness(tagFUNC *func, tagBV *bv);

unsigned char __fastcall WvmTypeIsSmallMbEquivBase(TupleType type, tagSYM *sym);
