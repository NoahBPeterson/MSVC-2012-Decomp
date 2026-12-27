// @ 0x102296f0 exact
// std::_Bt_state_t is the backtracking state of std::regex: the current iterator plus the group-valid bitmap.
// Its copy constructor copies _Cur and delegates the bitmap to vector<bool>'s copy constructor.
// The original's containers told their base class that iterators are out of date, which these headers do only for debugging.
// The rest of the program is not made for debugging, so its library has nothing to report an error with.
#define _DEBUG 1
#define _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH
#define _ALLOW_RUNTIME_LIBRARY_MISMATCH
#pragma comment(linker, "/alternatename:__imp_?_Debug_message@std@@YAXPB_W0I@Z=__imp__abort")
#pragma comment(linker, "/alternatename:__imp___CrtDbgReportW=__imp__abort")
#include <new>
#include <regex>

void CopyState(void *place, const std::_Bt_state_t<const char *> &state)
{
    new (place) std::_Bt_state_t<const char *>(state);
}
