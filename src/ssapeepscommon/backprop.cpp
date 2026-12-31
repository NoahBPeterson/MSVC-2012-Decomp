#include "tuple.h"

typedef Tuple *(__fastcall *StepFn)(Tuple *, Tuple *, Tuple *);
int __fastcall ItfUseOrDefInRange(Tuple *, Tuple *, Tuple *, Tuple *);
int __fastcall PpCanPropagateBackwardStep(Tuple *, StepFn);
