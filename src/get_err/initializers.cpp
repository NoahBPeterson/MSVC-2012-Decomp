// The one-word global initialiser from get_err.obj. The function has no public name, so it carries its address.
// The global is volatile here because the original stores the zero with a plain mov: /O1 clears an ordinary 32-bit
// global with a shorter "and" (coffemit/initializers.cpp).
#include "startup.h"

// @ 0x102953b0 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103f989c;
