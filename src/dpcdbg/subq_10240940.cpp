// build: ltcg /Ob0
// std::basic_string<char>::append(const char *) from dpcdbg.obj. The single call
// site in the program passes the global buffer g_1001b198, and the LTCG link
// specialized the one out-of-line copy for that constant pointer.
#include <string>

extern char g_1001b198[];

// @ 0x10240940 exact
void subq_10240940(std::string &s)
{
    s.append(g_1001b198);
}
