// Metadata helpers in mdmiscw.obj.
#include "fleet/mdmiscw_s046.h"
#include <string.h>


// The real third parameter is the scope pointer; the header's unsigned overload
// is a different function. Declare the pointer-taking overload we actually call.
int IMetaIsDirectAncestor(tagCILMETASCOPE *s, unsigned a, tagCILMETASCOPE *b, unsigned c);

// @ 0x101f7950 forced frame align pad
int WvmIsBaseClassInitialization(tagCILMETASCOPE *scope, unsigned a, unsigned b, tagCILMETASCOPE *c, unsigned d, unsigned e)
{
    unsigned mask = 0xffffff;
    if ((a & mask) && (d & mask)) {
        if (IMetaIsDirectAncestor(c, d, scope, a)) {
            if (IMetaIsConstructor(scope, b)) {
                if (IMetaIsConstructor(c, e))
                    return 1;
            }
        }
    }
    return 0;
}
