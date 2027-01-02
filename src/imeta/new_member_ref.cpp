// build: /GS /Zc:wchar_t-
// IMetaAddNewMemberRef (imeta.obj): builds the signature of a method and defines a reference to it.
#include "metadata.h"

struct tagCORSIGBUILDER {
    unsigned char *buffer;
    unsigned long used;
    unsigned long capacity;
};
void IMetaEncodeByte(tagCORSIGBUILDER *, unsigned char);
void IMetaEncodeULong(tagCORSIGBUILDER *, unsigned long);
void IMetaEncodeElementType(tagCORSIGBUILDER *, CorElementType);
void IMetaEncodeToken(tagCORSIGBUILDER *, unsigned);
void IMetaEncodeCorsig(tagCORSIGBUILDER *, tagCORSIG *);
unsigned long IMetaDefineMemberRef(tagCILMETASCOPE *, char *name, unsigned char *sig, unsigned long, unsigned parent);
tagCORSIGBUILDER *IMetaGetNewCorsigBuilder(unsigned long, int);
unsigned IMetaGetTypeRefToken(tagCILMETASCOPE *, unsigned *token, const unsigned short *name, int);

// @ 0x101ee460 forced conv ?IMetaGetTypeRefToken@@YIIPAUtagCILMETASCOPE@@PAIPBGH@Z dead=3; conv ?IMetaGetNewCorsigBuilder@@YIPAUtagCORSIGBUILDER@@KH@Z dead=0,1; shrinkwrap off
unsigned long IMetaAddNewMemberRef(tagCILMETASCOPE *scope, char *name, unsigned long fixed, unsigned long variable,
                                   tagCORSIG *variableSig, tagCORSIG *returnSig, tagCORSIG **fixedSigs,
                                   unsigned *callConv, unsigned char hasThis, unsigned char isCdecl, unsigned parent)
{
    tagCORSIGBUILDER *builder = IMetaGetNewCorsigBuilder(0, 0);
    unsigned char convention = 0;
    if (hasThis)
        convention += 0x20;
    if (variableSig)
        convention |= 5;
    IMetaEncodeByte(builder, convention);
    IMetaEncodeULong(builder, fixed + variable);
    if (isCdecl) {
        IMetaEncodeElementType(builder, ELEMENT_TYPE_CMOD_OPT);
        IMetaEncodeToken(builder, IMetaGetTypeRefToken(scope, callConv,
                                                       L"System.Runtime.CompilerServices.CallConvCdecl", 0));
    }
    IMetaEncodeCorsig(builder, returnSig);
    for (unsigned long i = 1; i <= fixed; i++)
        IMetaEncodeCorsig(builder, *fixedSigs++);
    if (variable > 0) {
        IMetaEncodeElementType(builder, ELEMENT_TYPE_SENTINEL);
        IMetaEncodeCorsig(builder, variableSig);
    }
    return IMetaDefineMemberRef(scope, name, builder->buffer, builder->used, parent);
}
