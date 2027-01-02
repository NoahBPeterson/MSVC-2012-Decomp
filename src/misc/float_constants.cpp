// The floating-point constants that the optimiser compares with and folds to. MscFltInit (mscfltinit.cpp) fills them in
// when the compiler starts, from their decimal text.
#include "real_constant.h"

s_realt Flmaxsignint64;         // 2 to the 63rd
s_realt Fltwopow64;             // 2 to the 64th
s_realt Flqnan;                 // a quiet NaN
s_realt Flnegzeropointfive;     // -0.5
s_realt Flnegone;
s_realt Flthree;
s_realt Fltwo;
s_realt Flone;
s_realt Flnegzero;
