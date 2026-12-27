// build: /Zc:wchar_t-
// Compiler diagnostic message tables.
// The public names encode the text pointer as `unsigned short *` (PAG); keep that spelling so the symbols match.
#include "fleet/tuple_s084.h"

typedef unsigned short MsgChar;

struct _message {
    unsigned id;
    MsgChar *text;
};

extern _message __MSGTAB[];

void preload_msgs();
MsgChar *__fastcall get_msg(int, int);

// @ 0x101edd10 exact
MsgChar *__fastcall __NMSG_FIND(unsigned id)
{
    _message *entry = __MSGTAB;
    while (entry->id && entry->id != id)
        ++entry;
    return entry->text;
}

// @ 0x101edd30 exact
MsgChar *__fastcall __NMSG_TEXT(unsigned id)
{
    preload_msgs();
    MsgChar *text = __NMSG_FIND(id);
    return text ? text : L"";
}

// @ 0x101edd50 forced frame align on; conv ?get_msg@@YIPAGHH@Z dead=1
MsgChar *__fastcall get_err(int errnum, int flags)
{
    preload_msgs();
    return get_msg(errnum, flags);
}
