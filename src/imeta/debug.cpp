// build: /GS /Zc:wchar_t-
// The lines and the names of the local variables of a method, from its debug information (imeta.obj).
#include "metadata.h"
#include <string.h>
#pragma intrinsic(wcscmp, wcslen)

struct _GUID {
    unsigned long Data1;
    unsigned short Data2;
    unsigned short Data3;
    unsigned char Data4[8];
};

#define SLOT(n) virtual long __stdcall slot_##n() = 0;
struct ISymUnmanagedDocument : IUnknownBase {
    virtual long __stdcall GetURL(unsigned long max, unsigned long *length, unsigned short *url) = 0;
    SLOT(4) SLOT(5) SLOT(6)
    virtual long __stdcall GetCheckSumAlgorithmId(_GUID *id) = 0;
    virtual long __stdcall GetCheckSum(unsigned long max, unsigned long *size, unsigned char *bytes) = 0;
};
struct ISymUnmanagedScope;
struct ISymUnmanagedMethod : IUnknownBase {
    SLOT(3)
    virtual long __stdcall GetSequencePointCount(unsigned long *count) = 0;
    virtual long __stdcall GetRootScope(ISymUnmanagedScope **scope) = 0;
    SLOT(6) SLOT(7) SLOT(8) SLOT(9) SLOT(10) SLOT(11)
    virtual long __stdcall GetSequencePoints(unsigned long max, unsigned long *count, unsigned long *offsets,
                                             ISymUnmanagedDocument **documents, unsigned long *lines,
                                             unsigned long *columns, unsigned long *endLines,
                                             unsigned long *endColumns) = 0;
};
struct ISymUnmanagedScope : IUnknownBase {};
// The reader with the one method that is called here.
struct ISymUnmanagedMethodReader : IUnknownBase {
    SLOT(3) SLOT(4) SLOT(5)
    virtual long __stdcall GetMethod(unsigned long token, ISymUnmanagedMethod **method) = 0;
};

// One line of a method. The checksum: its size, its kind, its bytes.
struct COMLINEINFO {
    unsigned short *fileName;
    unsigned char *checksum;                    // 0x04
    unsigned long offset;                       // 0x08
    unsigned long line;                         // 0x0c
};

void sub_101f1990(ISymUnmanagedScope *scope, char **names, unsigned long pool, unsigned long count);
unsigned char IMetaMapGuidToChksum(_GUID *);

// @ 0x101ef710 forced frame align pad; reg _method$1 ecx; reg t542 edx
void IMetaExtractDebugInfo(tagCILMETASCOPE *scope, unsigned long token, COMLINEINFO **lines, unsigned *count,
                           char ***names, unsigned localCount, int)
{
    ISymUnmanagedMethodReader *reader = (ISymUnmanagedMethodReader *)scope->symbolReader;
    unsigned short *fileName = L"";
    // Declared up here, as the frame shows: the scope of `root` and `size` decides which locals share a slot.
    ISymUnmanagedMethod *method;
    unsigned long points;
    unsigned long size;
    ISymUnmanagedScope *root;
    if (reader && reader->GetMethod(token, &method) >= 0) {
        VERIFY_AT(0x158d, method->GetSequencePointCount(&points) >= 0);
    } else {
        method = 0;
        points = 0;
        localCount = 0;
    }
    if (points) {
        *lines = (COMLINEINFO *)getmem(8, points * sizeof(COMLINEINFO));
        *count = points;
        unsigned long *offsets = (unsigned long *)getmem(8, points * sizeof(unsigned long));
        unsigned long *startLines = (unsigned long *)getmem(8, points * sizeof(unsigned long));
        unsigned long *columns = (unsigned long *)getmem(8, points * sizeof(unsigned long));
        unsigned long *endLines = (unsigned long *)getmem(8, points * sizeof(unsigned long));
        unsigned long *endColumns = (unsigned long *)getmem(8, points * sizeof(unsigned long));
        ISymUnmanagedDocument **documents = (ISymUnmanagedDocument **)getmem(8, points * sizeof(*documents));
        unsigned long read;
        VERIFY_AT(0x15a8, method->GetSequencePoints(points, &read, offsets, documents, startLines, columns, endLines,
                                                    endColumns) >= 0);
        for (unsigned long i = 0; i < points; i++) {
            unsigned short url[260];
            unsigned long length;
            VERIFY_AT(0x15ae, documents[i]->GetURL(260, &length, url) >= 0);
            if (wcscmp(fileName, url) != 0) {
                unsigned chars = wcslen(url) + 1;
                fileName = (unsigned short *)getmem(8, chars * sizeof(unsigned short));
                wcscpy_s(fileName, chars, url);
            }
            (*lines)[i].fileName = fileName;
            (*lines)[i].offset = offsets[i];
            (*lines)[i].line = startLines[i];
            unsigned char bytes[255];
            size = 0;
            VERIFY_AT(0x15bf, documents[i]->GetCheckSum(255, &size, bytes) >= 0);
            unsigned char *checksum = (unsigned char *)getmem(4, size + 2);
            if (size) {
                memcpy(checksum + 2, bytes, size);
                checksum[0] = (unsigned char)size;
                _GUID algorithm;
                VERIFY_AT(0x15c8, documents[i]->GetCheckSumAlgorithmId(&algorithm) >= 0);
                checksum[1] = IMetaMapGuidToChksum(&algorithm);
            }
            (*lines)[i].checksum = checksum;
            documents[i]->Release();
        }
    } else {
        *lines = 0;
        *count = 0;
    }
    if (localCount) {
        VERIFY_AT(0x15d8, method->GetRootScope(&root) >= 0);
        if (root) {
            *names = (char **)getmem(8, localCount * sizeof(char *));
            sub_101f1990(root, *names, 8, localCount);
            root->Release();
        } else {
            *names = 0;
        }
    } else {
        *names = 0;
    }
    if (method)
        method->Release();
}
