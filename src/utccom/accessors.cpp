// Accessors and refcounting on the COM wrappers (utccom.obj).
#include "coffobject.h"
#include "utccom.h"

extern "C" void __stdcall AbortCompilerPass(int);

// @ 0x10224870 exact
long __stdcall CC2::XObjHandler6::OnCtrlC() { AbortCompilerPass(0); return 0; }

// @ 0x10224540 exact
long __stdcall CC2::XObjFile2::FNative(int *p) { volatile int *q = p; *q = 0; return 0; }

// The linker keeps one copy of these three and FNative.
long CC2::XObjFile2::Characteristics(unsigned long *p) { volatile unsigned long *q = p; *q = 0; return 0; }
long CC2::XCOFFObj::FImportObj(int *p) { volatile int *q = p; *q = 0; return 0; }
long CObjectContrib::XObjectContrib::CLineNo(unsigned long *p) { volatile unsigned long *q = p; *q = 0; return 0; }

// @ 0x102246b0 exact
long __stdcall CC2::XObjFile2::Machine(unsigned short *p) { *p = 0x8664; return 0; }

// @ 0x10224620 exact
long __stdcall CObjectContrib::XObjectContrib::ISection(unsigned long *p)
{
    *p = OWNER(CObjectContrib, contribution)->section->index;
    return 0;
}
