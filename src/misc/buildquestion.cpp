// Attempts to convert a conditional branch into a question (select) tuple.
#include "context.h"
struct tagFUNC;
class Tuple;

struct QuestionInfo {
    char data[0x2c];
};

int __fastcall PogoBiasedBranch(Tuple *t, int pct);
bool __fastcall MscQuestionCanBuild(Tuple *t, QuestionInfo &info);
Tuple *__fastcall BuildQuestion(tagFUNC *func, QuestionInfo &info, int flag);

// @ 0x1004e3d0 forced 0,4,3,6,5/1,2
Tuple *__fastcall BuildQuestion(tagFUNC *func, Tuple *t, int flag)
{
    if (tlsContext.profileMode == 2 && tlsContext.favorSpeed && PogoBiasedBranch(t, 0x5a))
        return t;
    QuestionInfo info;
    if (!MscQuestionCanBuild(t, info))
        return t;
    return BuildQuestion(func, info, flag);
}
