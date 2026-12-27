#include "pool.h"
#include <map>

enum BASE_TYPE_ID_TYPE { BT_UNKNOWN };
struct ptrInfo {
    int field_0, mode;                   // 0, 4
    unsigned index;                      // 8
    int field_c, readOnly;               // 0xc, 0x10
    unsigned field_14;                   // 0x14
    BASE_TYPE_ID_TYPE type;
    unsigned width;
};
typedef std::map<unsigned, ptrInfo, std::less<unsigned>,
                 UTCPoolAllocator<0, std::pair<unsigned, ptrInfo> > > TagMap;
namespace std {
    template<class T, class Alloc> class vector {
    public:
        void push_back(const T &);
    };
}
class Tuple;
struct EmissionInfo {
    char pad[0x20];
    int field_20;                        // 0x20
    char pad_24[0x58];
    std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > *lines; // 0x7c
};
extern "C" EmissionInfo *sub_102342d0();

void Use(void *);                        // takes an address, never called

class DPCCodeEmitter {
protected:
    class TextBuffer {
        char pad[0xc0];
    public:
        template<class T> void Append(T);
        void NewLine();
        void __cdecl Format(const char *, ...);
    };
    char pad[0xc];
    Tuple *current;
    TagMap *tags;
    EmissionInfo *info;
    TextBuffer buf;                      // 0x18
    unsigned count;                      // 0xd8
    void GenShortVectorType(BASE_TYPE_ID_TYPE, unsigned);
};
class HLSLEmitter : public DPCCodeEmitter {
    void GenBufferDecl();
    void GenBufferInterfaceDecls();
    void GenBufferInterfaceClasses();
};

// @ 0x1022e290 forced frame align on
void HLSLEmitter::GenBufferDecl()
{
    unsigned second = 0, first = 0;
    for (unsigned done = 0; done < count; ) {
        unsigned tag = done + 1;
        if (0)
            Use(&tag);
        TagMap::iterator it = tags->find(tag);
        if (it->second.mode) {
            if (it->second.field_0) {
                buf.Append("RWByteAddressBuffer");
            } else {
                buf.Format("%s%dD<", "RWTexture", it->second.field_14);
                GenShortVectorType(it->second.type, it->second.width);
                buf.Append(">");
            }
            it->second.index = first++;
        } else {
            if (it->second.field_0) {
                buf.Append("ByteAddressBuffer");
            } else {
                buf.Format("%s%dD<", "Texture", it->second.field_14);
                GenShortVectorType(it->second.type, it->second.width);
                buf.Append(">");
            }
            it->second.index = second++;
        }
        if (it->second.field_0)
            buf.Format(" %s%d", it->second.mode ? "_GV_buffer_rw_" : "_GV_buffer_ro_", it->second.index);
        else
            buf.Format(" %s%d", it->second.mode ? "_GV_texture_rw_" : "_GV_texture_ro_", it->second.index);
        buf.Format(": register(%s%d);", it->second.mode ? "u" : "t", it->second.index);
        info->lines->push_back(current);
        buf.NewLine();
        done = tag;
        if (0)
            Use(&it);                           // its address is taken: the original reads it again after every call
    }
    if (sub_102342d0()->field_20) {
        GenBufferInterfaceDecls();
        GenBufferInterfaceClasses();
    }
}
