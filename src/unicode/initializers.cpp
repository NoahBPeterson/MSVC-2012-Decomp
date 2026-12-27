// The four global initialisers from unicode.obj: the cached answers of IsStdoutConsole and IsStderrConsole. Neither the
// functions nor their globals have public names, so both carry their addresses. The globals are volatile: /O1 would
// store a plain zero with a shorter "and", the original has a mov.
#include "startup.h"

// @ 0x10295020 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103f3890;

// @ 0x10295030 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103f3898;

// @ 0x10295040 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103f3894;

// @ 0x10295050 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103f389c;
