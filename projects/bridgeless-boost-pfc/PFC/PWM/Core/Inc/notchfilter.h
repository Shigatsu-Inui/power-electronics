#ifndef __NOTCHFILTER_H
#define __NOTCHFILTER_H
typedef struct notch{
    float Q, wc, ts, k;
    float a0, a1, a2;
    float b0, b1, b2;
    float Xkt,Xkt1,Xkt2;
    float output;

} NotchFilter;
void NotchFilter_Init(NotchFilter *notch, float Q, float wc, float ts);
void NotchFilter_Next(NotchFilter *notch, float Ykt);
float NotchFilter_GetOutput(NotchFilter *notch);
#endif
