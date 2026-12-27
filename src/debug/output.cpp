// Choose the debug output destination.
#include "context.h"
struct _iobuf;

int __fastcall dboutputToBuffer(_iobuf *, unsigned short const *);
int __fastcall DbOutputToFile(_iobuf *, unsigned short const *);

// @ 0x101c0530 forced frame align pad
int __fastcall dboutputToDbOutputStream(unsigned short const *s)
{
    CContext *state = &tlsContext;
    unsigned short const *text = s;
    if (state && state->tls_6ec) {
        _iobuf *stream = tlsContext.tls_9878;
        return dboutputToBuffer(stream, text);
    }
    {
        _iobuf *stream = tlsContext.tls_9878;
        return DbOutputToFile(stream, text);
    }
}
