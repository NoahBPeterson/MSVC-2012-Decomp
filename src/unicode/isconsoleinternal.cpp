// Returns nonzero if the given CRT stream refers to a Windows console handle.
struct _iobuf;

extern "C" {
__declspec(dllimport) int __cdecl _fileno(_iobuf *stream);
__declspec(dllimport) long __cdecl _get_osfhandle(int fd);
__declspec(dllimport) unsigned long __stdcall GetFileType(void *handle);
__declspec(dllimport) int __stdcall GetConsoleMode(void *handle, unsigned long *mode);
}

// @ 0x10194be0 forced 0,2,3/1
int __fastcall IsConsoleInternal(_iobuf *stream)
{
    void *h = (void *)_get_osfhandle(_fileno(stream));
    if ((GetFileType(h) & 0xffff7fffu) == 2) {
        unsigned long mode;
        return GetConsoleMode(h, &mode) != 0;
    }
    return 0;
}
