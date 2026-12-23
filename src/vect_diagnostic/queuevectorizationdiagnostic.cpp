// Queues the vectorizer's message for a loop it did or did not vectorize, with the reason at the higher reporting levels.
struct TupleInfo { char field_0[0xb0]; unsigned char flags_b0; };
class Tuple {
public:
    char field_0[0x3c];
    TupleInfo *field_3c;
};
struct tagLOOP;
enum LUR_ANALYSIS_RESULT { LUR_NONE };
extern unsigned short g_100176d8[];
extern unsigned short g_1002d408[];
extern unsigned short *g_1001d758[];
extern unsigned short *g_1001d908[];
unsigned short *__NMSG_TEXT(unsigned);
class VectorizerDiagnosticManager {
public:
    char field_0[0xc];
    unsigned field_c;
    unsigned field_10;
    void QueueDiagnostic(unsigned short *, ...);
    void QueueVectorizationDiagnostic(Tuple *, LUR_ANALYSIS_RESULT);
private:
    void enqueueDiagnosticHeader(Tuple *, int);
    void enqueueDiagnosticHeader(tagLOOP *, int);
};
// @ 0x10167050 forced 0,9/1,2,3,4,5,6,7,8; frame align pad
void VectorizerDiagnosticManager::QueueVectorizationDiagnostic(Tuple *t, LUR_ANALYSIS_RESULT result)
{
    if (!field_c)
        return;
    if (result == 0) {
        enqueueDiagnosticHeader(t, 0x1389);
        unsigned id = 0x11a;
        if (!t->field_3c->flags_b0)
            id -= 2;
        QueueDiagnostic(__NMSG_TEXT(id));
    } else {
        if (field_c <= 1)
            return;
        enqueueDiagnosticHeader(t, 0x138a);
        unsigned short *text = __NMSG_TEXT(0x11b);
        QueueDiagnostic(text, g_1001d758[result]);
        if (field_c > 2)
            QueueDiagnostic(g_1002d408, g_1001d908[result]);
    }
    QueueDiagnostic(g_100176d8);
}
