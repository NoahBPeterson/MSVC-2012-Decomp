// The three sets of settings that the inliner decides by. InlSetConsts (consts.cpp) copies one of them into the thread's
// context: the first for managed code, the second for native code without a profile, the third for native code with one.
struct tagINLINECONSTS { int values[0x2f]; };

tagINLINECONSTS InlWvmConsts;
tagINLINECONSTS InlNativeByteConsts;
tagINLINECONSTS InlNativeConsts;
