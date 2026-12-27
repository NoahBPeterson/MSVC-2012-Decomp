// One-word global initialisers from misc.obj: each stores one word to the
// global it names. The functions carry their addresses.
#include "startup.h"

struct FloatEntry;
struct tagSYMLIST;

struct tagSYMBOL;
extern rwlock *global_symtab_lock;
class InitSSEConstantNegDoubleMask256 {};
class InitSSEConstantNegFloatMask256 {};
class InitSSEConstantNegDoubleMask {};
class InitSSEConstantNegFloatMask {};
class InitSSEConstantAbsDoubleMask256 {};
class InitSSEConstantAbsDoubleMask {};
class InitSSEConstantAbsFloatMask256 {};
class InitSSEConstantAbsFloatMask {};
class InitSSEConstantAllOnesMask256 {};
class InitSSEConstantAllOnesMask {};
class InitSSEConstantConvertUInt32Table {};
union tagXMMVALTYPE;
union tagYMMVALTYPE;
template <class T> struct VectorEntry;
extern InterlockedCounter<__int64> totalNumberOfFunc;
extern InterlockedCounter<__int64> totalNumberOfMnFunc;

// @ 0x10284110 exact
AccessControlled<unsigned short *, ValidateNoWorkerWrite> g_103e80f0;

// @ 0x10284120 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e80fc;

// @ 0x10284130 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e80f8;

// @ 0x10284140 exact
AccessControlled<unsigned short *, ValidateNoWorkerWrite> g_103e80f4;

// @ 0x10284150 exact
AccessControlled<unsigned, ValidateNoWorkerWrite> DataSortHigh(0xffffffff);

// @ 0x10284160 exact
AccessControlled<unsigned, ValidateNoWorkerWrite> DataSortLow;

// @ 0x10284170 exact
AccessControlled<int, ValidateNoWorkerWrite> DbAV;

// @ 0x10284180 exact
AccessControlled<int, ValidateNoWorkerWrite> DbDivByZero;

// @ 0x10284190 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e811c;

// @ 0x102841a0 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e8118;

// @ 0x102841b0 exact
AccessControlled<int, ValidateNoWorkerWrite> DbStackO;

// @ 0x102841c0 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e8104;

// @ 0x102841d0 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e8108;

// @ 0x102841e0 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e80cc;

// @ 0x102841f0 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e8080;

// @ 0x10284200 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e807c;

// @ 0x10284210 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e815c;

// @ 0x10284220 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e8084;

// @ 0x10284230 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e80b4;

// @ 0x10284240 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e80a8;

// @ 0x10284250 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e8154;

// @ 0x10284260 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e80ac;

// @ 0x10284270 exact
AccessControlled<int, ValidateNoWorkerWrite> FPogoCodeCoverage;

// @ 0x10284280 exact
AccessControlled<int, ValidateNoWorkerWrite> FPogoDiagnose;

// @ 0x10284290 exact
AccessControlled<int, ValidateNoWorkerWrite> FPogoKmode;

// @ 0x102842a0 exact
AccessControlled<int, ValidateNoWorkerWrite> FPogoNoDllMainCallback;

// @ 0x102842b0 exact
AccessControlled<int, ValidateNoWorkerWrite> FPogoNoShare;

// @ 0x102842c0 exact
AccessControlled<int, ValidateNoWorkerWrite> FPogoNotOptEditedFunc;

// @ 0x102842d0 exact
AccessControlled<int, ValidateNoWorkerWrite> FPogoNtoskrnl;

// @ 0x102842e0 exact
AccessControlled<int, ValidateNoWorkerWrite> FPogoOptDeadFunc;

// @ 0x102842f0 exact
AccessControlled<int, ValidateNoWorkerWrite> FPogoRelax;

// @ 0x10284300 exact
AccessControlled<int, ValidateNoWorkerWrite> FPogoSafeMode;

// @ 0x10284310 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e8124;

// @ 0x10284320 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e8120;

// @ 0x10284330 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e8074;

// @ 0x10284340 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e80c0;

// @ 0x10284350 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e8070;

// @ 0x10284360 exact
AccessControlled<FloatEntry *, ValidateNoWorkerWrite> g_103e8008;

// @ 0x10284370 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e8078;

// @ 0x10284380 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e8158;

// @ 0x10284390 exact
AccessControlled<int, ValidateNoWorkerWrite> InitialAppDomain;

// @ 0x102843a0 exact
AccessControlled<int, ValidateNoWorkerWrite> MSILDebug;

// @ 0x102843b0 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e812c;

// @ 0x102843c0 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e8128;

// @ 0x102843d0 exact
AccessControlled<unsigned short *, ValidateNoWorkerWrite> g_103e80ec;

// @ 0x102843e0 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e80a4(1);

// @ 0x102843f0 exact
AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> MscInitializerDummyFuncSymbol;

// @ 0x10284400 exact
AccessControlled<tagSYMLIST *, ValidateNoWorkerWrite> g_103e8164;

// @ 0x10284410 exact
SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantNegDoubleMask256> MscSSENegDoubleMask256;

// @ 0x10284420 exact
SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantNegDoubleMask> MscSSENegDoubleMask;

// @ 0x10284430 exact
SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantNegFloatMask256> MscSSENegFloatMask256;

