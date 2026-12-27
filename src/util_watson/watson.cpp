// build: /Zc:wchar_t-
// Error reporting policy: read from the registry on older versions of Windows.
extern "C" {
__declspec(dllimport) unsigned long __stdcall GetVersion();
__declspec(dllimport) long __stdcall RegOpenKeyExW(unsigned, const unsigned short *, unsigned, unsigned, unsigned *);
__declspec(dllimport) long __stdcall RegQueryValueExW(unsigned, const unsigned short *, unsigned, unsigned *, unsigned char *, unsigned *);
__declspec(dllimport) long __stdcall RegCloseKey(unsigned);
}

const unsigned HKEY_CURRENT_USER = 0x80000001, KEY_READ = 0x20019, REG_DWORD = 4;

extern int g_103fba44;                  // the error-reporting mode switch

bool __fastcall ErrorReportingCheckOptIn();

// @ 0x10223c30 exact
bool __fastcall ErrorReportingDisabled()
{
    switch (g_103fba44) {
    case 1:
    case 2:
        return false;
    case 3:
        return !ErrorReportingCheckOptIn();
    default:
        return true;
    }
}

// Windows Vista and later report by themselves; before it, a value in the user's registry has to say so.
// @ 0x10223ba0 exact
bool __fastcall ErrorReportingCheckOptIn()
{
    unsigned char major = (unsigned char)GetVersion();
    if (major >= 6)
        return true;
    unsigned key;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Software\\Microsoft\\VisualStudio\\9.0\\General", 0, KEY_READ, &key) == 0) {
        unsigned size = 4;
        unsigned type, value;
        long error = RegQueryValueExW(key, L"UserCanAutoSendErrorReport", 0, &type, (unsigned char *)&value, &size);
        RegCloseKey(key);
        if (error == 0 && type == REG_DWORD && size == 4)
            return value == 1;
    }
    return false;
}
