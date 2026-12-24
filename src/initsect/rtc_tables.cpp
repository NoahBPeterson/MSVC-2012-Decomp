// The two tables of the run-time checks: functions to call when the DLL starts and when it ends. The linker sorts the
// .rtc$I* and .rtc$T* sections between the markers, which are empty entries themselves.
typedef void (__cdecl *RtcFunction)();

extern "C" {
extern RtcFunction __rtc_iaa[], __rtc_izz[];      // first and last entry of the start table
extern RtcFunction __rtc_taa[], __rtc_tzz[];      // first and last entry of the end table

// @ 0x101b5c1b exact
void __cdecl _RTC_Initialize()
{
    for (RtcFunction *entry = __rtc_iaa + 1; entry < __rtc_izz; ++entry) {
        if (*entry)
            (*entry)();
    }
}

// @ 0x101b5c3b exact
void __cdecl _RTC_Terminate()
{
    for (RtcFunction *entry = __rtc_taa + 1; entry < __rtc_tzz; ++entry) {
        if (*entry)
            (*entry)();
    }
}
}
