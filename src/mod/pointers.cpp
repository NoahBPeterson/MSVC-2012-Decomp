// Repoint the pointers kept in a module after the image has moved.
#include "mod.h"
#include "context.h"

// Each of the seven IL buffers keeps its start (0x260 + 12 * i) and a current position (0x25c + 12 * i); the new
// start is the module's buffer pointer (0x234 + 4 * i) moved by delta, and the position moves with the start.
// The fifth and sixth buffers are written in the other order in all three steps, as the original does.
// @ 0x101d78a0 exact
void ModRepointILPtrs(unsigned long delta)
{
    tagMOD *mod = tlsContext.module;
    int old0 = mod->field_260;
    int old1 = mod->field_26c;
    int old2 = mod->field_278;
    int old3 = mod->field_284;
    int old5 = mod->field_29c;
    int old4 = mod->field_290;
    int old6 = mod->field_2a8;

    mod->field_260 = mod->field_234 + delta;
    mod->field_26c = mod->field_238 + delta;
    mod->field_278 = mod->field_23c + delta;
    mod->field_284 = mod->field_240 + delta;
    mod->field_29c = mod->field_248 + delta;
    mod->field_290 = mod->field_244 + delta;
    mod->field_2a8 = mod->field_24c + delta;

    mod->field_25c += mod->field_260 - old0;
    mod->field_268 += mod->field_26c - old1;
    mod->field_274 += mod->field_278 - old2;
    mod->field_280 += mod->field_284 - old3;
    mod->field_298 += mod->field_29c - old5;
    mod->field_28c += mod->field_290 - old4;
    mod->field_2a4 += mod->field_2a8 - old6;
    mod->field_230 = delta;
}
