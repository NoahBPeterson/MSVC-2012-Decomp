// C++ exceptions with something to destroy, a __try, and library templates.
#include "program.h"
#include <excpt.h>

struct Guard {
    int *count;
    Guard(int *count) : count(count) { ++*count; }
    ~Guard() { ++g_calls; --*count; }
};

static int risky(int v)
{
    int count = 0;
    Guard guard(&count);
    if (v % 11 == 0)
        throw v;
    if (v % 13 == 0)
        throw std::string("x");
    return v & 3;
}

int guarded(int v)
{
    try {
        return risky(v);
    } catch (int e) {
        return e / 11;
    } catch (const std::string &s) {
        return (int)s.size() + 40;
    }
}

int seh(int *p)
{
    __try {
        return *p * 2;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return -7;
    }
}

void sort_unique(std::vector<std::string> &v)
{
    std::sort(v.begin(), v.end());
    v.erase(std::unique(v.begin(), v.end()), v.end());
}
