// Remaining lowerw.obj functions. Best-effort source with notes where codegen still differs.
#include "fleet/lowerw_s007.h"
#include <string.h>

extern "C" void __fastcall WvmLoStatement(tagFUNC *, Tuple *);
extern "C" void __fastcall WvmLoMoveOpcode(tagFUNC *, Tuple *);
extern "C" void __fastcall WvmCheckGeneratingInstruction(Tuple *, int);
extern "C" void __fastcall WvmEmitVerifiableByrefError(const unsigned short *, int);
extern "C" Tuple *__fastcall FindUse(Tuple *, void *);
extern "C" void __fastcall RemoveSrc(Tuple *, Tuple *);
extern "C" void __fastcall RemoveDst(Tuple *, Tuple *);
extern "C" Tuple *__fastcall WvmGetTypeSigSrc(Tuple *);

extern "C" char *__cdecl __NMSG_TEXT(int);
extern "C" void __fastcall assert(int, void *);
extern "C" void __fastcall newsym(int);
extern "C" int __fastcall newkey();
extern "C" void __fastcall SSSetKey(void *, int);
extern "C" char *__fastcall pstrdup(char *, int);
extern "C" void __fastcall SsrTryAddEntryPredefinedInfo(void *);
extern "C" void *__fastcall FgBuildFlowGraphMinimal(tagFUNC *);
extern "C" void __fastcall FindPrevOpcode(Tuple *, int);
extern "C" Tuple *__fastcall FindPrev(Tuple *, int);
extern "C" void *__fastcall SehGetScopeGotoLabel(void *, int, int);
extern "C" void __fastcall Remove(Tuple *);
extern "C" int __fastcall QuerySideEffectHelper(Tuple *, int);
void __fastcall WvmLowerSrcToTmp(Tuple *, Tuple *);
extern "C" Tuple *__fastcall WvmMakeInstr(int, void *, void *);

extern "C" int g_103fa10c;
extern "C" void *g_103f99c4;
extern "C" void *g_103fa120, *g_103fa124, *g_103fa128, *g_103fa118, *g_103fa11c, *g_103fa114, *g_103fa110;
extern "C" void *g_1003ac88, *g_1003adf8, *g_1003ae34, *g_102e7688;
extern "C" int tls_index;

// A state-machine result code.
enum STATETYPE { ST_NONE = 0, ST_BYREF = 1, ST_BAD = 2 };

struct FlowNode {
    void *field_0;
    FlowNode *field_4;
    void *field_8;
    void *field_c;
    unsigned flags_18;
    void *field_1c;
    void *field_20;
};

// @ 0x101f3b50 exact
void __fastcall WvmLowerSrcsToTmps(Tuple *t)
{
    switch (t->opcode) {
    case 0x50d:
    case 0x50f:
    case 0x510:
    case 0x514:
    case 0x515:
    case 0x516:
    case 0x517:
    case 0x51d:                                     // operations with one source
        WvmLowerSrcToTmp(t, t->src);
        break;
    case 0x52c:
    case 0x52d:
    case 0x52e:
    case 0x530:
    case 0x531:
    case 0x532:
    case 0x533:
    case 0x534:
    case 0x535:
    case 0x537:
    case 0x53d:
    case 0x53f:
    case 0x540:
    case 0x541:
    case 0x542:
    case 0x543:
    case 0x544:                                     // with two
        WvmLowerSrcToTmp(t, t->src);
        WvmLowerSrcToTmp(t, t->src->next);
        break;
    }
}
