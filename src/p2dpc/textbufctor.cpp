// @ 0x1023c200 exact
// build: /EHs-c- /GS
// @ 0x1023c200 exact
#include "pool.h"
#include <sstream>

// The stream and its initial string both use the pool-8 specializations.
typedef std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<8, char> > PoolString;
typedef std::basic_stringstream<char, std::char_traits<char>, UTCPoolAllocator<8, char> > PoolStringStream;
class DPCCodeEmitter {
public:
    class TextBuffer {
        PoolStringStream streamObj;
        int field_b0, field_b4, field_b8, field_bc;
    public:
        TextBuffer();
    };
};

extern const char g_100163b1[];

// @ 0x1022a080 forced frame align pad; conv ??0?$basic_stringstream@DU?$char_traits@D@std@@V?$UTCPoolAllocator@$07D@@@std@@QAE@H@Z dead=1,2
DPCCodeEmitter::TextBuffer::TextBuffer()
{
    PoolString init(g_100163b1);
    streamObj.rdbuf()->str(init);
    // Keep the out-of-line cleanup call.
    typedef void (PoolString::*TidyFn)(bool, unsigned);
    TidyFn tidy = &PoolString::_Tidy;
    (init.*tidy)(true, 0);
    field_b0 = 1;
    field_b4 = 0;
    field_b8 = 1;
    field_bc = 0;
}
