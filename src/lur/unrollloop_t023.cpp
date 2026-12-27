// Dispatch over loop kinds in the loop unroller (lur.obj).
#include "lur.h"
#include "context.h"

int __fastcall LurUnrollDoLoop(tagLOOP *loop, tagLUR *lur, tagFUNC *func);
void __fastcall LurFreeModifiedList(tagLOOP *loop);
void __fastcall InterfInfoFixupProcessLoop(tagLOOP *loop);
void __fastcall LurUnrollReduction(tagFUNC *func, tagLOOP *loop);
int __fastcall LurTransformDoLoopWithOneIfIteration(tagLOOP *loop);
void __fastcall LurUnrollWhileLoop(tagLOOP *loop, tagLUR *lur, tagFUNC *func);
int __fastcall LurUnrollDoWhileLoop(tagLOOP *loop, tagFUNC *func);

struct LurKind { int kind; };

// @ 0x1015b780 forced 0,1,2,3,4,5,6,7,8,18,20,22,16,17,14,19,21,10,11,9/12,13,15; prio loop first
int __fastcall LurUnrollLoop(tagFUNC *func, tagLOOP *loop)
{
    int result = 0;
    if (loop->nested || !loop->lur)
        return 0;
    int kind = ((LurKind *)loop->lur)->kind;
    if (kind != 7) {
        switch (kind) {
        case 1:
            result = LurUnrollDoLoop(loop, loop->lur, func);
            break;
        case 2:
            if (tlsContext.tls_efa0) {
                LurUnrollWhileLoop(loop, loop->lur, func);
                result = 1;
            }
            break;
        case 3:
            if (tlsContext.tls_ef90)
                LurUnrollDoWhileLoop(loop, func);
            break;
        case 4:
            if (tlsContext.tls_ef98)
                LurUnrollReduction(func, loop);
            break;
        case 5:
            result = 0;
            break;
        case 6:
            result = LurTransformDoLoopWithOneIfIteration(loop);
            break;
        default:
            break;
        }
    }
    LurFreeModifiedList(loop);
    if (result)
        InterfInfoFixupProcessLoop(loop);
    return result;
}