// @ 0x10284440 exact
SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantNegFloatMask> MscSSENegFloatMask;

// @ 0x10284450 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e80b8(1);

// @ 0x10284460 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e8088;

// @ 0x10284470 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e80c4;

// @ 0x10284480 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e8134;

// @ 0x10284490 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e8100;

// @ 0x102844a0 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e8148;

// @ 0x102844b0 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e80bc;

// @ 0x102844c0 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e80d8;

// @ 0x102844d0 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e80dc;

// @ 0x102844e0 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e809c;

// @ 0x102844f0 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e80a0;

// @ 0x10284500 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e8130;

// @ 0x10284510 exact
AccessControlled<unsigned short *, ValidateNoWorkerWrite> g_103e801c;

// @ 0x10284520 exact
AccessControlled<unsigned short *, ValidateNoWorkerWrite> g_103e8030;

// @ 0x10284530 exact
SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantAbsDoubleMask256> SSEAbsDoubleMask256;

// @ 0x10284540 exact
SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantAbsDoubleMask> SSEAbsDoubleMask;

// @ 0x10284550 exact
SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantAbsFloatMask256> SSEAbsFloatMask256;

// @ 0x10284560 exact
SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantAbsFloatMask> SSEAbsFloatMask;

// @ 0x10284570 exact
SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantAllOnesMask256> SSEAllOnesMask256;

// @ 0x10284580 exact
SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantAllOnesMask> SSEAllOnesMask;

// @ 0x10284590 exact
SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantConvertUInt32Table> SSEConvertUInt32Table;

// @ 0x102845a0 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e80d4;

// @ 0x102845b0 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e80d0;

// @ 0x102845c0 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e80c8;

// @ 0x102845d0 exact
TupleType g_103e8190(TY_9, 0);

// @ 0x102845e0 exact
TupleType g_103e819c(TY_FLOAT, 8);

// @ 0x102845f0 exact
TupleType g_103e8180(TY_NONE, 0);

// @ 0x10284600 exact
TupleType g_103e8174(TY_SIGNED, 2);

// @ 0x10284610 exact
TupleType g_103e8168(TY_SIGNED, 4);

// @ 0x10284620 exact
extern const TupleType g_103e8194; const TupleType g_103e8194(TY_SIGNED, 8);

// @ 0x10284630 exact
TupleType g_103e8178(TY_SIGNED, 1);

// @ 0x10284640 exact
TupleType g_103e8170(TY_POINTER, 8);

// @ 0x10284650 exact
TupleType g_103e817c(TY_UNSIGNED, 1);

// @ 0x10284660 exact
TupleType g_103e816c(TY_VOID, 0);

// @ 0x10284670 exact
extern const TupleType g_103e8198; const TupleType g_103e8198(TY_VECTOR_INT, 4);

// @ 0x10284680 exact
extern const TupleType g_103e8184; const TupleType g_103e8184(TY_VECTOR_FLOAT, 32);

// @ 0x10284690 exact
extern const TupleType g_103e8188; const TupleType g_103e8188(TY_VECTOR_DOUBLE, 32);

// @ 0x102846a0 exact
extern const TupleType g_103e818c; const TupleType g_103e818c(TY_VECTOR_INT, 32);

// @ 0x102846b0 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e808c;

// @ 0x102846c0 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e8098;

// @ 0x102846d0 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e8090;

// @ 0x102846e0 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e8094;

// @ 0x102846f0 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e80e4;

// @ 0x10284700 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e80e8(1);

// @ 0x10284710 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e80e0;

// @ 0x10284720 exact
AccessControlled<unsigned short *, ValidateNoWorkerWrite> g_103e8034;

// @ 0x10284730 exact
AccessControlled<VectorEntry<tagXMMVALTYPE> *, ValidateNoWorkerWrite> g_103e800c;

// @ 0x10284740 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e8010;

// @ 0x10284750 exact
AccessControlled<VectorEntry<tagYMMVALTYPE> *, ValidateNoWorkerWrite> g_103e8014;

// @ 0x10284760 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e8018;

// @ 0x10284770 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e80b0(6);

// @ 0x10284780 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e814c;

// @ 0x10284790 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e8150;

// @ 0x102847a0 exact
AccessControlled<unsigned short *, ValidateNoWorkerWrite> g_103e8038;

// @ 0x102847b0 exact
AccessControlled<unsigned short *, ValidateNoWorkerWrite> g_103e803c;

// @ 0x102847c0 exact
AccessControlled<unsigned short *, ValidateNoWorkerWrite> g_103e8044;

// @ 0x102847d0 exact
AccessControlled<unsigned short *, ValidateNoWorkerWrite> g_103e8040;

// @ 0x102847e0 exact
void sub_102847e0()
{
    // The __int64 counter is cleared one word at a time.
    ((volatile int *)&totalNumberOfFunc.value)[0] = 0;
    ((volatile int *)&totalNumberOfFunc.value)[1] = 0;
}

// @ 0x10284800 exact
void sub_10284800()
{
    // The __int64 counter is cleared one word at a time.
    ((volatile int *)&totalNumberOfMnFunc.value)[0] = 0;
    ((volatile int *)&totalNumberOfMnFunc.value)[1] = 0;
}
