// @ 0x101d0c70 exact
// Reading a spilled listing buffer back from the spill file.
// build: ltcg
// @ 0x101d0c70 exact
#include <string>
#include <stdio.h>
#include "pool.h"

class tagSYMBOL;

// LISTER_BUFFER as list.obj lays it out (0x28 bytes; the same class as fleet/list_s050.h has it).
typedef std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<48, char> > ListerString;

class LISTER_BUFFER {
public:
    tagSYMBOL *symbol;                          // +0
    ListerString text;                          // +4, 0x18 bytes
    unsigned char field_1c;
    unsigned char spilled;                      // +0x1d
    unsigned char pad_1e[2];
    unsigned length;                            // +0x20
    unsigned filepos;                           // +0x24
    void Unspill();
};

struct _iobuf;
class rwlock;
extern rwlock *ListingBufferSpillLock;

// A wrapper whose first member is the guarded value.
template <class T, rwlock *&Lock>
class LockedAccess {
public:
    T value;
};

extern LockedAccess<_iobuf *, ListingBufferSpillLock> ListingBufferSpillFile;
extern char g_10028340[];                       // io_fatal's third argument here

// Declared as their public names say: unsigned short *. io_fatal returns here (in coff.obj it does not):
// the code after the call in Unspill is reached by falling through as well.
unsigned short *__fastcall __NMSG_TEXT(unsigned);
void __fastcall io_fatal(int, unsigned short *, unsigned short *);

// The lister's one-argument resize instantiates in the original as resize(unsigned int, char) (0x101d1570),
// and nobody reads the character: the original passes it uncomputed, and a whole-program link drops an
// argument only when it can see that the callee never reads it. So it is defined in this file, never reading
// the second parameter either; what that does to the call in Unspill is what makes Unspill match.
// @ 0x101d1570 open other: a stand-in for Unspill's sake with resize's meaning, not the original's code: the original (42 bytes) shortens the text in place and otherwise calls append; this goes through erase and append
template <> __declspec(noinline) void ListerString::resize(size_t n, char)
{
    if (n < size())
        erase(begin() + n, end());
    else
        append(n - size(), char());
}

// Read the text back once a buffer has been spilled to the file, and mark it no longer spilled. A read
// error is fatal; the mark is set after the call returns as well.
// @ 0x101d0b10 exact
void LISTER_BUFFER::Unspill()
{
    if (!spilled)
        return;
    text.resize(length, char());
    fseek(ListingBufferSpillFile.value, filepos, SEEK_SET);
    fread((void *)text.c_str(), 1, length, ListingBufferSpillFile.value);
    if (ferror(ListingBufferSpillFile.value))
        io_fatal(0x53, __NMSG_TEXT(0xd2), (unsigned short *)g_10028340);
    spilled = 0;
}
