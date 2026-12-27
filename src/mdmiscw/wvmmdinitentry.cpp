// Decides whether the function is compiled to managed or native code, and clears the counters for it.
#include "context.h"
struct tagMOD;
struct tagSYMBOL;
struct initil;
#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *link;                // 0x00
    int field_4;
    tagMOD *mod;                    // 0x08
    tagSYMBOL *segment;             // 0x0c
    int field_10;
    int field_14;
    int offset;                     // 0x18
    int size;                       // 0x1c
    unsigned flags;                 // 0x20
    int field_24[4];
    unsigned char storage;          // 0x34
    unsigned char field_35;
    unsigned char field_36;
    initil *init;                   // 0x37
    unsigned bits;                  // 0x3b
    unsigned char field_3f;
    unsigned char field_40;
    unsigned char field_41;
    unsigned char field_42;
    int alignment;                  // 0x43
    char field_47[13];
    tagSYMBOL **field_54;           // 0x54
    struct tagFUNCINFO *info;       // 0x58
    unsigned field_5c;
};
#pragma pack(pop)
struct tagMOD {
    char field_0[0x398];
    unsigned char flags;
};

template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmAmbientManaged;
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> RTC_GZFlag;
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;
#include "accessors.h"
CHECKED_READ(flags)
// @ 0x10189cf0 forced 0,3,7,10,16,17,19,1,2,4,5,18/6,8,9,11,12,13,14,15
void WvmMdInitEntry()
{
    if (tlsContext.managed && !tlsContext.tls_123f8)
        tlsContext.managed = 0;
    tlsContext.tls_12400 = FWvmAmbientManaged.value;
    if (Read_flags(tlsContext.funcSymbol) & 0x1000000) {
        if (tlsContext.tls_123f8) {
            tlsContext.managed = 1;
            tlsContext.tls_123fc = 0;
        } else {
            tlsContext.managed = 0;
            tlsContext.tls_123fc = 1;
            tlsContext.funcSymbol->flags &= ~0x1000000;
            tlsContext.funcSymbol->flags |= 0x800000;
        }
    } else if (Read_flags(tlsContext.funcSymbol) & 0x800000) {
        if (tlsContext.module->flags & 1)
            tlsContext.tls_12418 = 0x80;
    } else if (tlsContext.module->flags & 2) {
        if (tlsContext.tls_123f8) {
            tlsContext.managed = 1;
            tlsContext.tls_123fc = 0;
        } else {
            tlsContext.managed = 0;
            tlsContext.tls_123fc = 1;
            tlsContext.funcSymbol->flags &= ~0x1000000;
            tlsContext.funcSymbol->flags |= 0x800000;
        }
        if (!NoCodeGenPass.value)
            tlsContext.funcSymbol->flags |= 0x1000000;
    }
    if (tlsContext.module->flags & 2) {
        tlsContext.uninitChecks = 0;
        tlsContext.rtcStackVerify = 0;
        tlsContext.putShorteningConverts = 0;
        RTC_GZFlag.value = 0;
        tlsContext.runtimeChecks = 0;
    }
}
