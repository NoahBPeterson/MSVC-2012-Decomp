// build: ltcg /Ob0
// @ 0x1023af00 exact
// std::string::compare(const char *) from p2dpc.obj. Its only caller in the original compares with "error", so the
// link folded the string into this body (the argument is pushed but never read). The second caller of the
// four-argument compare keeps that one's _Ptr a real argument; its _Off is 0 in both, and is dropped.
#include <string>

bool is_error(const std::string &name) { return name == "error"; }
bool same_name(const std::string &a, const std::string &b) { return a == b; }
