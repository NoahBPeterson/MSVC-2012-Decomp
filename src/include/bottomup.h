#pragma once

struct tagBV;
struct tagPARAMPTRGSINFO;
struct tagSSRTREE;
struct tagSYMBOL;

// What the compiler knows about a function once it has compiled it, for the functions that call it: the summary in its node of the call
// graph, at +0x50 (tagCALLGRAPHNODE). Read and write it through the functions: a value is only valid when CanReadRealValue says so.
class BottomUpInformation {
    tagSSRTREE *ipKilledGlobs;                      // 0x0
    tagSSRTREE *ipRefdGlobs;                        // 0x4
    tagSSRTREE *ipKilledSafeGlobs;                  // 0x8
    tagSSRTREE *ipRefdSafeGlobs;                    // 0xc
    tagBV *ipKilledRegsBv;                          // 0x10
    tagBV *ipNotGlobalParamsBv;                     // 0x14
    tagBV *ipReturnedParamsBv;                      // 0x18
    tagBV *ipKillDerefParamsBv;                     // 0x1c
    tagBV *ipRefDerefParamsBv;                      // 0x20
    tagPARAMPTRGSINFO *ipParamPtrGSInfo;            // 0x24
    unsigned ipSecureParamsBv;                      // 0x28
    unsigned deadParamMap;                          // 0x2c
    unsigned field_30;
    unsigned field_34;
    unsigned char ipParamPtrGSInfoCount;            // 0x38
    union {  // 0x39
        unsigned char byte_39;
        struct {
            unsigned char ipNoUnknownKills : 1;
            unsigned char ipNoUnknownRefs : 1;
            unsigned char ipSafeGlobalNotKilled : 1;
            unsigned char ipSafeGlobalNotRefd : 1;
            unsigned char ipPtlInlineeNoReturn : 1;
            unsigned char ipHasOnlyCanCseIntrinsics : 1;
            unsigned char ipPogoWillReturn : 1;
            unsigned char ipNoGlobalStateMods : 1;
        };
    };
    union {  // 0x3a
        unsigned char byte_3a;
        struct {
            unsigned char ipNoGlobalStateRefs : 1;
            unsigned char ipRecursive : 1;
            unsigned char ipIsDeadStoreable : 1;
            unsigned char ipIsNoReturn : 1;
            unsigned char ipIsNoThrow : 1;
            unsigned char : 1;
            unsigned char ipIsRestrict : 1;
            unsigned char hasNoIEEE : 1;
        };
    };
    union {  // 0x3b
        unsigned char byte_3b;
        struct {
            unsigned char hasNoFloat : 1;
            unsigned char hasInfiniteLoop : 1;
        };
    };

    bool CanReadRealValue();
    bool CanWriteRealValue();

public:
    tagSSRTREE *get_ipKilledGlobs();
    tagSSRTREE *get_ipRefdGlobs();
    tagSSRTREE *get_ipKilledSafeGlobs();
    tagSSRTREE *get_ipRefdSafeGlobs();
    tagBV *get_ipKilledRegsBv();
    tagBV *get_ipNotGlobalParamsBv();
    tagBV *get_ipReturnedParamsBv();
    tagBV *get_ipKillDerefParamsBv();
    tagBV *get_ipRefDerefParamsBv();
    tagPARAMPTRGSINFO *get_ipParamPtrGSInfo();
    unsigned get_ipSecureParamsBv();
    unsigned get_deadParamMap();
    unsigned char get_ipParamPtrGSInfoCount();
    bool get_ipNoUnknownKills();
    bool get_ipNoUnknownRefs();
    bool get_ipSafeGlobalNotKilled();
    bool get_ipSafeGlobalNotRefd();
    bool get_ipPtlInlineeNoReturn();
    bool get_ipHasOnlyCanCseIntrinsics();
    bool get_ipPogoWillReturn();
    bool get_ipNoGlobalStateMods();
    bool get_ipNoGlobalStateRefs();
    bool get_ipRecursive();
    bool get_ipIsNoReturn();
    bool get_ipIsNoThrow();
    bool get_ipIsRestrict();
    bool get_hasNoIEEE();
    bool get_hasInfiniteLoop();
    void set_ipNoUnknownKills(bool value);
    void set_ipNoUnknownRefs(bool value);
    void set_ipSafeGlobalNotKilled(bool value);
    void set_ipSafeGlobalNotRefd(bool value);
    void set_ipPtlInlineeNoReturn(bool value);
    void set_ipHasOnlyCanCseIntrinsics(bool value);
    void set_ipPogoWillReturn(bool value);
    void set_ipNoGlobalStateMods(bool value);
    void set_ipNoGlobalStateRefs(bool value);
    void set_ipRecursive(bool value);
    void set_ipIsDeadStoreable(bool value);
    void set_ipIsNoReturn(bool value);
    void set_ipIsNoThrow(bool value);
    void set_ipIsRestrict(bool value);
    void set_hasNoIEEE(bool value);
    void set_hasNoFloat(bool value);
    void set_hasInfiniteLoop(bool value);
    void PublishFrame();
    static bool IsReadDeterministic(tagSYMBOL *symbol);

    // c2.dll has no copy of these: they are inlined wherever they are used.
    __forceinline void set_ipKilledGlobs(tagSSRTREE *value) { if (CanWriteRealValue()) ipKilledGlobs = value; }
    __forceinline void set_ipRefdGlobs(tagSSRTREE *value) { if (CanWriteRealValue()) ipRefdGlobs = value; }
    __forceinline void set_ipKilledSafeGlobs(tagSSRTREE *value) { if (CanWriteRealValue()) ipKilledSafeGlobs = value; }
    __forceinline void set_ipRefdSafeGlobs(tagSSRTREE *value) { if (CanWriteRealValue()) ipRefdSafeGlobs = value; }
    __forceinline void set_ipKilledRegsBv(tagBV *value) { if (CanWriteRealValue()) ipKilledRegsBv = value; }
    __forceinline void set_ipNotGlobalParamsBv(tagBV *value) { if (CanWriteRealValue()) ipNotGlobalParamsBv = value; }
    __forceinline void set_ipReturnedParamsBv(tagBV *value) { if (CanWriteRealValue()) ipReturnedParamsBv = value; }
    __forceinline void set_ipKillDerefParamsBv(tagBV *value) { if (CanWriteRealValue()) ipKillDerefParamsBv = value; }
    __forceinline void set_ipRefDerefParamsBv(tagBV *value) { if (CanWriteRealValue()) ipRefDerefParamsBv = value; }
    __forceinline void set_ipParamPtrGSInfo(tagPARAMPTRGSINFO *value) { if (CanWriteRealValue()) ipParamPtrGSInfo = value; }
    __forceinline void set_ipSecureParamsBv(unsigned value) { if (CanWriteRealValue()) ipSecureParamsBv = value; }
    __forceinline void set_ipParamPtrGSInfoCount(unsigned char value) { if (CanWriteRealValue()) ipParamPtrGSInfoCount = value; }
    __forceinline void set_deadParamMap(unsigned value) { if (CanWriteRealValue()) deadParamMap = value; }
};
