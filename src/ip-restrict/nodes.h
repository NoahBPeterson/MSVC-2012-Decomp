#pragma once
#include "fesymbol.h"
#include "ip-restrict.h"


namespace InterProceduralRestrictAnalysis {

class RestrictnessNode {
public:
    virtual bool IsRestrict() = 0;
    virtual void SetRestrictness(bool) = 0;
};

class SymbolRestrictnessNode : public RestrictnessNode {
    unsigned id;
    bool restricted;
    bool field_9;
public:
    SymbolRestrictnessNode(tagSYMBOL *);
    virtual bool IsRestrict();
    virtual void SetRestrictness(bool);
};

class FunctionRestrictnessNode : public RestrictnessNode {
    tagSYMBOL *symbol;
public:
    FunctionRestrictnessNode(tagSYMBOL *s) : symbol(s) {}
    virtual bool IsRestrict();
    virtual void SetRestrictness(bool);
};

class ParameterRestrictnessNode : public RestrictnessNode {
    tagSYMBOL *symbol;
    int number;
public:
    ParameterRestrictnessNode(tagSYMBOL *s, int n) : symbol(s), number(n) {}
    virtual bool IsRestrict();
    virtual void SetRestrictness(bool);
};

class ParameterPreservesRestrictnessNode : public RestrictnessNode {
    tagSYMBOL *symbol;
    int number;
public:
    ParameterPreservesRestrictnessNode(tagSYMBOL *s, int n) : symbol(s), number(n) {}
    virtual bool IsRestrict();
    virtual void SetRestrictness(bool);
};

}
